#include "RelationController.h"

#include <utility>

namespace algorithms::foundation::studio {

RelationController::RelationController(QObject* parent) : QObject(parent) {
    // Seed with a short chain 0→1→2 so the page shows something meaningful on first open.
    m_R.insert(std::pair<int, int>(0, 1));
    m_R.insert(std::pair<int, int>(1, 2));
}

RelationController::Set RelationController::carrierSet() const {
    Set x;
    for (int i = 0; i < m_n; ++i) x.insert(i);
    return x;
}

QVariantList RelationController::toVariant(const Set& s) {
    QVariantList out;
    for (int v : s) out.append(v);
    return out;
}

QVariantList RelationController::carrier() const { return toVariant(carrierSet()); }

void RelationController::setCarrierSize(int n) {
    n = std::max(1, std::min(n, 9));   // keep the matrix / diagram legible
    if (n == m_n) return;
    m_n = n;
    // Drop any pairs that fall outside the new, smaller carrier.
    Rel kept;
    for (const auto& [a, b] : m_R)
        if (a < m_n && b < m_n) kept.insert(std::pair<int, int>(a, b));
    m_R = kept;
    emit carrierChanged();
    emit relationChanged();
}

QVariantList RelationController::allPairs() const {
    QVariantList out;
    for (const auto& [a, b] : m_R) out.append(QVariantList{a, b});
    return out;
}

// Hasse cover relation of a partial order: the strict pairs a < b with no intermediate c
// (a < c < b). Empty unless R is actually a partial order.
QVariantList RelationController::coverPairs() const {
    QVariantList out;
    if (!partialOrder()) return out;
    for (const auto& [a, b] : m_R) {
        if (a == b) continue;
        bool covers = true;
        for (int c = 0; c < m_n; ++c) {
            if (c == a || c == b) continue;
            if (m_R.contains(std::pair<int, int>(a, c)) && m_R.contains(std::pair<int, int>(c, b))) {
                covers = false;   // c sits strictly between a and b
                break;
            }
        }
        if (covers) out.append(QVariantList{a, b});
    }
    return out;
}

bool RelationController::reflexive() const    { return algorithms::foundation::is_reflexive(m_R, carrierSet()); }
bool RelationController::irreflexive() const  { return algorithms::foundation::is_irreflexive(m_R); }
bool RelationController::symmetric() const    { return algorithms::foundation::is_symmetric(m_R); }
bool RelationController::antisymmetric() const{ return algorithms::foundation::is_antisymmetric(m_R); }
bool RelationController::transitive() const   { return algorithms::foundation::is_transitive(m_R); }
bool RelationController::equivalence() const  { return algorithms::foundation::is_equivalence(m_R, carrierSet()); }
bool RelationController::partialOrder() const { return algorithms::foundation::is_partial_order(m_R, carrierSet()); }

QVariantList RelationController::minimal() const  { return toVariant(algorithms::foundation::minimal_elements(m_R, carrierSet())); }
QVariantList RelationController::maximal() const  { return toVariant(algorithms::foundation::maximal_elements(m_R, carrierSet())); }
QVariantList RelationController::least() const    { return toVariant(algorithms::foundation::least_element(m_R, carrierSet())); }
QVariantList RelationController::greatest() const { return toVariant(algorithms::foundation::greatest_element(m_R, carrierSet())); }

QVariantList RelationController::linearExtension() const {
    // linear_extension requires an acyclic (partial) order; otherwise it has no meaning
    // (and would spin on a cycle), so only expose it for a genuine partial order.
    if (!partialOrder()) return {};
    QVariantList out;
    for (int v : algorithms::foundation::linear_extension(m_R, carrierSet())) out.append(v);
    return out;
}

QVariantList RelationController::equivalenceClasses() const {
    QVariantList out;
    if (!equivalence()) return out;
    for (const Set& cls : algorithms::foundation::equivalence_classes(m_R, carrierSet()))
        out.append(QVariant(toVariant(cls)));
    return out;
}

bool RelationController::has(int a, int b) const {
    return m_R.contains(std::pair<int, int>(a, b));
}

void RelationController::toggle(int a, int b) {
    if (a < 0 || b < 0 || a >= m_n || b >= m_n) return;
    const std::pair<int, int> p(a, b);
    if (m_R.contains(p)) m_R.erase(p);
    else                 m_R.insert(p);
    emit relationChanged();
}

void RelationController::clearAll() {
    m_R.clear();
    emit relationChanged();
}

void RelationController::makeIdentity() {
    m_R.clear();
    for (int i = 0; i < m_n; ++i) m_R.insert(std::pair<int, int>(i, i));
    emit relationChanged();
}

void RelationController::reflexiveClosure() {
    m_R = algorithms::foundation::reflexive_closure(m_R, carrierSet());
    emit relationChanged();
}
void RelationController::symmetricClosure() {
    m_R = algorithms::foundation::symmetric_closure(m_R);
    emit relationChanged();
}
void RelationController::transitiveClosure() {
    m_R = algorithms::foundation::transitive_closure(m_R);
    emit relationChanged();
}
void RelationController::reflexiveTransitiveClosure() {
    m_R = algorithms::foundation::reflexive_transitive_closure(m_R, carrierSet());
    emit relationChanged();
}

}  // namespace algorithms::foundation::studio
