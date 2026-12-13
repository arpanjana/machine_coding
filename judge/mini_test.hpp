// Tiny test framework used by the hidden-test judge.
// Each TEST registers itself; judge_main.cpp runs one test per process so a
// crash or deadlock in one test cannot hide the result of the others.
#pragma once
#include <functional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace judge {

struct TestCase {
    std::string name;
    std::string description;
    std::function<void()> fn;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> r;
    return r;
}

struct Registrar {
    Registrar(const char* name, const char* desc, void (*fn)()) {
        registry().push_back({name, desc, fn});
    }
};

struct Failure : std::runtime_error {
    using std::runtime_error::runtime_error;
};

}  // namespace judge

#define JUDGE_CAT2(a, b) a##b
#define JUDGE_CAT(a, b) JUDGE_CAT2(a, b)

#define TEST(name, desc)                                                     \
    static void name();                                                      \
    static judge::Registrar JUDGE_CAT(judge_reg_, name)(#name, desc, &name); \
    static void name()

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::ostringstream judge_os_;                                    \
            judge_os_ << "CHECK(" #cond ") failed at line " << __LINE__;     \
            throw judge::Failure(judge_os_.str());                           \
        }                                                                    \
    } while (0)

#define CHECK_EQ(actual, expected)                                           \
    do {                                                                     \
        auto judge_a_ = (actual);                                            \
        auto judge_e_ = (expected);                                          \
        if (!(judge_a_ == judge_e_)) {                                       \
            std::ostringstream judge_os_;                                    \
            judge_os_ << "CHECK_EQ(" #actual ", " #expected ") failed at line " \
                      << __LINE__ << ": got " << judge_a_ << ", expected "   \
                      << judge_e_;                                           \
            throw judge::Failure(judge_os_.str());                           \
        }                                                                    \
    } while (0)
