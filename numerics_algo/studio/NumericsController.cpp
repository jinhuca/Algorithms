#include "NumericsController.h"

#include <QPointF>
#include <QStringList>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <optional>
#include <utility>

namespace algorithms::numerics::studio {

namespace {

// Group digits of a non-negative integer with thin spaces for readability (e.g. 600 851 475 143).
QString grouped(std::uint64_t v) {
    QString s = QString::number(v);
    QString out;
    int c = 0;
    for (int i = s.size() - 1; i >= 0; --i) {
        out.prepend(s[i]);
        if (++c % 3 == 0 && i != 0)
            out.prepend(QChar(0x2009));  // thin space
    }
    return out;
}

std::uint64_t parseU64(const QString& s, std::uint64_t fallback = 0) {
    bool ok = false;
    const qulonglong v = s.trimmed().toULongLong(&ok);
    return ok ? static_cast<std::uint64_t>(v) : fallback;
}

std::int64_t parseI64(const QString& s, std::int64_t fallback = 0) {
    bool ok = false;
    const qlonglong v = s.trimmed().toLongLong(&ok);
    return ok ? static_cast<std::int64_t>(v) : fallback;
}

// The Root Finder's preset functions, each with its derivative (for Newton).
struct Preset {
    const char* name;
    double (*f)(double);
    double (*df)(double);
};
double f0(double x) { return x * x - 2.0; }
double d0(double x) { return 2.0 * x; }
double f1(double x) { return x * x * x - x - 2.0; }
double d1(double x) { return 3.0 * x * x - 1.0; }
double f2(double x) { return std::cos(x) - x; }
double d2(double x) { return -std::sin(x) - 1.0; }
double f3(double x) { return (x - 1.0) * (x - 2.0) * (x - 3.0); }
double d3(double x) { return 3.0 * x * x - 12.0 * x + 11.0; }

const std::array<Preset, 4> kPresets = {{
    {"x\u00B2 \u2212 2", f0, d0},
    {"x\u00B3 \u2212 x \u2212 2", f1, d1},
    {"cos x \u2212 x", f2, d2},
    {"(x\u22121)(x\u22122)(x\u22123)", f3, d3},
}};

// Integration preset functions. e^(\u2212x\u00B2) has no elementary antiderivative — a good
// showcase for numerical integration.
struct IntPreset {
    const char* name;
    double (*f)(double);
};
double g0(double x) { return x * x; }
double g1(double x) { return std::sin(x); }
double g2(double x) { return 1.0 / (1.0 + x * x); }
double g3(double x) { return std::exp(-x * x); }

const std::array<IntPreset, 4> kIntPresets = {{
    {"x\u00B2", g0},
    {"sin x", g1},
    {"1 / (1 + x\u00B2)", g2},
    {"e^(\u2212x\u00B2)", g3},
}};

}  // namespace

NumericsController::NumericsController(QObject* parent) : QObject(parent) {
    recomputePrimes();
    recomputeRoot();
    recomputeIntegral();
    resetLinalgDefaults(m_laSize);
    recomputeLinalg();
}

// ---------------------------------------------------------------- Primes ----

void NumericsController::setNText(const QString& s) {
    if (m_nText == s)
        return;
    m_nText = s;
    recomputePrimes();
    emit primesChanged();
}

QString NumericsController::nValueText() const {
    return grouped(m_n);
}

void NumericsController::recomputePrimes() {
    m_n = parseU64(m_nText, 0);
    m_primeFactors.clear();

    if (m_n < 2) {
        m_nIsPrime = false;
        m_factorizationText = (m_n <= 1) ? QStringLiteral("\u2014 (neither prime nor composite)")
                                         : QString();
        return;
    }

    m_nIsPrime = is_prime_mr(m_n);

    const std::vector<prime_power> f = factorize_fast(m_n);
    QStringList parts;
    for (const prime_power& pp : f) {
        const QString term = (pp.exponent == 1)
            ? QString::number(pp.prime)
            : QString::number(pp.prime) + QStringLiteral("^") + QString::number(pp.exponent);
        parts << term;
        m_primeFactors << term;
    }
    m_factorizationText = parts.join(QStringLiteral("  \u00B7  "));
}

// ------------------------------------------------------------ Root Finder ----

QStringList NumericsController::rfFunctions() const {
    QStringList names;
    for (const Preset& p : kPresets)
        names << QString::fromUtf8(p.name);
    return names;
}

void NumericsController::setRfFunction(int v) {
    if (v < 0 || v >= static_cast<int>(kPresets.size()) || v == m_rfFunction)
        return;
    m_rfFunction = v;
    recomputeRoot();
    emit rootChanged();
}

void NumericsController::setRfMethod(int v) {
    if ((v != 0 && v != 1) || v == m_rfMethod)
        return;
    m_rfMethod = v;
    recomputeRoot();
    emit rootChanged();
}

void NumericsController::setRfLo(double v) {
    if (qFuzzyCompare(m_rfLo, v))
        return;
    m_rfLo = v;
    recomputeRoot();
    emit rootChanged();
}

void NumericsController::setRfHi(double v) {
    if (qFuzzyCompare(m_rfHi, v))
        return;
    m_rfHi = v;
    recomputeRoot();
    emit rootChanged();
}

void NumericsController::recomputeRoot() {
    const Preset& p = kPresets[m_rfFunction];
    double lo = m_rfLo, hi = m_rfHi;
    if (hi < lo)
        std::swap(lo, hi);

    // Sample the curve across the window for the plot, tracking the y range.
    m_rfCurve.clear();
    const int samples = 201;
    double ymin = std::numeric_limits<double>::infinity();
    double ymax = -std::numeric_limits<double>::infinity();
    const double span = (hi > lo) ? (hi - lo) : 1.0;
    for (int i = 0; i < samples; ++i) {
        const double x = lo + span * i / (samples - 1);
        const double y = p.f(x);
        if (std::isfinite(y)) {
            ymin = std::min(ymin, y);
            ymax = std::max(ymax, y);
        }
        QVariantList pt;
        pt << x << y;
        m_rfCurve << QVariant(pt);
    }
    if (!std::isfinite(ymin) || !std::isfinite(ymax)) {
        ymin = -1.0;
        ymax = 1.0;
    }
    if (qFuzzyCompare(ymin, ymax)) {
        ymin -= 1.0;
        ymax += 1.0;
    }
    // Pad the range a touch so the curve doesn't hug the plot edges.
    const double pad = 0.08 * (ymax - ymin);
    m_rfYmin = ymin - pad;
    m_rfYmax = ymax + pad;

    if (m_rfMethod == 0) {
        // Bisection needs a sign change across [lo, hi].
        const double fa = p.f(lo), fb = p.f(hi);
        if (std::isfinite(fa) && std::isfinite(fb) && (fa < 0.0) != (fb < 0.0)) {
            m_rfRoot = bisection(p.f, lo, hi);
            m_rfRootValid = true;
        } else {
            m_rfRootValid = false;
        }
    } else {
        // Newton from the midpoint of the window.
        const double x0 = 0.5 * (lo + hi);
        const double r = newton(p.f, p.df, x0);
        m_rfRoot = r;
        m_rfRootValid = std::isfinite(r) && std::abs(p.f(r)) < 1e-6;
    }

    if (m_rfRootValid) {
        const double residual = p.f(m_rfRoot);
        m_rfRootText = QStringLiteral("x \u2248 %1   (f(x) = %2)")
                           .arg(m_rfRoot, 0, 'g', 10)
                           .arg(residual, 0, 'e', 2);
    } else if (m_rfMethod == 0) {
        m_rfRootText = QStringLiteral("No sign change on [%1, %2] \u2014 bisection needs a bracket.")
                           .arg(lo, 0, 'g', 6)
                           .arg(hi, 0, 'g', 6);
    } else {
        m_rfRootText = QStringLiteral("Newton did not converge from this window.");
    }
}

// ------------------------------------------------------------ Integration ----

QStringList NumericsController::intFunctions() const {
    QStringList names;
    for (const IntPreset& p : kIntPresets)
        names << QString::fromUtf8(p.name);
    return names;
}

void NumericsController::setIntFunction(int v) {
    if (v < 0 || v >= static_cast<int>(kIntPresets.size()) || v == m_intFunction)
        return;
    m_intFunction = v;
    recomputeIntegral();
    emit integralChanged();
}

void NumericsController::setIntA(double v) {
    if (qFuzzyCompare(m_intA, v))
        return;
    m_intA = v;
    recomputeIntegral();
    emit integralChanged();
}

void NumericsController::setIntB(double v) {
    if (qFuzzyCompare(m_intB, v))
        return;
    m_intB = v;
    recomputeIntegral();
    emit integralChanged();
}

void NumericsController::setIntN(int v) {
    v = std::clamp(v, 2, 1000);
    if (v % 2 != 0)
        ++v;  // Simpson's rule needs an even number of subintervals
    if (v == m_intN)
        return;
    m_intN = v;
    recomputeIntegral();
    emit integralChanged();
}

void NumericsController::recomputeIntegral() {
    const IntPreset& p = kIntPresets[m_intFunction];
    double a = m_intA, b = m_intB;
    if (b < a)
        std::swap(a, b);

    // Sample the curve across [a, b] for the shaded-area plot, tracking the y range.
    m_intCurve.clear();
    const int samples = 201;
    double ymin = std::numeric_limits<double>::infinity();
    double ymax = -std::numeric_limits<double>::infinity();
    const double span = (b > a) ? (b - a) : 1.0;
    for (int i = 0; i < samples; ++i) {
        const double x = a + span * i / (samples - 1);
        const double y = p.f(x);
        if (std::isfinite(y)) {
            ymin = std::min(ymin, y);
            ymax = std::max(ymax, y);
        }
        QVariantList pt;
        pt << x << y;
        m_intCurve << QVariant(pt);
    }
    if (!std::isfinite(ymin) || !std::isfinite(ymax)) {
        ymin = 0.0;
        ymax = 1.0;
    }
    ymin = std::min(ymin, 0.0);  // always include the y = 0 baseline so the area reads clearly
    ymax = std::max(ymax, 0.0);
    if (qFuzzyCompare(ymin, ymax))
        ymax += 1.0;
    const double pad = 0.08 * (ymax - ymin);
    m_intYmin = ymin - pad;
    m_intYmax = ymax + pad;

    const double trap = trapezoid(p.f, a, b, m_intN);
    const double simp = simpson(p.f, a, b, m_intN);
    m_intTrapezoidText = QString::number(trap, 'g', 8);
    m_intSimpsonText = QString::number(simp, 'g', 8);
}

// ---------------------------------------------------------- Number Theory ----

void NumericsController::setNtA(const QString& s) {
    if (m_ntA == s)
        return;
    m_ntA = s;
    emit ntChanged();
}

void NumericsController::setNtB(const QString& s) {
    if (m_ntB == s)
        return;
    m_ntB = s;
    emit ntChanged();
}

void NumericsController::setNtM(const QString& s) {
    if (m_ntM == s)
        return;
    m_ntM = s;
    emit ntChanged();
}

QString NumericsController::gcdText() const {
    const std::uint64_t a = parseU64(m_ntA), b = parseU64(m_ntB);
    return QString::number(gcd(a, b));
}

QString NumericsController::lcmText() const {
    const std::uint64_t a = parseU64(m_ntA), b = parseU64(m_ntB);
    return grouped(lcm(a, b));
}

QString NumericsController::egcdText() const {
    const std::int64_t a = parseI64(m_ntA), b = parseI64(m_ntB);
    const egcd_result e = egcd(a, b);
    return QStringLiteral("g = %1,  x = %2,  y = %3")
        .arg(e.g)
        .arg(e.x)
        .arg(e.y);
}

QString NumericsController::modPowText() const {
    const std::uint64_t a = parseU64(m_ntA), b = parseU64(m_ntB), m = parseU64(m_ntM);
    if (m >= (std::uint64_t{1} << 32))
        return QStringLiteral("(needs modulus < 2\u00B3\u00B2)");
    if (m <= 1)
        return QStringLiteral("(needs modulus > 1)");
    return QString::number(mod_pow(a, b, m));
}

QString NumericsController::modInvText() const {
    const std::uint64_t a = parseU64(m_ntA), m = parseU64(m_ntM);
    if (m >= (std::uint64_t{1} << 32))
        return QStringLiteral("(needs modulus < 2\u00B3\u00B2)");
    if (m <= 1)
        return QStringLiteral("(needs modulus > 1)");
    const std::uint64_t inv = mod_inverse(a, m);
    if (inv == 0 && gcd(a, m) != 1)
        return QStringLiteral("(no inverse \u2014 gcd(a, m) \u2260 1)");
    return QString::number(inv);
}

// ---------------------------------------------------------- Linear Algebra ----

void NumericsController::resetLinalgDefaults(int n) {
    // A worked 3×3 system with solution (2, 3, -1); other sizes get a simple diagonal start.
    if (n == 3) {
        m_la = {{2, 1, -1}, {-3, -1, 2}, {-2, 1, 2}};
        m_lb = {8, -11, -3};
        return;
    }
    m_la.assign(static_cast<std::size_t>(n), std::vector<double>(static_cast<std::size_t>(n), 0.0));
    m_lb.assign(static_cast<std::size_t>(n), 0.0);
    for (int i = 0; i < n; ++i) {
        m_la[static_cast<std::size_t>(i)][static_cast<std::size_t>(i)] = 1.0;
        m_lb[static_cast<std::size_t>(i)] = i + 1;
    }
}

void NumericsController::setLaSize(int n) {
    n = std::clamp(n, 2, 4);
    if (n == m_laSize)
        return;
    m_laSize = n;
    resetLinalgDefaults(n);
    recomputeLinalg();
    emit linalgChanged();
}

void NumericsController::setMatrixCell(int i, int j, double v) {
    if (i < 0 || i >= m_laSize || j < 0 || j >= m_laSize)
        return;
    double& cell = m_la[static_cast<std::size_t>(i)][static_cast<std::size_t>(j)];
    if (qFuzzyCompare(cell, v))
        return;
    cell = v;
    recomputeLinalg();
    emit linalgChanged();
}

void NumericsController::setVectorCell(int i, double v) {
    if (i < 0 || i >= m_laSize)
        return;
    double& cell = m_lb[static_cast<std::size_t>(i)];
    if (qFuzzyCompare(cell, v))
        return;
    cell = v;
    recomputeLinalg();
    emit linalgChanged();
}

void NumericsController::recomputeLinalg() {
    // Flatten A (row-major) and b for QML.
    m_laMatrix.clear();
    for (const auto& row : m_la)
        for (double x : row)
            m_laMatrix << x;
    m_laVector.clear();
    for (double x : m_lb)
        m_laVector << x;

    const double det = determinant(m_la);
    m_laDeterminantText = QString::number(det, 'g', 6);

    const std::optional<std::vector<double>> x = solve(m_la, m_lb);
    m_laSolvable = x.has_value();
    if (x) {
        QStringList parts;
        for (double xi : *x) {
            // Snap values very close to an integer so clean systems read as clean integers.
            const double r = std::round(xi);
            parts << (std::abs(xi - r) < 1e-9 ? QString::number(r, 'g', 6)
                                              : QString::number(xi, 'g', 6));
        }
        m_laSolutionText = QStringLiteral("x = ( ") + parts.join(QStringLiteral(",  ")) +
                           QStringLiteral(" )");
    } else {
        m_laSolutionText = QStringLiteral("singular — no unique solution (det \u2248 0)");
    }
}

}  // namespace algorithms::numerics::studio
