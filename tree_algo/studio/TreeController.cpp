#include "TreeController.h"

#include <QRandomGenerator>
#include <QStringList>
#include <QVariantMap>

#include <algorithm>
#include <climits>
#include <functional>
#include <iterator>
#include <string>

namespace algorithms::tree::studio {

namespace {

// Pack one drawable node into the map the QML tree view reads.
template <class Node>
QVariantMap packNode(const Node& n) {
    QVariantMap m;
    m[QStringLiteral("value")] = n.value;
    m[QStringLiteral("depth")] = n.depth;
    m[QStringLiteral("index")] = n.index;
    m[QStringLiteral("parent")] = n.parent;
    return m;
}

// Minimum-combining functor for the segment tree (range min).
struct MinCombine {
    int operator()(int a, int b) const { return std::min(a, b); }
};

}  // namespace

TreeController::TreeController(QObject* parent) : QObject(parent) {
    // Seed each workspace so the studio opens with something to look at.
    m_values = {50, 30, 70, 20, 40, 60, 80, 10};
    for (int v : {5, 3, 8, 1, 9, 2, 7, 6}) m_heap.push(v);
    m_range = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8};
    for (const char* w : {"cat", "car", "card", "care", "dog", "do"}) {
        m_trie.insert(w);
        m_trieWords << QString::fromUtf8(w);
    }
    m_trieQuery = QStringLiteral("car");
    recomputeTree();
    recomputeHeap();
    recomputeRange();
    recomputeTrie();
}

// ------------------------------------------------------------- BST / AVL ----

void TreeController::setUseAvl(bool v) {
    if (m_useAvl == v)
        return;
    m_useAvl = v;
    recomputeTree();
    emit treeChanged();
}

void TreeController::insertValue(int v) {
    if (std::find(m_values.begin(), m_values.end(), v) != m_values.end())
        return;  // set semantics — ignore duplicates (keeps shape reproducible)
    m_values.push_back(v);
    recomputeTree();
    emit treeChanged();
}

void TreeController::eraseValue(int v) {
    const auto it = std::find(m_values.begin(), m_values.end(), v);
    if (it == m_values.end())
        return;
    m_values.erase(it);
    recomputeTree();
    emit treeChanged();
}

void TreeController::clearTree() {
    if (m_values.empty())
        return;
    m_values.clear();
    recomputeTree();
    emit treeChanged();
}

void TreeController::randomTree() {
    m_values.clear();
    const int count = 7 + static_cast<int>(QRandomGenerator::global()->bounded(5));  // 7..11
    while (static_cast<int>(m_values.size()) < count) {
        const int v = 1 + static_cast<int>(QRandomGenerator::global()->bounded(99));
        if (std::find(m_values.begin(), m_values.end(), v) == m_values.end())
            m_values.push_back(v);
    }
    recomputeTree();
    emit treeChanged();
}

void TreeController::recomputeTree() {
    m_treeNodes.clear();
    std::vector<int> sorted;
    int maxIndex = 0, maxDepth = 0;

    if (m_useAvl) {
        avl<int> t;
        for (int v : m_values) t.insert(v);
        for (const auto& n : t.layout()) {
            m_treeNodes << packNode(n);
            maxIndex = std::max(maxIndex, n.index);
            maxDepth = std::max(maxDepth, n.depth);
        }
        m_treeHeight = t.height();
        sorted = t.inorder();
    } else {
        bst<int> t;
        for (int v : m_values) t.insert(v);
        for (const auto& n : t.layout()) {
            m_treeNodes << packNode(n);
            maxIndex = std::max(maxIndex, n.index);
            maxDepth = std::max(maxDepth, n.depth);
        }
        // Plain BST has no height() accessor; derive it from the layout's deepest level.
        m_treeHeight = m_values.empty() ? 0 : maxDepth + 1;
        sorted = t.inorder();
    }

    m_treeSpan = std::max(1, maxIndex + 1);
    m_treeMaxDepth = maxDepth;

    QStringList parts;
    for (int v : sorted) parts << QString::number(v);
    m_treeInorderText = parts.join(QStringLiteral("  "));
}

// ------------------------------------------------------------------ Heap ----

void TreeController::heapPush(int v) {
    m_heap.push(v);
    recomputeHeap();
    emit heapChanged();
}

void TreeController::heapPop() {
    if (m_heap.empty())
        return;
    m_heap.pop();
    recomputeHeap();
    emit heapChanged();
}

void TreeController::heapClear() {
    if (m_heap.empty())
        return;
    while (!m_heap.empty()) m_heap.pop();
    recomputeHeap();
    emit heapChanged();
}

void TreeController::heapRandom() {
    while (!m_heap.empty()) m_heap.pop();
    const int count = 6 + static_cast<int>(QRandomGenerator::global()->bounded(6));  // 6..11
    for (int i = 0; i < count; ++i)
        m_heap.push(1 + static_cast<int>(QRandomGenerator::global()->bounded(99)));
    recomputeHeap();
    emit heapChanged();
}

void TreeController::recomputeHeap() {
    m_heapArray.clear();
    for (int v : m_heap.elements()) m_heapArray << v;
    m_heapTopText = m_heap.empty() ? QStringLiteral("—") : QString::number(m_heap.top());
}

// --------------------------------------------------------- Range queries ----

void TreeController::setRangeL(int v) {
    v = std::clamp(v, 0, kRangeN - 1);
    if (m_rangeL == v)
        return;
    m_rangeL = v;
    if (m_rangeR < m_rangeL)
        m_rangeR = m_rangeL;
    recomputeRange();
    emit rangeChanged();
}

void TreeController::setRangeR(int v) {
    v = std::clamp(v, 0, kRangeN - 1);
    if (m_rangeR == v)
        return;
    m_rangeR = v;
    if (m_rangeL > m_rangeR)
        m_rangeL = m_rangeR;
    recomputeRange();
    emit rangeChanged();
}

void TreeController::setCell(int i, int v) {
    if (i < 0 || i >= kRangeN)
        return;
    if (m_range[static_cast<std::size_t>(i)] == v)
        return;
    m_range[static_cast<std::size_t>(i)] = v;
    recomputeRange();
    emit rangeChanged();
}

void TreeController::recomputeRange() {
    const std::size_t n = m_range.size();

    // Fenwick: load each value, read prefix sums and the [l, r] range sum.
    fenwick fw(n);
    for (std::size_t i = 0; i < n; ++i) fw.add(i, m_range[i]);

    m_rangeArray.clear();
    m_rangePrefix.clear();
    for (std::size_t i = 0; i < n; ++i) {
        m_rangeArray << m_range[i];
        m_rangePrefix << static_cast<qlonglong>(fw.prefix_sum(i));
    }

    const std::size_t l = static_cast<std::size_t>(m_rangeL);
    const std::size_t r = static_cast<std::size_t>(m_rangeR);
    m_rangeSumText = QString::number(static_cast<qlonglong>(fw.range_sum(l, r)));

    // Segment tree (min) over the same array for the [l, r] range minimum.
    segment_tree<int, MinCombine> st(m_range, INT_MAX, MinCombine{});
    m_rangeMinText = QString::number(st.query(l, r));
}

// ------------------------------------------------------------------ Trie ----

namespace {
// The trie core handles lowercase a-z only — keep just those letters.
QString sanitizeWord(const QString& w) {
    QString out;
    for (const QChar c : w.toLower())
        if (c >= QLatin1Char('a') && c <= QLatin1Char('z'))
            out += c;
    return out;
}
}  // namespace

void TreeController::insertWord(const QString& w) {
    const QString clean = sanitizeWord(w);
    if (clean.isEmpty() || m_trieWords.contains(clean))
        return;
    m_trie.insert(clean.toStdString());
    m_trieWords << clean;
    m_trieWords.sort();
    recomputeTrie();
    emit trieChanged();
}

void TreeController::clearTrie() {
    if (m_trieWords.isEmpty())
        return;
    m_trie = algorithms::tree::trie{};
    m_trieWords.clear();
    recomputeTrie();
    emit trieChanged();
}

void TreeController::trieRandom() {
    static const char* const kPool[] = {"ant", "and", "ape", "apt", "bat", "bad", "bar",
                                        "cat", "car", "card", "care", "dog", "do", "dot", "dove"};
    const int poolSize = static_cast<int>(std::size(kPool));
    m_trie = algorithms::tree::trie{};
    m_trieWords.clear();
    const int count = 5 + static_cast<int>(QRandomGenerator::global()->bounded(4));  // 5..8
    while (m_trieWords.size() < count) {
        const QString word =
            QString::fromUtf8(kPool[QRandomGenerator::global()->bounded(poolSize)]);
        if (!m_trieWords.contains(word)) {
            m_trie.insert(word.toStdString());
            m_trieWords << word;
        }
    }
    m_trieWords.sort();
    recomputeTrie();
    emit trieChanged();
}

void TreeController::setTrieQuery(const QString& s) {
    const QString clean = sanitizeWord(s);
    if (m_trieQuery == clean)
        return;
    m_trieQuery = clean;
    recomputeTrieQuery();
    emit trieChanged();
}

void TreeController::recomputeTrie() {
    m_trieNodes.clear();
    double maxX = 0.0;
    int maxDepth = 0;
    for (const trie_view& n : m_trie.layout()) {
        QVariantMap m;
        m[QStringLiteral("label")] = (n.label == '\0') ? QString() : QString(QChar(n.label));
        m[QStringLiteral("depth")] = n.depth;
        m[QStringLiteral("x")] = n.x;
        m[QStringLiteral("parent")] = n.parent;
        m[QStringLiteral("word")] = n.word;
        m_trieNodes << m;
        maxX = std::max(maxX, n.x);
        maxDepth = std::max(maxDepth, n.depth);
    }
    m_trieSpan = maxX + 1.0;
    m_trieMaxDepth = maxDepth;
    m_trieWordCount = static_cast<int>(m_trie.size());
    recomputeTrieQuery();
}

void TreeController::recomputeTrieQuery() {
    const std::string q = m_trieQuery.toStdString();
    m_trieHasWord = !q.empty() && m_trie.contains(q);
    m_trieHasPrefix = !q.empty() && m_trie.starts_with(q);
}

}  // namespace algorithms::tree::studio
