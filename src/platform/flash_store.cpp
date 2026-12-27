#include "platform/flash_store.hpp"

#include <cstring>

#include "platform/flash_device.hpp"
#include "lfs2.h"

namespace platform::flash {
namespace {
using namespace device;

// The first sector is outside LittleFS. Two separate pages distinguish a
// new, unfinished format from a damaged filesystem that must be left alone.
constexpr uint32_t kData = kBegin + kSector;
constexpr uint32_t kBlocks = (kEnd - kData) / kSector;
struct Header {
    char magic[8];
    uint32_t blocks;
    uint8_t padding[kPage - 12];
};
constexpr Header kOwner = {{'G', 'R', 'A', 'P', 'H', 'F', 'S', '1'}, kBlocks, {}};
constexpr Header kReady = {{'M', 'O', 'U', 'N', 'T', 'E', 'D', '1'}, kBlocks, {}};
static_assert(sizeof(Header) == kPage);

lfs2_t fs;
lfs2_config cfg;
bool mounted = false;
lfs2_file_t writer;
bool writing = false;
bool write_failed = false;
alignas(4) uint8_t rbuf[kPage], pbuf[kPage], lookahead[32], file_buf[kPage];

bool erased(uint32_t offset, uint32_t length) {
    const auto* p = reinterpret_cast<const uint32_t*>(mapped(offset));
    for (uint32_t i = 0; i < length / sizeof(uint32_t); ++i) {
        if (p[i] != UINT32_MAX) {
            return false;
        }
    }
    return true;
}

bool valid(lfs2_block_t block, lfs2_off_t off, lfs2_size_t len) {
    return block < kBlocks && off < kSector && len <= kSector - off;
}

int read_block(const lfs2_config* /*config*/, lfs2_block_t block, lfs2_off_t off, void* buf,
               lfs2_size_t n) {
    if (!valid(block, off, n)) {
        return LFS2_ERR_IO;
    }
    std::memcpy(buf, mapped(kData + block * kSector + off), n);
    return 0;
}

int program(const lfs2_config* /*config*/, lfs2_block_t block, lfs2_off_t off, const void* buf,
            lfs2_size_t n) {
    if (!valid(block, off, n) || off % kPage || n % kPage) {
        return LFS2_ERR_IO;
    }
    for (uint32_t i = 0; i < n; i += kPage) {
        if (!change(kData + block * kSector + off + i, static_cast<const uint8_t*>(buf) + i)) {
            return LFS2_ERR_IO;
        }
    }
    return 0;
}

int erase(const lfs2_config* /*config*/, lfs2_block_t block) {
    return block < kBlocks && change(kData + block * kSector, nullptr) ? 0 : LFS2_ERR_IO;
}

// Core 0 owns a single file cache. A streamed write can span multiple
// chunks but cannot overlap a read or a second writer.
bool open(lfs2_file_t& file, const char* path, int flags) {
    static lfs2_file_config config{};
    config.buffer = file_buf;
    return mounted && !writing && path && lfs2_file_opencfg(&fs, &file, path, flags, &config) == 0;
}
}  // namespace

bool mount() {
    if (mounted || !check_layout()) {
        return mounted;
    }
    cfg.read = read_block;
    cfg.prog = program;
    cfg.erase = erase;
    cfg.sync = [](const lfs2_config*) { return 0; };
    cfg.read_size = 16;
    cfg.prog_size = kPage;
    cfg.block_size = kSector;
    cfg.block_count = kBlocks;
    cfg.block_cycles = 200;
    cfg.cache_size = kPage;
    cfg.lookahead_size = sizeof(lookahead);
    cfg.read_buffer = rbuf;
    cfg.prog_buffer = pbuf;
    cfg.lookahead_buffer = lookahead;

    if (std::memcmp(mapped(kBegin), &kOwner, kPage) != 0) {
        if (!erased(kBegin, kEnd - kBegin) || !change(kBegin, &kOwner)) {
            return false;
        }
    }
    if (std::memcmp(mapped(kBegin + kPage), &kReady, kPage) != 0) {
        if (!erased(kBegin + kPage, kPage) || lfs2_format(&fs, &cfg) ||
            !change(kBegin + kPage, &kReady)) {
            return false;
        }
    }
    mounted = lfs2_mount(&fs, &cfg) == 0;
    return mounted;
}

bool ready() {
    return mounted;
}

int get(Preference key, void* data, size_t len) {
    if (!mounted) {
        return -1;
    }
    const auto n = lfs2_getattr(&fs, "/", static_cast<uint8_t>(key), data, len);
    return n == LFS2_ERR_NOATTR ? 0 : n;
}

bool set(Preference key, const void* data, size_t len) {
    return mounted && lfs2_setattr(&fs, "/", static_cast<uint8_t>(key), data, len) == 0;
}

long size(const char* path) {
    lfs2_info info{};
    if (!mounted || !path || lfs2_stat(&fs, path, &info) || info.type != LFS2_TYPE_REG) {
        return -1;
    }
    return static_cast<long>(info.size);
}

bool missing(const char* path) {
    lfs2_info info{};
    return mounted && path && lfs2_stat(&fs, path, &info) == LFS2_ERR_NOENT;
}

int read(const char* path, size_t offset, uint8_t* buf, size_t len) {
    lfs2_file_t file;
    if (offset > LFS2_FILE_MAX || !open(file, path, LFS2_O_RDONLY)) {
        return -1;
    }
    const auto n =
        offset && lfs2_file_seek(&fs, &file, static_cast<lfs2_soff_t>(offset), LFS2_SEEK_SET) < 0
            ? -1
            : lfs2_file_read(&fs, &file, buf, len);
    return lfs2_file_close(&fs, &file) || n < 0 ? -1 : n;
}

bool begin(const char* path, bool append) {
    if (!open(writer, path,
              LFS2_O_WRONLY | LFS2_O_CREAT | (append ? LFS2_O_APPEND : LFS2_O_TRUNC))) {
        write_failed = true;
        return false;
    }
    writing = true;
    return true;
}

bool chunk(const uint8_t* buf, size_t len) {
    return writing && len <= kEnd - kData &&
           lfs2_file_write(&fs, &writer, buf, len) == static_cast<lfs2_ssize_t>(len);
}

bool finish(bool commit) {
    if (!writing) {
        return false;
    }
    if (!commit) {
        writer.flags |= LFS2_F_ERRED;
    }
    const bool success = lfs2_file_close(&fs, &writer) == 0 && commit;
    writing = false;
    write_failed |= !success;
    return success;
}

bool write(const char* path, const uint8_t* buf, size_t len, bool append) {
    return begin(path, append) && finish(chunk(buf, len));
}

bool take_write_error() {
    const bool failed = write_failed;
    write_failed = false;
    return failed;
}

bool mkdir(const char* path) {
    if (!mounted || !path) {
        return false;
    }
    lfs2_info info{};
    const int result = lfs2_stat(&fs, path, &info);
    return result == 0 ? info.type == LFS2_TYPE_DIR
                       : result == LFS2_ERR_NOENT && lfs2_mkdir(&fs, path) == 0;
}

bool rename(const char* from, const char* to) {
    return from && missing(to) && lfs2_rename(&fs, from, to) == 0;
}

bool remove(const char* path, bool directory) {
    lfs2_info info{};
    return mounted && path && lfs2_stat(&fs, path, &info) == 0 &&
           info.type == (directory ? LFS2_TYPE_DIR : LFS2_TYPE_REG) && lfs2_remove(&fs, path) == 0;
}

int list(const char* path, Storage::DirEntry* entries, int max_entries, int skip) {
    lfs2_dir_t dir;
    if (!mounted || !path || lfs2_dir_open(&fs, &dir, path)) {
        return -1;
    }
    lfs2_info info{};
    int count = 0;
    int result = 0;
    while (count < max_entries && (result = lfs2_dir_read(&fs, &dir, &info)) > 0) {
        if (!std::strcmp(info.name, ".") || !std::strcmp(info.name, "..")) {
            continue;
        }
        if (skip > 0) {
            --skip;
            continue;
        }
        auto& entry = entries[count++];
        static_assert(sizeof(entry.name) >= sizeof(info.name));
        std::memcpy(entry.name, info.name, std::strlen(info.name) + 1);
        entry.is_dir = info.type == LFS2_TYPE_DIR;
        entry.size = entry.is_dir ? 0 : info.size;
    }
    return lfs2_dir_close(&fs, &dir) || result < 0 ? -1 : count;
}

}  // namespace platform::flash
