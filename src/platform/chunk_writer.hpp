#pragma once

#include "platform/storage.hpp"
#if !PICOCALC_HOST
#include "platform/flash_store.hpp"
#endif

namespace platform {

// A list/matrix header and its PSRAM chunks form one LittleFS transaction.
// Do not publish a new length until every chunk has reached the file.
class ChunkWriter {
public:
    ChunkWriter(const Storage& storage, const char* path) : storage_(storage), path_(path) {}
    ChunkWriter(const ChunkWriter&) = delete;
    ChunkWriter& operator=(const ChunkWriter&) = delete;

    ~ChunkWriter() {
#if !PICOCALC_HOST
        if (started_ && storage_.internal()) {
            flash::finish(false);
        }
#endif
    }

    bool write(const uint8_t* buf, size_t len) {
#if !PICOCALC_HOST
        if (storage_.internal()) {
            if (!started_ && !flash::begin(path_)) {
                return false;
            }
            started_ = true;
            return flash::chunk(buf, len);
        }
#endif
        if (started_) {
            return storage_.append_file(path_, buf, len);
        }
        started_ = storage_.write_file(path_, buf, len);
        return started_;
    }

    bool commit() {
#if !PICOCALC_HOST
        if (storage_.internal()) {
            started_ = false;
            return flash::finish(true);
        }
#endif
        return started_;
    }

private:
    const Storage& storage_;
    const char* path_;
    bool started_ = false;
};

}  // namespace platform
