#include "FunctionController.h"

#include <QString>

#include <utility>

namespace algorithms::foundation::studio {

FunctionController::FunctionController(QObject* parent) : QObject(parent) {
    m_map.assign(m_dn, -1);
    // Seed with the identity-ish mapping f(a) = a so the page shows a bijection on open.
    for (int a = 0; a < m_dn; ++a) m_map[a] = (a < m_cn) ? a : -1;
}

FunctionController::Set FunctionController::domainSet() const {
    Set a; for (int i = 0; i < m_dn; ++i) a.insert(i); return a;
}
FunctionController::Set FunctionController::codomainSet() const {
    Set b; for (int i = 0; i < m_cn; ++i) b.insert(i); return b;
}
FunctionController::Rel FunctionController::relation() const {
    Rel r;
    for (int a = 0; a < m_dn; ++a)
        if (m_map[a] >= 0) r.insert(std::pair<int, int>(a, m_map[a]));
    return r;
}

QVariantList FunctionController::toVariant(const Set& s) {
    QVariantList out; for (int v : s) out.append(v); return out;
}

void FunctionController::setDomainSize(int n) {
    n = std::max(1, std::min(n, 8));
    if (n == m_dn) return;
    m_dn = n;
    m_map.resize(m_dn, -1);
    emit shapeChanged();
    emit mappingChanged();
}

void FunctionController::setCodomainSize(int n) {
    n = std::max(1, std::min(n, 8));
    if (n == m_cn) return;
    m_cn = n;
    for (int& t : m_map) if (t >= m_cn) t = -1;   // drop now-invalid targets
    emit shapeChanged();
    emit mappingChanged();
}

QVariantList FunctionController::images() const {
    QVariantList out; for (int t : m_map) out.append(t); return out;
}
QVariantList FunctionController::imageSet() const { return toVariant(algorithms::foundation::range(relation())); }

bool FunctionController::total() const {
    for (int t : m_map) if (t < 0) return false;
    return true;
}
bool FunctionController::injective() const { return algorithms::foundation::is_injective(relation()); }
bool FunctionController::surjective() const { return algorithms::foundation::is_surjective(relation(), codomainSet()); }
bool FunctionController::bijective() const { return algorithms::foundation::is_bijective(relation(), domainSet(), codomainSet()); }

QString FunctionController::mapText() const {
    QString out;
    bool first = true;
    for (int a = 0; a < m_dn; ++a) {
        if (m_map[a] < 0) continue;
        if (!first) out += QStringLiteral(",  ");
        out += QStringLiteral("%1 ↦ %2").arg(a).arg(m_map[a]);
        first = false;
    }
    return first ? QStringLiteral("(no arrows yet)") : out;
}

int FunctionController::imageOf(int a) const {
    return (a >= 0 && a < m_dn) ? m_map[a] : -1;
}

void FunctionController::cycleImage(int a) {
    if (a < 0 || a >= m_dn) return;
    m_map[a] = (m_map[a] + 1 >= m_cn) ? -1 : m_map[a] + 1;   // −, 0, 1, …, cn-1, −
    emit mappingChanged();
}

void FunctionController::setImage(int a, int b) {
    if (a < 0 || a >= m_dn) return;
    m_map[a] = (b >= 0 && b < m_cn) ? b : -1;
    emit mappingChanged();
}

void FunctionController::clearAll() {
    m_map.assign(m_dn, -1);
    emit mappingChanged();
}

void FunctionController::makeRandom() {
    std::uniform_int_distribution<int> pick(0, m_cn - 1);
    for (int& t : m_map) t = pick(m_rng);
    emit mappingChanged();
}

int FunctionController::fanIn(int b) const {
    int count = 0;
    for (int t : m_map) if (t == b) ++count;
    return count;
}

}  // namespace algorithms::foundation::studio
