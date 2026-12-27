#pragma once

#include "platform/storage.hpp"

namespace platform::flash {

// Private attributes of the volume root, independent of files on either drive.
enum class Preference : uint8_t { kPower = 1, kMode = 2, kLanguage = 3 };
bool mount();
bool ready();
int get(Preference key, void* data, size_t len);  // 0 if unset, -1 on error
bool set(Preference key, const void* data, size_t len);

long size(const char* path);
bool missing(const char* path);
int read(const char* path, size_t offset, uint8_t* buf, size_t len);
bool write(const char* path, const uint8_t* buf, size_t len, bool append = false);
bool begin(const char* path, bool append = false);
bool chunk(const uint8_t* buf, size_t len);
bool finish(bool commit);
bool take_write_error();
bool mkdir(const char* path);
bool rename(const char* from, const char* to);
bool remove(const char* path, bool directory);
int list(const char* path, Storage::DirEntry* entries, int max_entries, int skip);

}  // namespace platform::flash
