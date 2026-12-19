#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QtQmlIntegration>

#include <random>
#include <string>

#include <fo/set/set.hpp>

namespace algorithms::foundation::studio {

// Controller for the Foundation (set-theory) studio. It drives two workspaces off the real
// algorithms::foundation::set core (via its header twins), so the UI always agrees with the library:
//   * the Venn visualizer — parses the A / B / universe inputs, computes the four 2-set
//     regions (only-A, only-B, both, outside) and, for the picked operation, the result
//     set and which regions it highlights;
//   * the practice quiz — generates a random set-theory question, checks the user's answer
//     against algorithms::foundation::set, and tracks a score.
// All set values cross to QML as sorted, duplicate-free QVariantList<int>.
class FoundationController : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString studioName READ studioName CONSTANT)

    // ---- visualizer inputs ----
    Q_PROPERTY(QString aText READ aText WRITE setAText NOTIFY inputsChanged)
    Q_PROPERTY(QString bText READ bText WRITE setBText NOTIFY inputsChanged)
    Q_PROPERTY(QString uText READ uText WRITE setUText NOTIFY inputsChanged)
    Q_PROPERTY(QString operation READ operation WRITE setOperation NOTIFY operationChanged)

    // ---- visualizer outputs (recomputed from the inputs + operation) ----
    Q_PROPERTY(QVariantList aList READ aList NOTIFY inputsChanged)
    Q_PROPERTY(QVariantList bList READ bList NOTIFY inputsChanged)
    Q_PROPERTY(QVariantList uList READ uList NOTIFY inputsChanged)
    Q_PROPERTY(QVariantList onlyA READ onlyA NOTIFY resultChanged)
    Q_PROPERTY(QVariantList onlyB READ onlyB NOTIFY resultChanged)
    Q_PROPERTY(QVariantList both READ both NOTIFY resultChanged)
    Q_PROPERTY(QVariantList outside READ outside NOTIFY resultChanged)
    Q_PROPERTY(bool onlyAActive READ onlyAActive NOTIFY resultChanged)
    Q_PROPERTY(bool onlyBActive READ onlyBActive NOTIFY resultChanged)
    Q_PROPERTY(bool bothActive READ bothActive NOTIFY resultChanged)
    Q_PROPERTY(bool outsideActive READ outsideActive NOTIFY resultChanged)
    Q_PROPERTY(QVariantList resultList READ resultList NOTIFY resultChanged)
    Q_PROPERTY(QString resultText READ resultText NOTIFY resultChanged)
    Q_PROPERTY(QString operationExpr READ operationExpr NOTIFY resultChanged)
    Q_PROPERTY(QStringList operationKeys READ operationKeys CONSTANT)
    Q_PROPERTY(QStringList operationLabels READ operationLabels CONSTANT)

    // ---- practice quiz ----
    Q_PROPERTY(QString questionPrompt READ questionPrompt NOTIFY questionChanged)
    Q_PROPERTY(QString questionDetail READ questionDetail NOTIFY questionChanged)
    Q_PROPERTY(QString questionKind READ questionKind NOTIFY questionChanged)
    Q_PROPERTY(QVariantList questionChoices READ questionChoices NOTIFY questionChanged)
    Q_PROPERTY(int score READ score NOTIFY scoreChanged)
    Q_PROPERTY(int attempts READ attempts NOTIFY scoreChanged)
    Q_PROPERTY(QString feedback READ feedback NOTIFY feedbackChanged)
    Q_PROPERTY(int lastResult READ lastResult NOTIFY feedbackChanged)   // -1 none, 0 wrong, 1 right

public:
    explicit FoundationController(QObject* parent = nullptr);

    QString studioName() const;

    QString aText() const { return m_aText; }
    QString bText() const { return m_bText; }
    QString uText() const { return m_uText; }
    void setAText(const QString& t);
    void setBText(const QString& t);
    void setUText(const QString& t);

    QString operation() const { return m_operation; }
    void setOperation(const QString& op);

    QVariantList aList() const;
    QVariantList bList() const;
    QVariantList uList() const;
    QVariantList onlyA() const;
    QVariantList onlyB() const;
    QVariantList both() const;
    QVariantList outside() const;
    bool onlyAActive() const { return m_onlyAActive; }
    bool onlyBActive() const { return m_onlyBActive; }
    bool bothActive() const { return m_bothActive; }
    bool outsideActive() const { return m_outsideActive; }
    QVariantList resultList() const;
    QString resultText() const;
    QString operationExpr() const;
    QStringList operationKeys() const;
    QStringList operationLabels() const;

    Q_INVOKABLE QString formatSet(const QVariantList& xs) const;

    // ---- practice quiz ----
    QString questionPrompt() const { return m_qPrompt; }
    QString questionDetail() const { return m_qDetail; }
    QString questionKind() const { return m_qKind; }   // "compute" | "truefalse"
    QVariantList questionChoices() const;
    int score() const { return m_score; }
    int attempts() const { return m_attempts; }
    QString feedback() const { return m_feedback; }
    int lastResult() const { return m_lastResult; }

    Q_INVOKABLE void newQuestion();
    Q_INVOKABLE void submitSet(const QVariantList& chosen);   // for "compute" questions
    Q_INVOKABLE void submitBool(bool answer);                 // for "truefalse" questions

signals:
    void inputsChanged();
    void operationChanged();
    void resultChanged();
    void questionChanged();
    void scoreChanged();
    void feedbackChanged();

private:
    using Set = algorithms::foundation::set<int>;

    void recompute();                 // refresh the four regions + the operation result
    static Set parse(const QString& text);
    static QVariantList toVariant(const Set& s);
    static QString format(const Set& s);

    // visualizer state
    QString m_aText = "1, 2, 3, 4";
    QString m_bText = "3, 4, 5, 6";
    QString m_uText = "1, 2, 3, 4, 5, 6, 7, 8";
    QString m_operation = "union";
    Set m_onlyA, m_onlyB, m_both, m_outside, m_result;
    bool m_onlyAActive = false, m_onlyBActive = false, m_bothActive = false, m_outsideActive = false;

    // quiz state
    std::mt19937 m_rng{std::random_device{}()};
    QString m_qPrompt, m_qDetail, m_qKind, m_feedback;
    Set m_qUniverse, m_qExpected;     // choices + the correct answer set (compute questions)
    bool m_qExpectedBool = false;     // correct answer (truefalse questions)
    int m_score = 0, m_attempts = 0, m_lastResult = -1;

    void recordResult(bool correct, const QString& detail);
};

}  // namespace algorithms::foundation::studio
