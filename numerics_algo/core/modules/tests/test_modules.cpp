// Unit test for the nu (numerics) core, run under MSVC's Native Unit Test framework (built by
// Algorithms.slnx, unit_tests folder). It `import`s the C++20 modules directly. std comes from
// #includes (not `import std;`) to coexist with <CppUnitTest.h>.
#include <CppUnitTest.h>

#include <cmath>
#include <cstdint>
#include <optional>
#include <vector>

import algorithms.numerics.number_theory;
import algorithms.numerics.primes;
import algorithms.numerics.numerical;
import algorithms.numerics.crt;
import algorithms.numerics.miller_rabin;
import algorithms.numerics.pollard_rho;
import algorithms.numerics.gaussian;

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
#define CHECK(cond) Assert::IsTrue(static_cast<bool>(cond), _CRT_WIDE(#cond))

namespace algorithms::numerics {

TEST_CLASS(NumericsTests) {
public:
    TEST_METHOD(NumberTheory) {
        CHECK(gcd(48, 36) == 12);
        CHECK(gcd(17, 0) == 17);
        CHECK(lcm(4, 6) == 12);
        CHECK(lcm(0, 5) == 0);

        // extended gcd: g == gcd and a*x + b*y == g
        for (std::int64_t a = -20; a <= 20; ++a)
            for (std::int64_t b = -20; b <= 20; ++b) {
                const auto e = egcd(a, b);
                CHECK(e.g == static_cast<std::int64_t>(gcd(static_cast<std::uint64_t>(a < 0 ? -a : a),
                                                           static_cast<std::uint64_t>(b < 0 ? -b : b))));
                CHECK(a * e.x + b * e.y == e.g);
            }

        CHECK(mod_pow(3, 5, 7) == 5);          // 243 mod 7
        CHECK(mod_pow(2, 10, 1000) == 24);     // 1024 mod 1000
        CHECK(mod_pow(7, 0, 13) == 1);

        // modular inverse: a * inv ≡ 1 (mod m) when coprime; 0 otherwise
        for (std::uint64_t m : {7u, 13u, 100u}) {
            for (std::uint64_t a = 1; a < m; ++a) {
                const std::uint64_t inv = mod_inverse(a, m);
                if (gcd(a, m) == 1) CHECK((a % m) * inv % m == 1);
                else CHECK(inv == 0);
            }
        }
    }

    TEST_METHOD(Primes) {
        CHECK(!is_prime(0)); CHECK(!is_prime(1)); CHECK(is_prime(2)); CHECK(is_prime(3));
        CHECK(!is_prime(4)); CHECK(is_prime(97)); CHECK(!is_prime(100));
        CHECK(is_prime(7919));                 // 1000th prime
        CHECK(!is_prime(7919ull * 7919ull));

        const std::vector<std::uint64_t> p30 = sieve(30);
        const std::vector<std::uint64_t> expect{2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
        CHECK(p30 == expect);
        // the sieve agrees with is_prime
        for (std::uint64_t k = 0; k <= 200; ++k) {
            const bool inSieve = [&] { for (std::uint64_t q : sieve(200)) if (q == k) return true; return false; }();
            CHECK(inSieve == is_prime(k));
        }

        // 360 = 2^3 * 3^2 * 5, and the factors re-multiply to n
        const auto f = factorize(360);
        CHECK(f.size() == 3);
        CHECK(f[0].prime == 2 && f[0].exponent == 3);
        CHECK(f[1].prime == 3 && f[1].exponent == 2);
        CHECK(f[2].prime == 5 && f[2].exponent == 1);
        for (std::uint64_t n : {1u, 2u, 97u, 360u, 1000u, 999983u}) {
            std::uint64_t prod = 1;
            for (const auto& pp : factorize(n))
                for (unsigned e = 0; e < pp.exponent; ++e) prod *= pp.prime;
            CHECK(prod == n);
        }
    }

    TEST_METHOD(Numerical) {
        auto sq = [](double x) { return x * x - 2.0; };     // root at sqrt(2)
        auto dsq = [](double x) { return 2.0 * x; };
        CHECK(std::abs(bisection(sq, 0.0, 2.0) - std::sqrt(2.0)) < 1e-9);
        CHECK(std::abs(newton(sq, dsq, 1.0) - std::sqrt(2.0)) < 1e-9);

        auto parab = [](double x) { return x * x; };        // ∫_0^1 x^2 = 1/3
        CHECK(std::abs(trapezoid(parab, 0.0, 1.0) - 1.0 / 3.0) < 1e-3);
        const double sErr = std::abs(simpson(parab, 0.0, 1.0) - 1.0 / 3.0);
        CHECK(sErr < 1e-12);                                 // Simpson is exact for quadratics
    }

    TEST_METHOD(Crt) {
        // x ≡ 2 (mod 3), x ≡ 3 (mod 5), x ≡ 2 (mod 7) → x = 23 (mod 105)
        const auto r = crt(std::vector<std::int64_t>{2, 3, 2}, std::vector<std::int64_t>{3, 5, 7});
        CHECK(r.has_value());
        CHECK(r->m == 105);
        CHECK(r->r == 23);
        // non-coprime but compatible: x ≡ 1 (mod 6), x ≡ 7 (mod 8) → mod lcm 24
        const auto r2 = crt(1, 6, 7, 8);
        CHECK(r2.has_value());
        CHECK(r2->m == 24);
        CHECK(r2->r % 6 == 1 && r2->r % 8 == 7);
        // incompatible: x ≡ 0 (mod 2), x ≡ 1 (mod 4)
        CHECK(!crt(0, 2, 1, 4).has_value());
    }

    TEST_METHOD(MillerRabin) {
        for (std::uint64_t n = 0; n <= 10000; ++n) CHECK(is_prime_mr(n) == is_prime(n));
        CHECK(is_prime_mr((1ull << 61) - 1));            // Mersenne prime 2^61 - 1
        CHECK(!is_prime_mr((1ull << 61) - 2));
        CHECK(is_prime_mr(1000000007ull));
        CHECK(!is_prime_mr(1000000007ull * 1000000009ull));   // product of two primes
    }

    TEST_METHOD(PollardRho) {
        for (std::uint64_t n : {1ull, 2ull, 97ull, 360ull,
                                1000000007ull * 1000000009ull,   // large semiprime
                                (1ull << 40) + 15ull}) {
            const auto f = factorize_fast(n);
            std::uint64_t prod = 1;
            for (const auto& pp : f) {
                CHECK(is_prime_mr(pp.prime));                 // every factor is prime
                for (unsigned e = 0; e < pp.exponent; ++e) prod *= pp.prime;
            }
            if (n >= 2) CHECK(prod == n);                     // and they re-multiply to n
        }
        // agrees with trial-division factorize on a small number
        CHECK(factorize_fast(360).size() == factorize(360).size());
    }

    TEST_METHOD(Gaussian) {
        // 2x + y = 5 ; x - y = 1  → x = 2, y = 1
        const matrix A{{2, 1}, {1, -1}};
        const auto x = solve(A, std::vector<double>{5, 1});
        CHECK(x.has_value());
        CHECK(std::abs((*x)[0] - 2.0) < 1e-9);
        CHECK(std::abs((*x)[1] - 1.0) < 1e-9);
        CHECK(std::abs(determinant(A) - (-3.0)) < 1e-9);      // 2·(-1) - 1·1 = -3
        CHECK(std::abs(determinant(matrix{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}})) < 1e-6);  // singular → 0
        CHECK(!solve(matrix{{1, 2}, {2, 4}}, std::vector<double>{1, 2}).has_value());  // singular
    }
};

}  // namespace algorithms::numerics
