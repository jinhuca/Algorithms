#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QtQmlIntegration>

#include <cstdint>
#include <vector>

#include <cb/enumeration/counting.hpp>
#include <cb/enumeration/stirling.hpp>
#include <cb/enumeration/partitions.hpp>
#include <cb/generation/permutations.hpp>
#include <cb/generation/combinations.hpp>
#include <cb/search/find.hpp>
#include <cb/search/backtracking.hpp>
#include <cb/search/exact_cover.hpp>
#include <cb/enumeration/ranking.hpp>

namespace algorithms::combinatorics::studio {

// Controller backing the whole Combinatorics studio. Three workspaces read from it:
//   * Calculator / Pascal — share n, k and expose the counting formulas (n!, P(n,k), C(n,k),
//     multiset coefficient, Catalan) plus Pascal's triangle rows 0..n. n and k are clamped to
//     [0, maxN] (maxN = 20) so every u64 result is exact.
//   * Enumerator — lists the actual arrangements of {1..setSize}: all permutations,
//     k-permutations, k-combinations, or k-combinations with repetition. The list is capped
//     (arrangements) but the true total (arrangementCountText) always comes from the counting
//     formulas, with `truncated` flagging that not all were listed.
// All counts cross to QML as grouped strings (they can exceed JS's safe-integer range).
class CombinatoricsController : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString studioName READ studioName CONSTANT)
    Q_PROPERTY(int maxN READ maxN CONSTANT)
    Q_PROPERTY(int maxSetSize READ maxSetSize CONSTANT)

    // ---- Calculator / Pascal ----
    Q_PROPERTY(int n READ n WRITE setN NOTIFY paramsChanged)
    Q_PROPERTY(int k READ k WRITE setK NOTIFY paramsChanged)
    Q_PROPERTY(QString factorialText READ factorialText NOTIFY paramsChanged)
    Q_PROPERTY(QString permutationsText READ permutationsText NOTIFY paramsChanged)
    Q_PROPERTY(QString combinationsText READ combinationsText NOTIFY paramsChanged)
    Q_PROPERTY(QString multisetText READ multisetText NOTIFY paramsChanged)
    Q_PROPERTY(QString catalanText READ catalanText NOTIFY paramsChanged)
    Q_PROPERTY(QVariantList pascalRows READ pascalRows NOTIFY paramsChanged)  // rows[r] = list of C(r,·) strings
    // advanced counts (also keyed on n, k)
    Q_PROPERTY(QString partitionCountText READ partitionCountText NOTIFY paramsChanged)   // p(n)
    Q_PROPERTY(QString partitionsIntoText READ partitionsIntoText NOTIFY paramsChanged)   // p(n,k)
    Q_PROPERTY(QString bellText READ bellText NOTIFY paramsChanged)                        // B(n)
    Q_PROPERTY(QString stirling2Text READ stirling2Text NOTIFY paramsChanged)             // S(n,k)
    Q_PROPERTY(QString stirling1Text READ stirling1Text NOTIFY paramsChanged)             // c(n,k)

    // ---- Enumerator ----
    Q_PROPERTY(int setSize READ setSize WRITE setSetSize NOTIFY enumChanged)
    Q_PROPERTY(int chooseK READ chooseK WRITE setChooseK NOTIFY enumChanged)
    Q_PROPERTY(int mode READ mode WRITE setMode NOTIFY enumChanged)  // 0 perm, 1 k-perm, 2 comb, 3 comb+rep
    Q_PROPERTY(QVariantList arrangements READ arrangements NOTIFY enumChanged)  // formatted, capped
    Q_PROPERTY(QString arrangementCountText READ arrangementCountText NOTIFY enumChanged)
    Q_PROPERTY(int shownCount READ shownCount NOTIFY enumChanged)
    Q_PROPERTY(bool truncated READ truncated NOTIFY enumChanged)

    // ---- Search ----
    Q_PROPERTY(int searchMode READ searchMode WRITE setSearchMode NOTIFY searchChanged)  // 0 subset,1 queens,2 color

    // subset-sum
    Q_PROPERTY(QString weightsText READ weightsText WRITE setWeightsText NOTIFY searchChanged)
    Q_PROPERTY(int target READ target WRITE setTarget NOTIFY searchChanged)
    Q_PROPERTY(int maxTarget READ maxTarget CONSTANT)
    Q_PROPERTY(QVariantList searchWeights READ searchWeights NOTIFY searchChanged)  // parsed weights
    Q_PROPERTY(QVariantList searchMask READ searchMask NOTIFY searchChanged)        // bool per weight: chosen?
    Q_PROPERTY(bool searchFound READ searchFound NOTIFY searchChanged)
    Q_PROPERTY(QString searchSummary READ searchSummary NOTIFY searchChanged)

    // n-queens
    Q_PROPERTY(int queensN READ queensN WRITE setQueensN NOTIFY searchChanged)
    Q_PROPERTY(int maxQueens READ maxQueens CONSTANT)
    Q_PROPERTY(bool queensFound READ queensFound NOTIFY searchChanged)
    Q_PROPERTY(QVariantList queensPlacement READ queensPlacement NOTIFY searchChanged)  // col per row
    Q_PROPERTY(QString queensSummary READ queensSummary NOTIFY searchChanged)

    // graph coloring
    Q_PROPERTY(int colorPreset READ colorPreset WRITE setColorPreset NOTIFY searchChanged)
    Q_PROPERTY(QStringList colorPresetNames READ colorPresetNames CONSTANT)
    Q_PROPERTY(int colorK READ colorK WRITE setColorK NOTIFY searchChanged)
    Q_PROPERTY(int maxColors READ maxColors CONSTANT)
    Q_PROPERTY(int colorVertexCount READ colorVertexCount NOTIFY searchChanged)
    Q_PROPERTY(QVariantList colorEdges READ colorEdges NOTIFY searchChanged)            // list of [u,v]
    Q_PROPERTY(bool colorFound READ colorFound NOTIFY searchChanged)
    Q_PROPERTY(QVariantList colorAssignment READ colorAssignment NOTIFY searchChanged)  // color index per vertex
    Q_PROPERTY(QString colorSummary READ colorSummary NOTIFY searchChanged)

    // ---- Ranking / unranking ----
    Q_PROPERTY(int rankMode READ rankMode WRITE setRankMode NOTIFY rankChanged)  // 0 perm,1 comb,2 subset
    Q_PROPERTY(int rankN READ rankN WRITE setRankN NOTIFY rankChanged)
    Q_PROPERTY(int rankK READ rankK WRITE setRankK NOTIFY rankChanged)
    Q_PROPERTY(int rankMaxN READ rankMaxN NOTIFY rankChanged)      // mode-dependent cap (keeps N navigable)
    Q_PROPERTY(int rankIndex READ rankIndex WRITE setRankIndex NOTIFY rankChanged)
    Q_PROPERTY(int rankCount READ rankCount NOTIFY rankChanged)    // N = total # of structures
    Q_PROPERTY(QString rankCountText READ rankCountText NOTIFY rankChanged)
    Q_PROPERTY(QString rankStructureText READ rankStructureText NOTIFY rankChanged)

    // ---- Sudoku (exact cover) ----
    Q_PROPERTY(QVariantList sudokuCells READ sudokuCells NOTIFY sudokuChanged)  // 81 values (0 = blank)
    Q_PROPERTY(QVariantList sudokuGiven READ sudokuGiven NOTIFY sudokuChanged)  // 81 bools: is a clue
    Q_PROPERTY(bool sudokuSolved READ sudokuSolved NOTIFY sudokuChanged)
    Q_PROPERTY(QString sudokuStatus READ sudokuStatus NOTIFY sudokuChanged)

public:
    explicit CombinatoricsController(QObject* parent = nullptr);

    QString studioName() const { return QStringLiteral("Combinatorics"); }
    int maxN() const { return 20; }
    int maxSetSize() const { return 8; }

    int n() const { return m_n; }
    int k() const { return m_k; }
    void setN(int v);
    void setK(int v);
    QString factorialText() const;
    QString permutationsText() const;
    QString combinationsText() const;
    QString multisetText() const;
    QString catalanText() const;
    QVariantList pascalRows() const;
    QString partitionCountText() const;
    QString partitionsIntoText() const;
    QString bellText() const;
    QString stirling2Text() const;
    QString stirling1Text() const;

    int setSize() const { return m_setSize; }
    int chooseK() const { return m_chooseK; }
    int mode() const { return m_mode; }
    void setSetSize(int v);
    void setChooseK(int v);
    void setMode(int v);
    QVariantList arrangements() const { return m_arrangements; }
    QString arrangementCountText() const;
    int shownCount() const { return static_cast<int>(m_arrangements.size()); }
    bool truncated() const { return m_truncated; }

    int searchMode() const { return m_searchMode; }
    void setSearchMode(int v);

    QString weightsText() const { return m_weightsText; }
    int target() const { return m_target; }
    int maxTarget() const { return 100000; }
    void setWeightsText(const QString& s);
    void setTarget(int v);
    QVariantList searchWeights() const;
    QVariantList searchMask() const;
    bool searchFound() const { return m_searchFound; }
    QString searchSummary() const { return m_searchSummary; }

    int queensN() const { return m_queensN; }
    int maxQueens() const { return 12; }
    void setQueensN(int v);
    bool queensFound() const { return m_queensFound; }
    QVariantList queensPlacement() const;
    QString queensSummary() const { return m_queensSummary; }

    int colorPreset() const { return m_colorPreset; }
    QStringList colorPresetNames() const;
    int colorK() const { return m_colorK; }
    int maxColors() const { return 6; }
    void setColorPreset(int v);
    void setColorK(int v);
    int colorVertexCount() const { return m_colorVertexCount; }
    QVariantList colorEdges() const { return m_colorEdges; }
    bool colorFound() const { return m_colorFound; }
    QVariantList colorAssignment() const;
    QString colorSummary() const { return m_colorSummary; }

    int rankMode() const { return m_rankMode; }
    int rankN() const { return m_rankN; }
    int rankK() const { return m_rankK; }
    int rankMaxN() const;
    int rankIndex() const { return m_rankIndex; }
    int rankCount() const { return m_rankCount; }
    QString rankCountText() const;
    QString rankStructureText() const { return m_rankStructureText; }
    void setRankMode(int v);
    void setRankN(int v);
    void setRankK(int v);
    void setRankIndex(int v);

    QVariantList sudokuCells() const;
    QVariantList sudokuGiven() const;
    bool sudokuSolved() const { return m_sudokuSolved; }
    QString sudokuStatus() const { return m_sudokuStatus; }
    Q_INVOKABLE void sudokuSetCell(int index, int value);
    Q_INVOKABLE void sudokuSolve();
    Q_INVOKABLE void sudokuClear();
    Q_INVOKABLE void sudokuExample();

signals:
    void paramsChanged();
    void enumChanged();
    void searchChanged();
    void rankChanged();
    void sudokuChanged();

private:
    void recomputeEnum();
    void recomputeSearch();
    void recomputeQueens();
    void recomputeColoring();
    void recomputeRank();

    int m_n = 5;
    int m_k = 2;

    int m_setSize = 4;
    int m_chooseK = 2;
    int m_mode = 0;
    QVariantList m_arrangements;                 // capped list of formatted strings
    algorithms::combinatorics::count m_total = 0;  // true arrangement count
    bool m_truncated = false;

    int m_searchMode = 0;

    QString m_weightsText = QStringLiteral("3 34 4 12 5 2");
    int m_target = 9;
    std::vector<int> m_weights;                  // parsed from m_weightsText
    std::vector<bool> m_searchMask;              // which weights the found subset uses
    bool m_searchFound = false;
    QString m_searchSummary;

    int m_queensN = 8;
    std::vector<int> m_queensPlacement;          // col per row (empty when none)
    bool m_queensFound = false;
    QString m_queensSummary;

    int m_colorPreset = 0;
    int m_colorK = 3;
    int m_colorVertexCount = 0;
    QVariantList m_colorEdges;                   // list of [u, v]
    std::vector<int> m_colorAssignment;          // color index per vertex (empty when none)
    bool m_colorFound = false;
    QString m_colorSummary;

    int m_rankMode = 0;
    int m_rankN = 4;
    int m_rankK = 2;
    int m_rankIndex = 0;
    int m_rankCount = 1;                          // N for the current mode/n/k (fits int by cap)
    QString m_rankStructureText;

    std::vector<int> m_clues = std::vector<int>(81, 0);      // the user's clue grid (row-major, 0 = blank)
    std::vector<int> m_solution = std::vector<int>(81, 0);   // last solved grid
    bool m_sudokuSolved = false;
    QString m_sudokuStatus;
};

}  // namespace algorithms::combinatorics::studio
