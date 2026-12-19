// Unit test for the se core, run under MSVC's Native Unit Test framework (built by
// Algorithms.slnx, unit_tests folder). It `import`s the C++20 modules directly (seq + the
// search families as static libs via references), so it exercises the real module build
// rather than the generated header twin. std comes from #includes (not `import std;`) to
// coexist with <CppUnitTest.h>.
#include <CppUnitTest.h>

#include <vector>

import algorithms.search.seq;
import algorithms.search.trace;
import algorithms.search.sequential_searches.linear;
import algorithms.search.sorted_searches.binary;
import algorithms.search.sorted_searches.fibonacci;
import algorithms.search.gen;
import algorithms.search.bench;

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
#define CHECK(cond) Assert::IsTrue(static_cast<bool>(cond), _CRT_WIDE(#cond))

namespace algorithms::search {

TEST_CLASS(SearchTests) {
public:
    TEST_METHOD(BinaryFindsPresent) {
        std::vector<double> a = algorithms::search::gen::sorted(64);
        const double present = algorithms::search::gen::present_target(a, 0.5);
        CHECK(algorithms::search::binary_search(a, present) != algorithms::search::nil);
    }
    TEST_METHOD(FibonacciFindsPresent) {
        std::vector<double> a = algorithms::search::gen::sorted(64);
        const double present = algorithms::search::gen::present_target(a, 0.5);
        CHECK(algorithms::search::fibonacci_search(a, present) != algorithms::search::nil);
    }
    TEST_METHOD(LinearRejectsMissing) {
        std::vector<double> a = algorithms::search::gen::sorted(64);
        CHECK(algorithms::search::linear_search(a, algorithms::search::gen::missing_target(a)) == algorithms::search::nil);
    }
    TEST_METHOD(BenchCountsProbes) {
        std::vector<double> a = algorithms::search::gen::sorted(64);
        const double present = algorithms::search::gen::present_target(a, 0.5);
        algorithms::search::bench::counters c;
        algorithms::search::binary_search(a, present, algorithms::search::less{}, algorithms::search::bench::count_into(c));
        CHECK(c.probes() > 0);
    }
};

}  // namespace algorithms::search
