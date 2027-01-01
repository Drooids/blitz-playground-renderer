// test_file.cpp - checks file_read_text / file_free_text (engine/core/file.cpp).
// Like the math tests: red until you write the function (TODO step3-A).
#include <cstdio>
#include <cstring>

#include "core/file.h"

static int g_total = 0;
static int g_failed = 0;

static void check(bool ok, const char* name) {
    ++g_total;
    if (!ok) ++g_failed;
    std::printf("%s  %s\n", ok ? "PASS" : "FAIL", name);
}

// Writes exactly `n` bytes to a file (binary mode, so nothing is converted).
static bool write_bytes(const char* path, const char* data, size_t n) {
    FILE* f = std::fopen(path, "wb");
    if (!f) return false;
    size_t wrote = std::fwrite(data, 1, n, f);
    std::fclose(f);
    return wrote == n;
}

int main() {
    const char* path = "blitz_test_file.tmp";

    // 1) A normal file comes back unchanged.
    write_bytes(path, "hello\nworld\n", 12);
    char* t = file_read_text(path);
    check(t && std::strcmp(t, "hello\nworld\n") == 0, "reads a normal file");
    file_free_text(t);

    // 2) Windows line endings are NOT converted ("rb" matters).
    write_bytes(path, "a\r\nb", 4);
    t = file_read_text(path);
    check(t && std::strlen(t) == 4 && t[1] == '\r', "keeps \\r\\n bytes exactly");
    file_free_text(t);

    // 3) An empty file gives an empty string, not nullptr.
    write_bytes(path, "", 0);
    t = file_read_text(path);
    check(t && t[0] == '\0', "empty file gives \"\" (not nullptr)");
    file_free_text(t);

    // 4) A missing file gives nullptr.
    std::remove(path);
    check(file_read_text("this_file_does_not_exist.glsl") == nullptr, "missing file gives nullptr");

    // 5) Freeing nullptr must be harmless.
    file_free_text(nullptr);
    check(true, "file_free_text(nullptr) does not crash");

    // 6) A directory is not a file. (On Linux fopen succeeds on a directory and ftell reports an absurd
    //    size; reading it must fail cleanly instead of overflowing. On Windows fopen itself fails.)
    check(file_read_text(".") == nullptr, "a directory is not a file: returns nullptr");

    std::printf("\n%d / %d passed\n", g_total - g_failed, g_total);
    return g_failed == 0 ? 0 : 1;
}
