#pragma once

#include <QObject>
#include <QVariantList>
#include <QtQmlIntegration>

#include <fo/set/set.hpp>
#include <fo/relation/relation.hpp>
#include <fo/order/order.hpp>

namespace algorithms::foundation::studio {

// Controller for the Relations & Order workspace. The user defines a binary relation R on
// a small carrier X = {0 … n-1} by toggling an adjacency matrix; everything else is read
// straight from the fo.relation / fo.order core: the relation's properties, its closures,
// and — when R is a partial order — its order structure (minimal/maximal/least/greatest
// elements, a Hasse cover relation, and a linear extension). All element/edge data crosses
// to QML as QVariantList (edges as [a, b] pairs).
class RelationController : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int carrierSize READ carrierSize WRITE setCarrierSize NOTIFY carrierChanged)
    Q_PROPERTY(QVariantList carrier READ carrier NOTIFY carrierChanged)
    Q_PROPERTY(QVariantList allPairs READ allPairs NOTIFY relationChanged)
    Q_PROPERTY(QVariantList coverPairs READ coverPairs NOTIFY relationChanged)

    Q_PROPERTY(bool reflexive READ reflexive NOTIFY relationChanged)
    Q_PROPERTY(bool irreflexive READ irreflexive NOTIFY relationChanged)
    Q_PROPERTY(bool symmetric READ symmetric NOTIFY relationChanged)
    Q_PROPERTY(bool antisymmetric READ antisymmetric NOTIFY relationChanged)
    Q_PROPERTY(bool transitive READ transitive NOTIFY relationChanged)
    Q_PROPERTY(bool equivalence READ equivalence NOTIFY relationChanged)
    Q_PROPERTY(bool partialOrder READ partialOrder NOTIFY relationChanged)

    Q_PROPERTY(QVariantList minimal READ minimal NOTIFY relationChanged)
    Q_PROPERTY(QVariantList maximal READ maximal NOTIFY relationChanged)
    Q_PROPERTY(QVariantList least READ least NOTIFY relationChanged)       // ∅ or singleton
    Q_PROPERTY(QVariantList greatest READ greatest NOTIFY relationChanged)
    Q_PROPERTY(QVariantList linearExtension READ linearExtension NOTIFY relationChanged)
    Q_PROPERTY(QVariantList equivalenceClasses READ equivalenceClasses NOTIFY relationChanged)

public:
    explicit RelationController(QObject* parent = nullptr);

    int carrierSize() const { return m_n; }
    void setCarrierSize(int n);
    QVariantList carrier() const;

    QVariantList allPairs() const;
    QVariantList coverPairs() const;

    bool reflexive() const;
    bool irreflexive() const;
    bool symmetric() const;
    bool antisymmetric() const;
    bool transitive() const;
    bool equivalence() const;
    bool partialOrder() const;

    QVariantList minimal() const;
    QVariantList maximal() const;
    QVariantList least() const;
    QVariantList greatest() const;
    QVariantList linearExtension() const;
    QVariantList equivalenceClasses() const;

    // ---- editing ----
    Q_INVOKABLE bool has(int a, int b) const;
    Q_INVOKABLE void toggle(int a, int b);
    Q_INVOKABLE void clearAll();
    Q_INVOKABLE void makeIdentity();

    // ---- closures (replace R with the named closure over the carrier) ----
    Q_INVOKABLE void reflexiveClosure();
    Q_INVOKABLE void symmetricClosure();
    Q_INVOKABLE void transitiveClosure();
    Q_INVOKABLE void reflexiveTransitiveClosure();

signals:
    void carrierChanged();
    void relationChanged();

private:
    using Set = algorithms::foundation::set<int>;
    using Rel = algorithms::foundation::relation<int, int>;

    Set carrierSet() const;
    static QVariantList toVariant(const Set& s);

    int m_n = 4;
    Rel m_R;
};

}  // namespace algorithms::foundation::studio
