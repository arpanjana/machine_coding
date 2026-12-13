// Entry point for the judge binary.
//   ./judge_bin --list      -> prints "<index>\t<name>\t<description>" per test
//   ./judge_bin --run <i>   -> runs test i; exit 0 = pass, 1 = fail
#include <cstdlib>
#include <cstring>
#include <exception>
#include <iostream>

int main(int argc, char** argv) {
    auto& tests = judge::registry();
    if (argc >= 2 && std::strcmp(argv[1], "--list") == 0) {
        for (size_t i = 0; i < tests.size(); ++i)
            std::cout << i << '\t' << tests[i].name << '\t' << tests[i].description << '\n';
        return 0;
    }
    if (argc >= 3 && std::strcmp(argv[1], "--run") == 0) {
        size_t i = std::strtoul(argv[2], nullptr, 10);
        if (i >= tests.size()) { std::cerr << "no such test\n"; return 2; }
        try {
            tests[i].fn();
        } catch (const judge::Failure& f) {
            std::cout << "FAIL: " << f.what() << std::endl;
            return 1;
        } catch (const std::exception& e) {
            std::cout << "FAIL: uncaught exception: " << e.what() << std::endl;
            return 1;
        } catch (...) {
            std::cout << "FAIL: uncaught non-std exception" << std::endl;
            return 1;
        }
        std::cout << "PASS" << std::endl;
        return 0;
    }
    std::cerr << "usage: " << argv[0] << " --list | --run <index>\n";
    return 2;
}
