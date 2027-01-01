// blitz_test.h - a tiny helper for writing tests. No framework to install.
//
// A test is a normal program (see test_file.cpp for a short one). It calls blitz_check() for
// each thing it wants to verify, then returns blitz_finish() from main().
//   * PASS/FAIL lines are printed, one per check, with the name you gave.
//   * The program's exit code is 0 when everything passed, 1 otherwise. CTest uses that.
//   * Return blitz_skip("reason") instead when a test cannot run here (for example, no OpenGL).
//     Exit code 77 means "skipped" to CTest (see cmake/BlitzTests.cmake).
// Docs: docs/testing.md
#pragma once
#include <cmath>
#include <cstdio>

namespace blitz_test {
struct State {
    int total = 0;
    int failed = 0;
};
inline State& state() {
    static State s;   // one counter shared by the whole test program
    return s;
}
}  // namespace blitz_test

// Records one check. Returns `ok` so you can write:  if (!blitz_check(...)) return ...;
inline bool blitz_check(bool ok, const char* name) {
    ++blitz_test::state().total;
    if (!ok) ++blitz_test::state().failed;
    std::printf("%s  %s\n", ok ? "PASS" : "FAIL", name);
    return ok;
}

// Compares two floats with a tolerance (floating point maths is never exactly equal).
inline bool blitz_near(float got, float expected, const char* name, float eps = 1e-4f) {
    const bool ok = std::fabs(got - expected) <= eps;
    ++blitz_test::state().total;
    if (!ok) ++blitz_test::state().failed;
    if (ok) std::printf("PASS  %s\n", name);
    else std::printf("FAIL  %s   (got %g, expected %g)\n", name, got, expected);
    return ok;
}

// Prints the summary and returns the exit code for main().
inline int blitz_finish() {
    const auto& s = blitz_test::state();
    std::printf("\n%d / %d passed\n", s.total - s.failed, s.total);
    return s.failed == 0 ? 0 : 1;
}

inline int blitz_skip(const char* reason) {
    std::printf("SKIP  %s\n", reason);
    return 77;
}
