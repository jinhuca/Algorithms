#pragma once

#include <QObject>
#include <QVariantList>
#include <QtQmlIntegration>

#include <random>
#include <vector>

#include <fo/set/set.hpp>
#include <fo/relation/relation.hpp>
#include <fo/function/function.hpp>

namespace algorithms::foundation::studio {

// Controller for the Functions & Mappings workspace. The user defines a mapping from a
// domain A = {0 … dn-1} to a codomain B = {0 … cn-1}: each domain element points to one
// codomain element or to nothing (so the mapping is single-valued by construction, and
// "total" exactly when every element is assigned). The function properties come straight
// from fo.function on the relation { (a, f(a)) : a assigned }.
class FunctionController : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int domainSize READ domainSize WRITE setDomainSize NOTIFY shapeChanged)
    Q_PROPERTY(int codomainSize READ codomainSize WRITE setCodomainSize NOTIFY shapeChanged)
    Q_PROPERTY(QVariantList images READ images NOTIFY mappingChanged)      // images[a] = f(a) or -1
    Q_PROPERTY(QVariantList imageSet READ imageSet NOTIFY mappingChanged)  // range of f

    Q_PROPERTY(bool total READ total NOTIFY mappingChanged)                // every a assigned
    Q_PROPERTY(bool injective READ injective NOTIFY mappingChanged)
    Q_PROPERTY(bool surjective READ surjective NOTIFY mappingChanged)
    Q_PROPERTY(bool bijective READ bijective NOTIFY mappingChanged)
    Q_PROPERTY(QString mapText READ mapText NOTIFY mappingChanged)

public:
    explicit FunctionController(QObject* parent = nullptr);

    int domainSize() const { return m_dn; }
    int codomainSize() const { return m_cn; }
    void setDomainSize(int n);
    void setCodomainSize(int n);

    QVariantList images() const;
    QVariantList imageSet() const;
    bool total() const;
    bool injective() const;
    bool surjective() const;
    bool bijective() const;
    QString mapText() const;

    Q_INVOKABLE int imageOf(int a) const;
    Q_INVOKABLE void cycleImage(int a);          // advance f(a): −, 0, 1, …, cn-1, −
    Q_INVOKABLE void setImage(int a, int b);     // b = -1 clears
    Q_INVOKABLE void clearAll();
    Q_INVOKABLE void makeRandom();               // a random total mapping
    // How many domain elements map onto codomain element b (for collision highlighting).
    Q_INVOKABLE int fanIn(int b) const;

signals:
    void shapeChanged();
    void mappingChanged();

private:
    using Set = algorithms::foundation::set<int>;
    using Rel = algorithms::foundation::relation<int, int>;

    Set domainSet() const;
    Set codomainSet() const;
    Rel relation() const;                        // { (a, f(a)) : a assigned }
    static QVariantList toVariant(const Set& s);

    int m_dn = 4;
    int m_cn = 4;
    std::vector<int> m_map;                       // m_map[a] in [-1, cn-1]
    std::mt19937 m_rng{std::random_device{}()};
};

}  // namespace algorithms::foundation::studio
