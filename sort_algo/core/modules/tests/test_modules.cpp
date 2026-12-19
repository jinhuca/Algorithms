// Unit test for the sa core, run under MSVC's Native Unit Test framework (built by
// Algorithms.slnx, unit_tests folder). Unlike the header-based core/tests/test_core.cpp
// (which the MinGW/CMake build compiles against the generated .hpp), this one `import`s the
// C++20 modules directly, so it exercises the real module build (seq + family static libs
// via references). std comes from #includes (not `import std;`) to coexist with
// <CppUnitTest.h>.
#include <CppUnitTest.h>

#include <algorithm>
#include <vector>

import algorithms.sort.seq;
import algorithms.sort.trace;
import algorithms.sort.simple_sorts.bubble;
import algorithms.sort.simple_sorts.selection;
import algorithms.sort.simple_sorts.insertion;
import algorithms.sort.simple_sorts.cocktail;
import algorithms.sort.simple_sorts.cycle;
import algorithms.sort.efficient_sorts.merge;
import algorithms.sort.efficient_sorts.quick;
import algorithms.sort.efficient_sorts.heap;
import algorithms.sort.advanced_sorts.shell;
import algorithms.sort.advanced_sorts.radix;
import algorithms.sort.advanced_sorts.counting;
import algorithms.sort.advanced_sorts.bucket;
import algorithms.sort.gen;
import algorithms.sort.bench;

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
#define CHECK(cond) Assert::IsTrue(static_cast<bool>(cond), _CRT_WIDE(#cond))

namespace algorithms::sort {

TEST_CLASS(SortTests) {
public:
    TEST_METHOD(SortsAreCorrect) {
        const std::vector<double> input = {5, 3, 8, 1, 9, 2, 7, 4, 6, 0};
        auto check_sorts = [&](auto sortfn, const wchar_t* name) {
            std::vector<double> a = input;
            sortfn(a);
            Assert::IsTrue(std::is_sorted(a.begin(), a.end()), name);
        };
        check_sorts([](std::vector<double>& a) { algorithms::sort::bubble_sort(a); }, L"bubble");
        check_sorts([](std::vector<double>& a) { algorithms::sort::selection_sort(a); }, L"selection");
        check_sorts([](std::vector<double>& a) { algorithms::sort::insertion_sort(a); }, L"insertion");
        check_sorts([](std::vector<double>& a) { algorithms::sort::cocktail_sort(a); }, L"cocktail");
        check_sorts([](std::vector<double>& a) { algorithms::sort::cycle_sort(a); }, L"cycle");
        check_sorts([](std::vector<double>& a) { algorithms::sort::merge_sort(a); }, L"merge");
        check_sorts([](std::vector<double>& a) { algorithms::sort::quick_sort(a); }, L"quick");
        check_sorts([](std::vector<double>& a) { algorithms::sort::heap_sort(a); }, L"heap");
        check_sorts([](std::vector<double>& a) { algorithms::sort::shell_sort(a); }, L"shell");
        check_sorts([](std::vector<double>& a) { algorithms::sort::radix_sort(a); }, L"radix");
        check_sorts([](std::vector<double>& a) { algorithms::sort::counting_sort(a); }, L"counting");
        check_sorts([](std::vector<double>& a) { algorithms::sort::bucket_sort(a); }, L"bucket");
    }
    TEST_METHOD(BenchInstrumentation) {
        // gen + bench wired together, as the Analyzer uses them.
        auto data = algorithms::sort::gen::reversed(32);
        algorithms::sort::bench::counters c;
        algorithms::sort::bubble_sort(data, algorithms::sort::less{}, algorithms::sort::bench::count_into(c));
        CHECK(c.compare > 0 && c.swap > 0);

        auto base = algorithms::sort::gen::random(200, 7);
        auto r = algorithms::sort::bench::time_it([&] {
            auto v = base;
            algorithms::sort::insertion_sort(v);
            algorithms::sort::bench::do_not_optimize(v);
        }, 3, 1);
        CHECK(r.runs == 3);
    }
};

}  // namespace algorithms::sort
