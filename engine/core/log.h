// log.h - the simplest possible logging.
//
// Usage:   LOG_INFO("window is %d x %d", w, h);
//          LOG_ERROR("could not open %s", path);
//
// These are macros that wrap printf. Errors go to stderr, everything else to stdout.
#pragma once
#include <cstdio>

#define LOG_INFO(...)                 \
    do {                              \
        std::printf("[info]  ");      \
        std::printf(__VA_ARGS__);     \
        std::printf("\n");            \
    } while (0)

#define LOG_ERROR(...)                \
    do {                              \
        std::fprintf(stderr, "[error] "); \
        std::fprintf(stderr, __VA_ARGS__); \
        std::fprintf(stderr, "\n");   \
    } while (0)
