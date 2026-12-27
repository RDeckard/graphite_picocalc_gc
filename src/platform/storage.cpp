#include "platform/storage.hpp"

#include <cstring>

#include "platform/flash_store.hpp"
#include "platform/sd_card.hpp"

extern "C" {
#include "ff.h"
}

namespace platform {

namespace {
FATFS g_fs;
Storage card;
Storage local_drive;
Storage* workspace;
}  // namespace

bool Storage::init() {
    if (internal_) {
        return mounted_;
    }
    const bool present = sd::card_present();
    if (!workspace) {
        local_drive.internal_ = true;
        local_drive.mounted_ = flash::mount();
        // Pin the workspace before attempting any SD I/O. A failing card
        // must never redirect pending writes into an unrelated local file.
        workspace = present ? &card : &local_drive;
        if (!present && local_drive.mounted_) {
            local_drive.mounted_ = flash::mkdir("/picocalc");
        }
    }
    mounted_ = false;
    if (!present) {
        return false;
    }
    if (f_mount(&g_fs, "", 1) != FR_OK) {
        return false;
    }
    mounted_ = true;
    return true;
}

void Storage::on_card_removed() {
    f_unmount("");
    mounted_ = false;
    sd::invalidate();
}

bool Storage::file_exists(const char* path) const {
    if (internal_) {
        return mounted_ ? flash::size(path) >= 0 : false;
    }
    if (!mounted_) {
        return false;
    }
    FILINFO info;
    return f_stat(path, &info) == FR_OK && !(info.fattrib & AM_DIR);
}

bool Storage::missing(const char* path) const {
    if (internal_) {
        return mounted_ ? flash::missing(path) : false;
    }
    return mounted_ && f_stat(path, nullptr) == FR_NO_FILE;
}

long Storage::file_size(const char* path) const {
    if (internal_) {
        return mounted_ ? flash::size(path) : -1;
    }
    if (!mounted_) {
        return -1;
    }
    FILINFO info;
    if (f_stat(path, &info) != FR_OK || (info.fattrib & AM_DIR)) {
        return -1;
    }
    return static_cast<long>(info.fsize);
}

int Storage::read_file(const char* path, uint8_t* buf, size_t max_len) const {
    if (internal_) {
        return mounted_ ? flash::read(path, 0, buf, max_len) : -1;
    }
    if (!mounted_) {
        return -1;
    }
    FIL f;
    if (f_open(&f, path, FA_READ) != FR_OK) {
        return -1;
    }
    UINT read = 0;
    const FRESULT rc = f_read(&f, buf, max_len, &read);
    f_close(&f);
    return rc == FR_OK ? static_cast<int>(read) : -1;
}

int Storage::read_file_range(const char* path, size_t offset, uint8_t* buf, size_t max_len) const {
    if (internal_) {
        return mounted_ ? flash::read(path, offset, buf, max_len) : -1;
    }
    if (!mounted_) {
        return -1;
    }
    FIL f;
    if (f_open(&f, path, FA_READ) != FR_OK) {
        return -1;
    }
    if (f_lseek(&f, offset) != FR_OK) {
        f_close(&f);
        return -1;
    }
    UINT read = 0;
    const FRESULT rc = f_read(&f, buf, max_len, &read);
    f_close(&f);
    return rc == FR_OK ? static_cast<int>(read) : -1;
}

namespace {

bool write_bytes(const char* path, const uint8_t* buf, size_t len, BYTE mode) {
    FIL f;
    if (f_open(&f, path, FA_WRITE | mode) != FR_OK) {
        return false;
    }
    UINT written = 0;
    const FRESULT rc = f_write(&f, buf, len, &written);
    // FatFs may first report a failed directory/data flush at close.
    const FRESULT closed = f_close(&f);
    return rc == FR_OK && written == len && closed == FR_OK;
}

}  // namespace

bool Storage::write_file(const char* path, const uint8_t* buf, size_t len) const {
    if (internal_) {
        return mounted_ ? flash::write(path, buf, len) : false;
    }
    return mounted_ && write_bytes(path, buf, len, FA_CREATE_ALWAYS);
}

bool Storage::append_file(const char* path, const uint8_t* buf, size_t len) const {
    if (internal_) {
        return mounted_ ? flash::write(path, buf, len, true) : false;
    }
    return mounted_ && write_bytes(path, buf, len, FA_OPEN_APPEND);
}

bool Storage::delete_file(const char* path) const {
    if (internal_) {
        return mounted_ ? flash::remove(path, false) : false;
    }
    if (!mounted_) {
        return false;
    }
    return f_unlink(path) == FR_OK;
}

bool Storage::ensure_dir(const char* path) const {
    if (internal_) {
        return mounted_ ? flash::mkdir(path) : false;
    }
    if (!mounted_) {
        return false;
    }
    const FRESULT rc = f_mkdir(path);
    FILINFO info;
    return rc == FR_OK ||
           (rc == FR_EXIST && f_stat(path, &info) == FR_OK && (info.fattrib & AM_DIR) != 0);
}

bool Storage::rename_file(const char* old_path, const char* new_path) const {
    if (internal_) {
        return mounted_ ? flash::rename(old_path, new_path) : false;
    }
    if (!mounted_ || old_path == nullptr || new_path == nullptr) {
        return false;
    }
    // Refuse rather than clobber: f_rename already fails on an existing
    // destination, but checking first makes the contract explicit and
    // independent of FatFs configuration.
    if (f_stat(new_path, nullptr) == FR_OK) {
        return false;
    }
    return f_rename(old_path, new_path) == FR_OK;
}

bool Storage::delete_dir(const char* path) const {
    if (internal_) {
        return mounted_ ? flash::remove(path, true) : false;
    }
    if (!mounted_ || path == nullptr) {
        return false;
    }
    // Deliberately non-recursive (D55): emptying a populated directory
    // is a separate, explicit step, not the side effect of one delete
    // keypress. f_unlink removes an empty directory and reports
    // FR_DENIED for a populated one, but check first so the refusal
    // does not depend on that behaviour.
    DIR dir;
    if (f_opendir(&dir, path) != FR_OK) {
        return false;
    }
    FILINFO info;
    bool empty = true;
    while (f_readdir(&dir, &info) == FR_OK && info.fname[0] != 0) {
        if (std::strcmp(info.fname, ".") != 0 && std::strcmp(info.fname, "..") != 0) {
            empty = false;
            break;
        }
    }
    f_closedir(&dir);
    if (!empty) {
        return false;
    }
    return f_unlink(path) == FR_OK;
}

int Storage::list_dir(const char* path, DirEntry* entries, int max_entries, int skip) const {
    if (internal_) {
        return mounted_ ? flash::list(path, entries, max_entries, skip) : -1;
    }
    if (!mounted_) {
        return -1;
    }
    DIR dir;
    if (f_opendir(&dir, path) != FR_OK) {
        return -1;
    }
    int n = 0;
    FILINFO info;
    // Discard the window the caller has already seen. f_readdir is the
    // only way forward — FatFs has no seek on a directory — so this is
    // the re-scan the header's cost note describes.
    for (int i = 0; i < skip; ++i) {
        if (f_readdir(&dir, &info) != FR_OK || info.fname[0] == 0) {
            f_closedir(&dir);
            return 0;  // skipped past the end: no entries, not an error
        }
    }
    FRESULT read_result = FR_OK;
    while (n < max_entries && (read_result = f_readdir(&dir, &info)) == FR_OK &&
           info.fname[0] != 0) {
        std::strncpy(entries[n].name, info.fname, sizeof(entries[n].name) - 1);
        entries[n].name[sizeof(entries[n].name) - 1] = 0;
        entries[n].is_dir = (info.fattrib & AM_DIR) != 0;
        entries[n].size = info.fsize;
        ++n;
    }
    return f_closedir(&dir) == FR_OK && read_result == FR_OK ? n : -1;
}

bool Storage::read_string(const char* path, char* buf, size_t max_len) const {
    if (max_len == 0) {
        return false;
    }
    const int n = read_file(path, reinterpret_cast<uint8_t*>(buf), max_len - 1);
    if (n < 0) {
        return false;
    }
    buf[n] = 0;
    return true;
}

bool Storage::write_string(const char* path, const char* str) const {
    return write_file(path, reinterpret_cast<const uint8_t*>(str), std::strlen(str));
}

Storage& storage() {
    return workspace ? *workspace : card;
}

Storage& sd_storage() {
    return card;
}

}  // namespace platform
