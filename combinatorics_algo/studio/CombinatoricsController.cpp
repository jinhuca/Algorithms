#include "CombinatoricsController.h"

#include <algorithm>
#include <string>

namespace algorithms::combinatorics::studio {

namespace cb = algorithms::combinatorics;

namespace {

// u64 -> grouped decimal string, e.g. 3628800 -> "3,628,800".
QString grouped(cb::count v) {
    QString s = QString::number(static_cast<qulonglong>(v));
    for (int i = s.size() - 3; i > 0; i -= 3) s.insert(i, QLatin1Char(','));
    return s;
}

// A single arrangement (elements 1..n) as a space-separated string; "∅" when empty.
QString fmtSeq(const std::vector<int>& v) {
    if (v.empty()) return QStringLiteral("\u2205");
    QString s;
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i) s += QLatin1Char(' ');
        s += QString::number(v[i]);
    }
    return s;
}

constexpr int kArrangementCap = 2000;   // list at most this many; the true count is always exact

// A named example graph for the coloring mode: vertex count + undirected edge list.
struct Preset { const char* name; int n; std::vector<std::pair<int, int>> edges; };

Preset presetGraph(int idx) {
    switch (idx) {
        case 1:  return {"4-cycle C\u2084", 4, {{0,1},{1,2},{2,3},{3,0}}};                 // 2-colorable
        case 2:  return {"Complete K\u2084", 4, {{0,1},{0,2},{0,3},{1,2},{1,3},{2,3}}};    // needs 4
        case 3:  return {"Petersen", 10, {{0,1},{1,2},{2,3},{3,4},{4,0},                    // outer 5-cycle
                                          {0,5},{1,6},{2,7},{3,8},{4,9},                     // spokes
                                          {5,7},{7,9},{9,6},{6,8},{8,5}}};                   // inner pentagram (needs 3)
        default: return {"Triangle K\u2083", 3, {{0,1},{1,2},{0,2}}};                       // needs 3
    }
}

}  // namespace

CombinatoricsController::CombinatoricsController(QObject* parent) : QObject(parent) {
    recomputeEnum();
    recomputeSearch();
    recomputeQueens();
    recomputeColoring();
    recomputeRank();
    sudokuExample();
}

// ---- Calculator / Pascal ----

void CombinatoricsController::setN(int v) {
    v = std::clamp(v, 0, maxN());
    if (v == m_n) return;
    m_n = v;
    if (m_k > m_n) m_k = m_n;     // keep k <= n
    emit paramsChanged();
}

void CombinatoricsController::setK(int v) {
    v = std::clamp(v, 0, m_n);
    if (v == m_k) return;
    m_k = v;
    emit paramsChanged();
}

QString CombinatoricsController::factorialText() const {
    return grouped(cb::factorial(static_cast<unsigned>(m_n)));
}
QString CombinatoricsController::permutationsText() const {
    return grouped(cb::permutations(static_cast<unsigned>(m_n), static_cast<unsigned>(m_k)));
}
QString CombinatoricsController::combinationsText() const {
    return grouped(cb::combinations(static_cast<unsigned>(m_n), static_cast<unsigned>(m_k)));
}
QString CombinatoricsController::multisetText() const {
    return grouped(cb::combinations_with_repetition(static_cast<unsigned>(m_n), static_cast<unsigned>(m_k)));
}
QString CombinatoricsController::catalanText() const {
    return grouped(cb::catalan(static_cast<unsigned>(m_n)));
}
QString CombinatoricsController::partitionCountText() const {
    return grouped(cb::partition_count(static_cast<unsigned>(m_n)));
}
QString CombinatoricsController::partitionsIntoText() const {
    return grouped(cb::partitions_into(static_cast<unsigned>(m_n), static_cast<unsigned>(m_k)));
}
QString CombinatoricsController::bellText() const {
    return grouped(cb::bell(static_cast<unsigned>(m_n)));
}
QString CombinatoricsController::stirling2Text() const {
    return grouped(cb::stirling_second(static_cast<unsigned>(m_n), static_cast<unsigned>(m_k)));
}
QString CombinatoricsController::stirling1Text() const {
    return grouped(cb::stirling_first(static_cast<unsigned>(m_n), static_cast<unsigned>(m_k)));
}

QVariantList CombinatoricsController::pascalRows() const {
    QVariantList rows;
    for (unsigned r = 0; r <= static_cast<unsigned>(m_n); ++r) {
        QVariantList cells;
        for (unsigned c = 0; c <= r; ++c)
            cells.append(grouped(cb::combinations(r, c)));
        rows.append(QVariant(cells));
    }
    return rows;
}

// ---- Enumerator ----

void CombinatoricsController::setSetSize(int v) {
    v = std::clamp(v, 1, maxSetSize());
    if (v == m_setSize) return;
    m_setSize = v;
    recomputeEnum();
    emit enumChanged();
}

void CombinatoricsController::setChooseK(int v) {
    // with-repetition allows k > setSize; others are capped at setSize
    const int hi = (m_mode == 3) ? 12 : m_setSize;
    v = std::clamp(v, 0, hi);
    if (v == m_chooseK) return;
    m_chooseK = v;
    recomputeEnum();
    emit enumChanged();
}

void CombinatoricsController::setMode(int v) {
    v = std::clamp(v, 0, 3);
    if (v == m_mode) return;
    m_mode = v;
    if (m_mode != 3 && m_chooseK > m_setSize) m_chooseK = m_setSize;
    recomputeEnum();
    emit enumChanged();
}

QString CombinatoricsController::arrangementCountText() const { return grouped(m_total); }

void CombinatoricsController::recomputeEnum() {
    std::vector<int> seq(static_cast<std::size_t>(m_setSize));
    for (int i = 0; i < m_setSize; ++i) seq[static_cast<std::size_t>(i)] = i + 1;

    const unsigned n = static_cast<unsigned>(m_setSize);
    const unsigned k = static_cast<unsigned>(m_chooseK);
    m_arrangements.clear();
    auto collect = [&](const std::vector<int>& a) {
        if (m_arrangements.size() < kArrangementCap) m_arrangements.append(fmtSeq(a));
    };

    switch (m_mode) {
        case 0:  m_total = cb::factorial(n);
                 cb::for_each_permutation(seq, collect); break;
        case 1:  m_total = cb::permutations(n, k);
                 cb::for_each_k_permutation(seq, k, collect); break;
        case 2:  m_total = cb::combinations(n, k);
                 cb::for_each_combination(seq, k, collect); break;
        default: m_total = cb::combinations_with_repetition(n, k);
                 cb::for_each_combination_with_repetition(seq, k, collect); break;
    }
    m_truncated = static_cast<cb::count>(m_arrangements.size()) < m_total;
}

// ---- Search (subset-sum) ----

void CombinatoricsController::setWeightsText(const QString& s) {
    if (s == m_weightsText) return;
    m_weightsText = s;
    recomputeSearch();
    emit searchChanged();
}

void CombinatoricsController::setTarget(int v) {
    v = std::clamp(v, 0, maxTarget());
    if (v == m_target) return;
    m_target = v;
    recomputeSearch();
    emit searchChanged();
}

QVariantList CombinatoricsController::searchWeights() const {
    QVariantList out;
    for (int w : m_weights) out.append(w);
    return out;
}

QVariantList CombinatoricsController::searchMask() const {
    QVariantList out;
    for (bool b : m_searchMask) out.append(b);
    return out;
}

void CombinatoricsController::recomputeSearch() {
    // Parse non-negative integers out of the free-text field (any non-digit separates them).
    m_weights.clear();
    constexpr std::size_t kMaxWeights = 18;      // keep the backtracking bounded
    long long cur = -1;                          // -1 = "no digits yet"
    const QString& t = m_weightsText;
    for (int i = 0; i <= t.size(); ++i) {
        const bool digit = i < t.size() && t.at(i).isDigit();
        if (digit) {
            cur = (cur < 0 ? 0 : cur) * 10 + (t.at(i).unicode() - u'0');
            if (cur > maxTarget()) cur = maxTarget();
        } else if (cur >= 0) {
            if (m_weights.size() < kMaxWeights) m_weights.push_back(static_cast<int>(cur));
            cur = -1;
        }
    }

    const auto idx = cb::subset_sum(m_weights, m_target);
    m_searchMask.assign(m_weights.size(), false);
    m_searchFound = idx.has_value();

    if (m_searchFound) {
        QString parts;
        long long sum = 0;
        for (std::size_t i : *idx) {
            m_searchMask[i] = true;
            if (!parts.isEmpty()) parts += QStringLiteral(" + ");
            parts += QString::number(m_weights[i]);
            sum += m_weights[i];
        }
        if (idx->empty()) parts = QStringLiteral("\u2205");   // empty subset (target 0)
        m_searchSummary = parts + QStringLiteral(" = ") + QString::number(sum);
    } else {
        m_searchSummary = QStringLiteral("no subset of these sums to ") + QString::number(m_target);
    }
}

void CombinatoricsController::setSearchMode(int v) {
    v = std::clamp(v, 0, 2);
    if (v == m_searchMode) return;
    m_searchMode = v;
    emit searchChanged();
}

// ---- n-queens ----

void CombinatoricsController::setQueensN(int v) {
    v = std::clamp(v, 1, maxQueens());
    if (v == m_queensN) return;
    m_queensN = v;
    recomputeQueens();
    emit searchChanged();
}

QVariantList CombinatoricsController::queensPlacement() const {
    QVariantList out;
    for (int c : m_queensPlacement) out.append(c);
    return out;
}

void CombinatoricsController::recomputeQueens() {
    const auto sol = cb::n_queens(static_cast<unsigned>(m_queensN));
    m_queensFound = sol.has_value();
    m_queensPlacement = m_queensFound ? *sol : std::vector<int>{};
    m_queensSummary = m_queensFound
        ? QString::number(m_queensN) + QStringLiteral(" non-attacking queens placed")
        : QStringLiteral("no solution for an ") + QString::number(m_queensN) + QStringLiteral("×")
              + QString::number(m_queensN) + QStringLiteral(" board");
}

// ---- graph coloring ----

QStringList CombinatoricsController::colorPresetNames() const {
    QStringList names;
    for (int i = 0; i < 4; ++i) names << QString::fromUtf8(presetGraph(i).name);
    return names;
}

QVariantList CombinatoricsController::colorAssignment() const {
    QVariantList out;
    for (int c : m_colorAssignment) out.append(c);
    return out;
}

void CombinatoricsController::setColorPreset(int v) {
    v = std::clamp(v, 0, 3);
    if (v == m_colorPreset) return;
    m_colorPreset = v;
    recomputeColoring();
    emit searchChanged();
}

void CombinatoricsController::setColorK(int v) {
    v = std::clamp(v, 1, maxColors());
    if (v == m_colorK) return;
    m_colorK = v;
    recomputeColoring();
    emit searchChanged();
}

void CombinatoricsController::recomputeColoring() {
    const Preset g = presetGraph(m_colorPreset);
    m_colorVertexCount = g.n;

    // edges for drawing, and adjacency (both directions) for the solver
    m_colorEdges.clear();
    std::vector<std::vector<int>> adj(static_cast<std::size_t>(g.n));
    for (const auto& [u, v] : g.edges) {
        m_colorEdges.append(QVariantList{u, v});
        adj[static_cast<std::size_t>(u)].push_back(v);
        adj[static_cast<std::size_t>(v)].push_back(u);
    }

    const auto col = cb::graph_coloring(adj, m_colorK);
    m_colorFound = col.has_value();
    m_colorAssignment = m_colorFound ? *col : std::vector<int>{};
    m_colorSummary = m_colorFound
        ? QStringLiteral("proper ") + QString::number(m_colorK) + QStringLiteral("-coloring found")
        : QStringLiteral("not ") + QString::number(m_colorK) + QStringLiteral("-colorable");
}

// ---- ranking / unranking ----

// Per-mode cap on n so the total count N stays small enough to navigate with a slider (and fit
// an int): permutations n! (n<=10), combinations C(n,k) (n<=20), subsets 2^n (n<=16).
int CombinatoricsController::rankMaxN() const {
    switch (m_rankMode) {
        case 1:  return 20;
        case 2:  return 16;
        default: return 10;
    }
}

QString CombinatoricsController::rankCountText() const { return grouped(static_cast<cb::count>(m_rankCount)); }

void CombinatoricsController::setRankMode(int v) {
    v = std::clamp(v, 0, 2);
    if (v == m_rankMode) return;
    m_rankMode = v;
    m_rankN = std::clamp(m_rankN, 0, rankMaxN());
    if (m_rankK > m_rankN) m_rankK = m_rankN;
    recomputeRank();
    emit rankChanged();
}

void CombinatoricsController::setRankN(int v) {
    v = std::clamp(v, 0, rankMaxN());
    if (v == m_rankN) return;
    m_rankN = v;
    if (m_rankK > m_rankN) m_rankK = m_rankN;
    recomputeRank();
    emit rankChanged();
}

void CombinatoricsController::setRankK(int v) {
    v = std::clamp(v, 0, m_rankN);
    if (v == m_rankK) return;
    m_rankK = v;
    recomputeRank();
    emit rankChanged();
}

void CombinatoricsController::setRankIndex(int v) {
    v = std::clamp(v, 0, m_rankCount - 1);
    if (v == m_rankIndex) return;
    m_rankIndex = v;
    recomputeRank();
    emit rankChanged();
}

void CombinatoricsController::recomputeRank() {
    const unsigned n = static_cast<unsigned>(m_rankN);
    const unsigned k = static_cast<unsigned>(m_rankK);

    cb::count total = 1;
    switch (m_rankMode) {
        case 1:  total = cb::combinations(n, k); break;
        case 2:  total = cb::count{1} << n; break;
        default: total = cb::factorial(n); break;
    }
    m_rankCount = static_cast<int>(total);
    m_rankIndex = std::clamp(m_rankIndex, 0, m_rankCount - 1);

    const cb::count r = static_cast<cb::count>(m_rankIndex);
    std::vector<int> s;
    bool asSet = true;
    switch (m_rankMode) {
        case 1:  s = cb::nth_combination(n, k, r); break;
        case 2:  s = cb::nth_subset(n, r); break;
        default: s = cb::nth_permutation(n, r); asSet = false; break;   // a sequence, not a set
    }

    if (asSet) {
        QString body;
        for (int e : s) { if (!body.isEmpty()) body += QStringLiteral(", "); body += QString::number(e); }
        m_rankStructureText = body.isEmpty() ? QStringLiteral("\u2205") : QStringLiteral("{") + body + QStringLiteral("}");
    } else {
        QString body;
        for (std::size_t i = 0; i < s.size(); ++i) { if (i) body += QLatin1Char(' '); body += QString::number(s[i]); }
        m_rankStructureText = body.isEmpty() ? QStringLiteral("( )") : body;
    }
}

// ---- Sudoku (exact cover) ----

QVariantList CombinatoricsController::sudokuCells() const {
    const std::vector<int>& g = m_sudokuSolved ? m_solution : m_clues;
    QVariantList out;
    for (int v : g) out.append(v);
    return out;
}

QVariantList CombinatoricsController::sudokuGiven() const {
    QVariantList out;
    for (int v : m_clues) out.append(v != 0);   // a clue iff the user set it
    return out;
}

void CombinatoricsController::sudokuSetCell(int index, int value) {
    if (index < 0 || index >= 81) return;
    value = std::clamp(value, 0, 9);
    m_clues[static_cast<std::size_t>(index)] = value;
    m_sudokuSolved = false;                     // editing a clue invalidates the shown solution
    m_sudokuStatus.clear();
    emit sudokuChanged();
}

void CombinatoricsController::sudokuClear() {
    std::fill(m_clues.begin(), m_clues.end(), 0);
    m_sudokuSolved = false;
    m_sudokuStatus.clear();
    emit sudokuChanged();
}

void CombinatoricsController::sudokuExample() {
    static const int sample[81] = {
        5,3,0, 0,7,0, 0,0,0,   6,0,0, 1,9,5, 0,0,0,   0,9,8, 0,0,0, 0,6,0,
        8,0,0, 0,6,0, 0,0,3,   4,0,0, 8,0,3, 0,0,1,   7,0,0, 0,2,0, 0,0,6,
        0,6,0, 0,0,0, 2,8,0,   0,0,0, 4,1,9, 0,0,5,   0,0,0, 0,8,0, 0,7,9};
    m_clues.assign(sample, sample + 81);
    m_sudokuSolved = false;
    m_sudokuStatus.clear();
    emit sudokuChanged();
}

void CombinatoricsController::sudokuSolve() {
    std::vector<std::vector<int>> grid(9, std::vector<int>(9, 0));
    for (int i = 0; i < 81; ++i) grid[static_cast<std::size_t>(i / 9)][static_cast<std::size_t>(i % 9)] = m_clues[static_cast<std::size_t>(i)];

    const auto solved = cb::sudoku(grid);
    if (solved) {
        for (int i = 0; i < 81; ++i)
            m_solution[static_cast<std::size_t>(i)] = (*solved)[static_cast<std::size_t>(i / 9)][static_cast<std::size_t>(i % 9)];
        m_sudokuSolved = true;
        m_sudokuStatus = QStringLiteral("solved");
    } else {
        m_sudokuSolved = false;
        m_sudokuStatus = QStringLiteral("no solution — the clues conflict");
    }
    emit sudokuChanged();
}

}  // namespace algorithms::combinatorics::studio
