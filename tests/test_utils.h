 
 
 
 
 
 
 
 
 
 
#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include <iostream>

static int g_passed = 0;
static int g_failed = 0;

 
#define CHECK(condition, name)                                          \
    do {                                                                \
        if (condition) { g_passed++; std::cout << "  [PASS] " << name << "\n"; } \
        else { g_failed++; std::cout << "  [FAIL] " << name             \
                  << "  (line " << __LINE__ << ")\n"; }                 \
    } while (0)

 
static int testSummary() {
    std::cout << "\n" << g_passed << " passed, " << g_failed << " failed.\n";
    return g_failed == 0 ? 0 : 1;
}

#endif  
