// file.h - reading a whole text file into memory (we need it to load shader source code).
//
// Memory rule (C style): file_read_text hands you a buffer that YOU now own.
// When you are done with it, give it back with file_free_text. Nothing frees it for you.
// Docs: docs/modules/core.md
#pragma once

// Reads the whole file at `path` and returns its contents as a NUL-terminated string
// (a '\0' byte after the last character, so it can be used like any C string).
// Returns nullptr if the file cannot be opened or read, if it is not a regular readable file
// (for example a directory), or if it is larger than 1 GiB. An empty file gives "" (not nullptr).
// The bytes are returned exactly as stored: no line-ending conversion.
char* file_read_text(const char* path);

// Frees a buffer returned by file_read_text. Safe to call with nullptr.
void file_free_text(char* text);
