module;

export module algorithms.numerics.primes;

import std;
// Header-twin include hints.
//#include <cstdint>
//#include <vector>

// Primality and factorization by trial division, plus the Sieve of Eratosthenes. Exact over
// u64; the trial-division routines are O(sqrt n), so keep n modest (demo scale).
export namespace algorithms::numerics {

  // Is n prime? Trial division by 2, 3, then 6k±1 up to sqrt(n).
  [[nodiscard]] inline bool is_prime(std::uint64_t n) {
    if(n < 2) return false;
    if(n % 2 == 0) return n == 2;
    if(n % 3 == 0) return n == 3;
    for(std::uint64_t i = 5; i * i <= n; i += 6)
      if(n % i == 0 || n % (i + 2) == 0) return false;
    return true;
  }

  // All primes <= n, ascending (Sieve of Eratosthenes).
  [[nodiscard]] inline std::vector<std::uint64_t> sieve(std::uint64_t n) {
    std::vector<std::uint64_t> primes;
    if(n < 2) return primes;
    std::vector<bool> composite(static_cast<std::size_t>(n) + 1, false);
    for(std::uint64_t i = 2; i <= n; ++i) {
      if(composite[static_cast<std::size_t>(i)]) continue;
      primes.push_back(i);
      for(std::uint64_t j = i * i; j <= n; j += i) composite[static_cast<std::size_t>(j)] = true;
    }
    return primes;
  }

  // Prime factorization as ascending {prime, exponent} pairs; factorize(0) and factorize(1) are empty.
  struct prime_power { std::uint64_t prime; unsigned exponent; };
  [[nodiscard]] inline std::vector<prime_power> factorize(std::uint64_t n) {
    std::vector<prime_power> f;
    for(std::uint64_t p = 2; p * p <= n; ++p) {
      if(n % p) continue;
      unsigned e = 0;
      while(n % p == 0) { n /= p; ++e; }
      f.push_back({p, e});
    }
    if(n > 1) f.push_back({n, 1});
    return f;
  }

}  // namespace algorithms::numerics
