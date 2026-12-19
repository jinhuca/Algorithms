#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of numerical.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project numerics_algo --ns nu
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the nu core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "nu core requires a C++20 compiler (GCC >= 11)."
#endif

// Floating-point numerical methods: root-finding (bisection, Newton–Raphson) and quadrature
// (composite trapezoidal and Simpson's rules). The function f (and derivative df) are template
// parameters, so this module needs nothing from the standard library.
namespace algorithms::numerics {
  // A root of f in [a, b] by bisection. Precondition: f(a) and f(b) have opposite signs.
  template <class F>
  [[nodiscard]] double bisection(F f, double a, double b, int iters = 100) {
    double fa = f(a);
    for(int i = 0; i < iters; ++i) {
      const double m = 0.5 * (a + b);
      const double fm = f(m);
      if((fa < 0.0) == (fm < 0.0)) { a = m; fa = fm; }
      else { b = m; }
    }
    return 0.5 * (a + b);
  }

  // A root of f by Newton–Raphson from x0, using derivative df. Stops early if df hits 0.
  template <class F, class DF>
  [[nodiscard]] double newton(F f, DF df, double x0, int iters = 50) {
    double x = x0;
    for(int i = 0; i < iters; ++i) {
      const double d = df(x);
      if(d == 0.0) break;
      x -= f(x) / d;
    }
    return x;
  }

  // Composite trapezoidal estimate of the integral of f over [a, b] with n subintervals.
  template <class F>
  [[nodiscard]] double trapezoid(F f, double a, double b, int n = 1000) {
    if(n < 1) n = 1;
    const double h = (b - a) / n;
    double s = 0.5 * (f(a) + f(b));
    for(int i = 1; i < n; ++i) s += f(a + i * h);
    return s * h;
  }

  // Composite Simpson's-rule estimate of the integral of f over [a, b] (n rounded up to even).
  template <class F>
  [[nodiscard]] double simpson(F f, double a, double b, int n = 1000) {
    if(n < 2) n = 2;
    if(n % 2) ++n;
    const double h = (b - a) / n;
    double s = f(a) + f(b);
    for(int i = 1; i < n; ++i) s += (i % 2 ? 4.0 : 2.0) * f(a + i * h);
    return s * h / 3.0;
  }
}  // namespace algorithms::numerics
