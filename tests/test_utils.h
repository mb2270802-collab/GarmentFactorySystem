// =====================================================================
//  test_utils.h  -  Tiny shared test helper (no external libraries)
//
//  Usage in any tests/*_tests.cpp:
//      #include "test_utils.h"
//      int main() {
//          CHECK(1 + 1 == 2, "basic math");
//          return testSummary();
//      }
// =====================================================================
#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include <iostream>

static int g_passed = 0;
static int g_failed = 0;

// Prints PASS/FAIL for one condition and counts it.
#define CHECK(condition, name)                                          \
    do {                                                                \
        if (condition) { g_passed++; std::cout << "  [PASS] " << name << "\n"; } \
        else { g_failed++; std::cout << "  [FAIL] " << name             \
                  << "  (line " << __LINE__ << ")\n"; }                 \
    } while (0)

// Call at the end of main(): prints totals, returns 0 only if all passed.
static int testSummary() {
    std::cout << "\n" << g_passed << " passed, " << g_failed << " failed.\n";
    return g_failed == 0 ? 0 : 1;
}

#endif // TEST_UTILS_H
