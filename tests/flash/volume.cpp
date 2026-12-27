// Exercise the production LittleFS and chunked writer on emulated NOR flash.
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "platform/flash_device.hpp"
#include "platform/flash_store.hpp"
#include "ui/chrome.hpp"
#include "ui/language.hpp"

using namespace platform::flash;
using namespace platform::flash::device;

static uint8_t bytes[kEnd - kBegin];
static int budget = -1;
static int operations;

namespace platform::flash::device {
bool check_layout() {
    return true;
}

const uint8_t* mapped(uint32_t off) {
    assert(off >= kBegin && off < kEnd);
    return &bytes[off - kBegin];
}

bool change(uint32_t off, const void* src) {
    const auto n = src ? kPage : kSector;
    assert(off >= kBegin && off + n <= kEnd && off % n == 0);
    ++operations;
    if (budget == 0) {
        return false;
    }
    if (budget > 0) {
        --budget;
    }
    auto* p = &bytes[off - kBegin];
    if (src) {
        const auto* data = static_cast<const uint8_t*>(src);
        for (size_t i = 0; i < n; ++i) {
            assert((p[i] & data[i]) == data[i]);
            p[i] = data[i];
        }
    } else {
        std::memset(p, 0xff, n);
    }
    return true;
}
}  // namespace platform::flash::device

// Only the notice sink is mocked. Use the same language code and LittleFS
// attributes as the firmware, including the write counter above.
void ui::set_notice(const char*, bool) {
    std::abort();
}

static void check_language() {
    using platform::MenuLanguage;
    const auto check = [](const char* expected) {
        char data[2]{};
        assert(get(Preference::kLanguage, data, sizeof(data)) == 2);
        assert(std::memcmp(data, expected, sizeof(data)) == 0);
    };
    int before = operations;
    ui::load_language();
    assert(ui::prefers_english());
    ui::load_language(MenuLanguage::kEnglish);
    assert(ui::prefers_english() && operations == before);

    ui::load_language(MenuLanguage::kFrench);
    check("FR");
    before = operations;
    ui::load_language();
    assert(!ui::prefers_english());
    ui::load_language(MenuLanguage::kFrench);
    assert(!ui::prefers_english() && operations == before);
    ui::load_language(MenuLanguage::kEnglish);
    check("EN");
    ui::load_language();
    assert(ui::prefers_english());

    ui::toggle_language();
    check("fr");
    before = operations;
    ui::load_language(MenuLanguage::kEnglish);
    assert(!ui::prefers_english() && operations == before);
    ui::toggle_language();
    check("en");
    before = operations;
    ui::load_language(MenuLanguage::kFrench);
    assert(ui::prefers_english() && operations == before);
    std::puts("PASS language defaults, HELP choices and unchanged flash on restart");
}

static const char* const file = "/picocalc/list.dat";
static uint8_t chunk_data[2048];
static const uint8_t old[] = {7, 42, 33};

static void check_old() {
    uint8_t copy[sizeof(old)]{};
    assert(size(file) == sizeof(old));
    assert(read(file, 0, copy, sizeof(copy)) == sizeof(old));
    assert(std::memcmp(copy, old, sizeof(old)) == 0);
}

static bool stream(int chunks) {
    if (!begin(file)) {
        return false;
    }
    for (int i = 0; i < chunks; ++i) {
        std::memset(chunk_data, i + 1, sizeof(chunk_data));
        if (!chunk(chunk_data, sizeof(chunk_data))) {
            return finish(false);
        }
    }
    return finish(true);
}

int main(int argc, char** argv) {
    std::memset(bytes, 0xff, sizeof(bytes));
    if (argc == 2 && !std::strcmp(argv[1], "foreign")) {
        bytes[sizeof(bytes) - 1] = 0;
        assert(!mount() && operations == 0);
        return 0;
    }
    assert(mount() && ready());
    if (argc == 2 && !std::strcmp(argv[1], "language")) {
        check_language();
        return 0;
    }
    assert(mkdir("/picocalc") && mkdir("/picocalc"));
    assert(missing(file));
    assert(write(file, old, sizeof(old)));
    assert(set(Preference::kMode, old, sizeof(old)));
    if (argc == 2) {
        budget = std::atoi(argv[1]);
        assert(!stream(40));
        budget = -1;
        assert(take_write_error() && !take_write_error());
        check_old();
        return 0;
    }
    // A replacement too large for the remaining volume cannot publish a
    // partial list. Both the old file and the mode record must still work.
    assert(!stream(sizeof(bytes) / sizeof(chunk_data)));
    check_old();
    uint8_t value[sizeof(old)]{};
    assert(get(Preference::kMode, value, sizeof(value)) == sizeof(old));
    assert(std::memcmp(value, old, sizeof(old)) == 0);
    assert(stream(40) && size(file) == 40 * sizeof(chunk_data));
    assert(read(file, sizeof(chunk_data) - 1, value, 2) == 2 && value[0] == 1 && value[1] == 2);
    assert(write(file, old, sizeof(old), true));
    assert(size(file) == 40 * sizeof(chunk_data) + sizeof(old));
    const char* other = "/picocalc/other";
    assert(mkdir(other));
    assert(!platform::flash::rename(file, other) && !remove("/picocalc", true));
    platform::Storage::DirEntry entry{};
    assert(list("/picocalc", &entry, 1, 0) == 1);
    assert(list("/picocalc", &entry, 1, 1) == 1);
    assert(list("/picocalc", &entry, 1, 2) == 0);
    assert(remove(other, true) && platform::flash::rename(file, other) && missing(file));
    assert(!remove(other, true) && remove(other, false));
    assert(remove("/picocalc", true));
    std::printf(
        "PASS %zu-byte flash volume, full storage, multi-block replacement and directory "
        "operations\n",
        sizeof(bytes));
}
