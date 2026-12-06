#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include "../include/models.h"
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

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

inline bool near(double a, double b) {
    return std::fabs(a - b) < 1e-6;
}

inline bool sameInv(const Invoice& a, const Invoice& b) {
    return a.invoiceID == b.invoiceID && a.type == b.type && a.partyID == b.partyID &&
           near(a.totalAmount, b.totalAmount) && near(a.paidAmount, b.paidAmount) &&
           near(a.remainingAmount, b.remainingAmount) && a.date == b.date;
}

inline std::string idOf(int i) {
    std::ostringstream os;
    os << "INV-" << (i < 100 ? "0" : "") << (i < 10 ? "0" : "") << i;
    return os.str();
}

inline std::string idsFrom(const std::string& text, std::string::size_type from = 0) {
    std::string result;
    for (std::string::size_type p = text.find("INV-", from); p != std::string::npos; p = text.find("INV-", p + 4))
        if (p + 7 <= text.size()) result += text.substr(p, 7) + ",";
    return result;
}

#endif
