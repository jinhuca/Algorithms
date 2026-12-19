#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of gaussian.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project numerics_algo --ns nu
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the nu core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "nu core requires a C++20 compiler (GCC >= 11)."
#endif

// Header-twin include hints.
#include <vector>
#include <optional>
#include <cmath>
#include <cstddef>
#include <utility>

// Dense linear algebra over doubles by Gaussian elimination with partial pivoting: solve a square
// system A x = b, and the determinant of a square matrix.
namespace algorithms::numerics {

  using matrix = std::vector<std::vector<double>>;

  // Solve A x = b for an n×n A. Returns the solution, or nullopt if A is singular (a pivot is ~0).
  [[nodiscard]] inline std::optional<std::vector<double>> solve(matrix A, std::vector<double> b) {
    const std::size_t n = A.size();
    for(std::size_t col = 0; col < n; ++col) {
      std::size_t piv = col;                                   // partial pivot: largest |entry|
      for(std::size_t r = col + 1; r < n; ++r)
        if(std::abs(A[r][col]) > std::abs(A[piv][col])) piv = r;
      if(std::abs(A[piv][col]) < 1e-12) return std::nullopt;   // singular
      std::swap(A[piv], A[col]);
      std::swap(b[piv], b[col]);
      for(std::size_t r = col + 1; r < n; ++r) {               // eliminate below
        const double f = A[r][col] / A[col][col];
        for(std::size_t c = col; c < n; ++c) A[r][c] -= f * A[col][c];
        b[r] -= f * b[col];
      }
    }
    std::vector<double> x(n, 0.0);                                // back-substitution
    for(std::size_t i = n; i-- > 0;) {
      double s = b[i];
      for(std::size_t c = i + 1; c < n; ++c) s -= A[i][c] * x[c];
      x[i] = s / A[i][i];
    }
    return x;
  }

  // Determinant of a square matrix (product of pivots, sign flipped per row swap). 0 if singular.
  [[nodiscard]] inline double determinant(matrix A) {
    const std::size_t n = A.size();
    double det = 1.0;
    for(std::size_t col = 0; col < n; ++col) {
      std::size_t piv = col;
      for(std::size_t r = col + 1; r < n; ++r)
        if(std::abs(A[r][col]) > std::abs(A[piv][col])) piv = r;
      if(std::abs(A[piv][col]) < 1e-15) return 0.0;
      if(piv != col) { std::swap(A[piv], A[col]); det = -det; }
      det *= A[col][col];
      for(std::size_t r = col + 1; r < n; ++r) {
        const double f = A[r][col] / A[col][col];
        for(std::size_t c = col; c < n; ++c) A[r][c] -= f * A[col][c];
      }
    }
    return det;
  }

}  // namespace algorithms::numerics
