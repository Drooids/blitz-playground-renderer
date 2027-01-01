// file.cpp - see file.h.
#include "core/file.h"

#include <cstdio>
#include <cstdlib>

#include "core/log.h"

// Files bigger than this are refused (see file.h). The limit is also a safety net: on Linux, fopen
// succeeds on a DIRECTORY, and ftell then reports an absurd size (LONG_MAX). Without a limit the
// "+ 1" below would overflow and we would ask malloc for 8 exabytes.
static const long kMaxFileSize = 1L << 30;   // 1 GiB

char* file_read_text(const char* path) {
    // "rb" = binary mode: on Windows, text mode rewrites "\r\n" to "\n" while reading, so the
    // number of bytes read would no longer match the size we measure below.
    FILE* f = std::fopen(path, "rb");
    if (!f) {
        return nullptr;
    }

    // Find the size. fseek and ftell can fail, so check both.
    if (std::fseek(f, 0, SEEK_END) != 0) {
        std::fclose(f);
        return nullptr;
    }
    long size = std::ftell(f);
    if (size < 0 || size > kMaxFileSize || std::fseek(f, 0, SEEK_SET) != 0) {
        std::fclose(f);
        return nullptr;
    }

    // Ask for memory: one extra byte for the '\0' that ends a C string.
    char* text = static_cast<char*>(std::malloc(static_cast<size_t>(size) + 1));
    if (!text) {
        std::fclose(f);
        return nullptr;
    }

    // Read the file. Reading fewer bytes than the size means something went wrong (an I/O error,
    // or the file shrank while we read it): do not hand back half a file.
    size_t got = std::fread(text, 1, static_cast<size_t>(size), f);
    std::fclose(f);
    if (got != static_cast<size_t>(size)) {
        std::free(text);
        return nullptr;
    }

    text[got] = '\0';
    return text;
}

void file_free_text(char* text) {
    std::free(text);
}
