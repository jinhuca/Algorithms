#include "FoundationController.h"

#include <QChar>

#include <array>
#include <utility>

namespace algorithms::foundation::studio {
namespace {

// The operations offered by the visualizer and the compute-style quiz questions, each as
// (key, QML label). Kept in one place so the picker, the result expression and the quiz
// stay in step.
struct Op { const char* key; const char* label; };
constexpr std::array<Op, 7> kOps{{
    {"union", "A ∪ B"},         // ∪
    {"intersection", "A ∩ B"},  // ∩
    {"differenceAB", "A − B"},  // −
    {"differenceBA", "B − A"},
    {"symdiff", "A △ B"},       // △
    {"complementA", "Aᶜ (U − A)"},
    {"complementB", "Bᶜ (U − B)"},
}};

QString labelFor(const QString& key) {
    for (const Op& o : kOps)
        if (key == QLatin1String(o.key)) return QString::fromUtf8(o.label);
    return key;
}

}  // namespace

FoundationController::FoundationController(QObject* parent) : QObject(parent) {
    recompute();
    newQuestion();
}

QString FoundationController::studioName() const { return QStringLiteral("Foundation"); }

// ---- parsing / formatting ----

FoundationController::Set FoundationController::parse(const QString& text) {
    Set s;
    bool have = false, neg = false;
    int value = 0;
    auto flush = [&] {
        if (have) s.insert(neg ? -value : value);
        have = false; neg = false; value = 0;
    };
    for (int i = 0; i < text.size(); ++i) {
        const QChar c = text.at(i);
        if (c.isDigit()) {
            value = value * 10 + c.digitValue();
            have = true;
        } else if (c == QLatin1Char('-') && !have) {
            neg = true;
        } else {
            flush();
        }
    }
    flush();
    return s;
}

QVariantList FoundationController::toVariant(const Set& s) {
    QVariantList out;
    for (int x : s) out.append(x);
    return out;
}

QString FoundationController::format(const Set& s) {
    if (s.empty()) return QStringLiteral("∅");   // ∅
    QString out = QStringLiteral("{");
    bool first = true;
    for (int x : s) {
        if (!first) out += QStringLiteral(", ");
        out += QString::number(x);
        first = false;
    }
    out += QStringLiteral("}");
    return out;
}

QString FoundationController::formatSet(const QVariantList& xs) const {
    Set s;
    for (const QVariant& v : xs) s.insert(v.toInt());
    return format(s);
}

// ---- visualizer ----

void FoundationController::setAText(const QString& t) {
    if (m_aText == t) return;
    m_aText = t; emit inputsChanged(); recompute();
}
void FoundationController::setBText(const QString& t) {
    if (m_bText == t) return;
    m_bText = t; emit inputsChanged(); recompute();
}
void FoundationController::setUText(const QString& t) {
    if (m_uText == t) return;
    m_uText = t; emit inputsChanged(); recompute();
}
void FoundationController::setOperation(const QString& op) {
    if (m_operation == op) return;
    m_operation = op; emit operationChanged(); recompute();
}

void FoundationController::recompute() {
    const Set A = parse(m_aText);
    const Set B = parse(m_bText);
    // The universe must contain A and B so the diagram and complements make sense.
    Set U = parse(m_uText);
    U = U | A | B;

    m_onlyA   = A - B;
    m_onlyB   = B - A;
    m_both    = A & B;
    m_outside = U - (A | B);

    if      (m_operation == QLatin1String("union"))        m_result = A | B;
    else if (m_operation == QLatin1String("intersection")) m_result = A & B;
    else if (m_operation == QLatin1String("differenceAB")) m_result = A - B;
    else if (m_operation == QLatin1String("differenceBA")) m_result = B - A;
    else if (m_operation == QLatin1String("symdiff"))      m_result = A ^ B;
    else if (m_operation == QLatin1String("complementA"))  m_result = A.complement(U);
    else if (m_operation == QLatin1String("complementB"))  m_result = B.complement(U);
    else                                                   m_result = A | B;

    // A region lights up when it is non-empty and wholly contained in the result.
    m_onlyAActive   = !m_onlyA.empty()   && m_onlyA.is_subset_of(m_result);
    m_onlyBActive   = !m_onlyB.empty()   && m_onlyB.is_subset_of(m_result);
    m_bothActive    = !m_both.empty()    && m_both.is_subset_of(m_result);
    m_outsideActive = !m_outside.empty() && m_outside.is_subset_of(m_result);

    emit resultChanged();
}

QVariantList FoundationController::aList() const { return toVariant(parse(m_aText)); }
QVariantList FoundationController::bList() const { return toVariant(parse(m_bText)); }
QVariantList FoundationController::uList() const {
    Set U = parse(m_uText);
    U = U | parse(m_aText) | parse(m_bText);
    return toVariant(U);
}
QVariantList FoundationController::onlyA() const { return toVariant(m_onlyA); }
QVariantList FoundationController::onlyB() const { return toVariant(m_onlyB); }
QVariantList FoundationController::both() const { return toVariant(m_both); }
QVariantList FoundationController::outside() const { return toVariant(m_outside); }
QVariantList FoundationController::resultList() const { return toVariant(m_result); }
QString FoundationController::resultText() const { return format(m_result); }
QString FoundationController::operationExpr() const { return labelFor(m_operation); }

QStringList FoundationController::operationKeys() const {
    QStringList keys;
    for (const Op& o : kOps) keys << QLatin1String(o.key);
    return keys;
}
QStringList FoundationController::operationLabels() const {
    QStringList labels;
    for (const Op& o : kOps) labels << QString::fromUtf8(o.label);
    return labels;
}

// ---- practice quiz ----

QVariantList FoundationController::questionChoices() const { return toVariant(m_qUniverse); }

void FoundationController::newQuestion() {
    std::uniform_int_distribution<int> sizeDist(5, 8);
    const int n = sizeDist(m_rng);
    m_qUniverse = Set{};
    for (int i = 1; i <= n; ++i) m_qUniverse.insert(i);

    std::bernoulli_distribution coin(0.5);
    auto randSubset = [&] {
        Set s;
        for (int x : m_qUniverse)
            if (coin(m_rng)) s.insert(x);
        return s;
    };
    const Set A = randSubset();
    const Set B = randSubset();

    const QString detail = QStringLiteral("A = %1\nB = %2\nU = %3")
                               .arg(format(A), format(B), format(m_qUniverse));

    // 5 compute operations + 2 true/false templates.
    std::uniform_int_distribution<int> kindDist(0, 6);
    switch (kindDist(m_rng)) {
    case 0: m_qKind = "compute"; m_qExpected = A | B;              m_qPrompt = QStringLiteral("Compute A ∪ B");   break;
    case 1: m_qKind = "compute"; m_qExpected = A & B;              m_qPrompt = QStringLiteral("Compute A ∩ B");   break;
    case 2: m_qKind = "compute"; m_qExpected = A - B;              m_qPrompt = QStringLiteral("Compute A − B");   break;
    case 3: m_qKind = "compute"; m_qExpected = A ^ B;              m_qPrompt = QStringLiteral("Compute A △ B");   break;
    case 4: m_qKind = "compute"; m_qExpected = A.complement(m_qUniverse); m_qPrompt = QStringLiteral("Compute Aᶜ (U − A)"); break;
    case 5:
        m_qKind = "truefalse"; m_qExpectedBool = A.is_subset_of(B);
        m_qPrompt = QStringLiteral("True or false:  A ⊆ B");
        break;
    default:
        m_qKind = "truefalse"; m_qExpectedBool = A.is_disjoint_from(B);
        m_qPrompt = QStringLiteral("True or false:  A and B are disjoint");
        break;
    }

    m_qDetail = detail;
    m_lastResult = -1;
    m_feedback.clear();
    emit questionChanged();
    emit feedbackChanged();
}

void FoundationController::submitSet(const QVariantList& chosen) {
    if (m_qKind != QLatin1String("compute")) return;
    Set picked;
    for (const QVariant& v : chosen) picked.insert(v.toInt());
    const bool correct = (picked == m_qExpected);
    recordResult(correct, correct
        ? QStringLiteral("Correct!  %1").arg(format(m_qExpected))
        : QStringLiteral("Not quite. The answer is %1").arg(format(m_qExpected)));
}

void FoundationController::submitBool(bool answer) {
    if (m_qKind != QLatin1String("truefalse")) return;
    const bool correct = (answer == m_qExpectedBool);
    recordResult(correct, correct
        ? QStringLiteral("Correct!")
        : QStringLiteral("Not quite. The correct answer is %1")
              .arg(m_qExpectedBool ? QStringLiteral("true") : QStringLiteral("false")));
}

void FoundationController::recordResult(bool correct, const QString& detail) {
    ++m_attempts;
    if (correct) ++m_score;
    m_lastResult = correct ? 1 : 0;
    m_feedback = detail;
    emit scoreChanged();
    emit feedbackChanged();
}

}  // namespace algorithms::foundation::studio
