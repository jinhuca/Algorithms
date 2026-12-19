#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QtQmlIntegration>

#include <cstdint>
#include <vector>

#include <nu/number_theory/number_theory.hpp>
#include <nu/primes/primes.hpp>
#include <nu/numerical/numerical.hpp>
#include <nu/pollard_rho/pollard_rho.hpp>
#include <nu/miller_rabin/miller_rabin.hpp>
#include <nu/gaussian/gaussian.hpp>

namespace algorithms::numerics::studio {

// Controller for the Numerics studio. Five workspaces read from it:
//   * Primes & Factorization — test n for primality (Miller–Rabin) and factor it (Pollard's rho).
//   * Root Finder — bisection / Newton on a preset function, with a sampled curve for the plot.
//   * Integration — trapezoid / Simpson estimates of a preset function over [a, b], area shaded.
//   * Number Theory — gcd / lcm / extended gcd / mod-pow / mod-inverse calculator.
//   * Linear Algebra — solve A x = b (Gaussian elimination) and the determinant of A.
class NumericsController : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString studioName READ studioName CONSTANT)

    // ---- Primes & Factorization ----
    Q_PROPERTY(QString nText READ nText WRITE setNText NOTIFY primesChanged)
    Q_PROPERTY(QString nValueText READ nValueText NOTIFY primesChanged)       // parsed n, grouped
    Q_PROPERTY(bool nIsPrime READ nIsPrime NOTIFY primesChanged)
    Q_PROPERTY(QString factorizationText READ factorizationText NOTIFY primesChanged)
    Q_PROPERTY(QVariantList primeFactors READ primeFactors NOTIFY primesChanged)  // "p^e" chips

    // ---- Root Finder ----
    Q_PROPERTY(QStringList rfFunctions READ rfFunctions CONSTANT)
    Q_PROPERTY(int rfFunction READ rfFunction WRITE setRfFunction NOTIFY rootChanged)
    Q_PROPERTY(int rfMethod READ rfMethod WRITE setRfMethod NOTIFY rootChanged)   // 0 bisection, 1 Newton
    Q_PROPERTY(double rfLo READ rfLo WRITE setRfLo NOTIFY rootChanged)
    Q_PROPERTY(double rfHi READ rfHi WRITE setRfHi NOTIFY rootChanged)
    Q_PROPERTY(bool rfRootValid READ rfRootValid NOTIFY rootChanged)
    Q_PROPERTY(double rfRoot READ rfRoot NOTIFY rootChanged)
    Q_PROPERTY(QString rfRootText READ rfRootText NOTIFY rootChanged)
    Q_PROPERTY(QVariantList rfCurve READ rfCurve NOTIFY rootChanged)          // [[x,y],…] samples
    Q_PROPERTY(double rfYmin READ rfYmin NOTIFY rootChanged)
    Q_PROPERTY(double rfYmax READ rfYmax NOTIFY rootChanged)

    // ---- Integration ----
    Q_PROPERTY(QStringList intFunctions READ intFunctions CONSTANT)
    Q_PROPERTY(int intFunction READ intFunction WRITE setIntFunction NOTIFY integralChanged)
    Q_PROPERTY(double intA READ intA WRITE setIntA NOTIFY integralChanged)
    Q_PROPERTY(double intB READ intB WRITE setIntB NOTIFY integralChanged)
    Q_PROPERTY(int intN READ intN WRITE setIntN NOTIFY integralChanged)       // subintervals (even)
    Q_PROPERTY(QString intTrapezoidText READ intTrapezoidText NOTIFY integralChanged)
    Q_PROPERTY(QString intSimpsonText READ intSimpsonText NOTIFY integralChanged)
    Q_PROPERTY(QVariantList intCurve READ intCurve NOTIFY integralChanged)    // [[x,y],…] over [a,b]
    Q_PROPERTY(double intYmin READ intYmin NOTIFY integralChanged)
    Q_PROPERTY(double intYmax READ intYmax NOTIFY integralChanged)

    // ---- Number Theory ----
    Q_PROPERTY(QString ntA READ ntA WRITE setNtA NOTIFY ntChanged)
    Q_PROPERTY(QString ntB READ ntB WRITE setNtB NOTIFY ntChanged)
    Q_PROPERTY(QString ntM READ ntM WRITE setNtM NOTIFY ntChanged)
    Q_PROPERTY(QString gcdText READ gcdText NOTIFY ntChanged)
    Q_PROPERTY(QString lcmText READ lcmText NOTIFY ntChanged)
    Q_PROPERTY(QString egcdText READ egcdText NOTIFY ntChanged)
    Q_PROPERTY(QString modPowText READ modPowText NOTIFY ntChanged)
    Q_PROPERTY(QString modInvText READ modInvText NOTIFY ntChanged)

    // ---- Linear Algebra ----
    Q_PROPERTY(int laSize READ laSize WRITE setLaSize NOTIFY linalgChanged)   // n (2..4)
    Q_PROPERTY(QVariantList laMatrix READ laMatrix NOTIFY linalgChanged)      // row-major, n*n
    Q_PROPERTY(QVariantList laVector READ laVector NOTIFY linalgChanged)      // b, length n
    Q_PROPERTY(bool laSolvable READ laSolvable NOTIFY linalgChanged)
    Q_PROPERTY(QString laSolutionText READ laSolutionText NOTIFY linalgChanged)
    Q_PROPERTY(QString laDeterminantText READ laDeterminantText NOTIFY linalgChanged)

public:
    explicit NumericsController(QObject* parent = nullptr);

    QString studioName() const { return QStringLiteral("Numerics"); }

    QString nText() const { return m_nText; }
    void setNText(const QString& s);
    QString nValueText() const;
    bool nIsPrime() const { return m_nIsPrime; }
    QString factorizationText() const { return m_factorizationText; }
    QVariantList primeFactors() const { return m_primeFactors; }

    QStringList rfFunctions() const;
    int rfFunction() const { return m_rfFunction; }
    int rfMethod() const { return m_rfMethod; }
    double rfLo() const { return m_rfLo; }
    double rfHi() const { return m_rfHi; }
    void setRfFunction(int v);
    void setRfMethod(int v);
    void setRfLo(double v);
    void setRfHi(double v);
    bool rfRootValid() const { return m_rfRootValid; }
    double rfRoot() const { return m_rfRoot; }
    QString rfRootText() const { return m_rfRootText; }
    QVariantList rfCurve() const { return m_rfCurve; }
    double rfYmin() const { return m_rfYmin; }
    double rfYmax() const { return m_rfYmax; }

    QStringList intFunctions() const;
    int intFunction() const { return m_intFunction; }
    double intA() const { return m_intA; }
    double intB() const { return m_intB; }
    int intN() const { return m_intN; }
    void setIntFunction(int v);
    void setIntA(double v);
    void setIntB(double v);
    void setIntN(int v);
    QString intTrapezoidText() const { return m_intTrapezoidText; }
    QString intSimpsonText() const { return m_intSimpsonText; }
    QVariantList intCurve() const { return m_intCurve; }
    double intYmin() const { return m_intYmin; }
    double intYmax() const { return m_intYmax; }

    QString ntA() const { return m_ntA; }
    QString ntB() const { return m_ntB; }
    QString ntM() const { return m_ntM; }
    void setNtA(const QString& s);
    void setNtB(const QString& s);
    void setNtM(const QString& s);
    QString gcdText() const;
    QString lcmText() const;
    QString egcdText() const;
    QString modPowText() const;
    QString modInvText() const;

    int laSize() const { return m_laSize; }
    void setLaSize(int n);
    QVariantList laMatrix() const { return m_laMatrix; }
    QVariantList laVector() const { return m_laVector; }
    bool laSolvable() const { return m_laSolvable; }
    QString laSolutionText() const { return m_laSolutionText; }
    QString laDeterminantText() const { return m_laDeterminantText; }
    Q_INVOKABLE void setMatrixCell(int i, int j, double v);
    Q_INVOKABLE void setVectorCell(int i, double v);

signals:
    void primesChanged();
    void rootChanged();
    void integralChanged();
    void ntChanged();
    void linalgChanged();

private:
    void recomputePrimes();
    void recomputeRoot();
    void recomputeIntegral();
    void recomputeLinalg();
    void resetLinalgDefaults(int n);

    // Primes
    QString m_nText = QStringLiteral("600851475143");
    std::uint64_t m_n = 0;
    bool m_nIsPrime = false;
    QString m_factorizationText;
    QVariantList m_primeFactors;

    // Root finder
    int m_rfFunction = 0;
    int m_rfMethod = 0;
    double m_rfLo = 0.0;
    double m_rfHi = 2.0;
    bool m_rfRootValid = false;
    double m_rfRoot = 0.0;
    QString m_rfRootText;
    QVariantList m_rfCurve;
    double m_rfYmin = -1.0;
    double m_rfYmax = 1.0;

    // Integration
    int m_intFunction = 0;
    double m_intA = 0.0;
    double m_intB = 2.0;
    int m_intN = 100;
    QString m_intTrapezoidText;
    QString m_intSimpsonText;
    QVariantList m_intCurve;
    double m_intYmin = 0.0;
    double m_intYmax = 1.0;

    // Number theory
    QString m_ntA = QStringLiteral("240");
    QString m_ntB = QStringLiteral("46");
    QString m_ntM = QStringLiteral("17");

    // Linear algebra — A is n×n row-major, b is length n.
    int m_laSize = 3;
    std::vector<std::vector<double>> m_la;
    std::vector<double> m_lb;
    QVariantList m_laMatrix;
    QVariantList m_laVector;
    bool m_laSolvable = false;
    QString m_laSolutionText;
    QString m_laDeterminantText;
};

}  // namespace algorithms::numerics::studio
