#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QtQmlIntegration>

#include <vector>

#include <tr/avl/avl.hpp>
#include <tr/bst/bst.hpp>
#include <tr/fenwick/fenwick.hpp>
#include <tr/heap/heap.hpp>
#include <tr/layout/layout.hpp>
#include <tr/segment_tree/segment_tree.hpp>
#include <tr/trie/trie.hpp>

namespace algorithms::tree::studio {

// Controller for the Tree studio. Four workspaces read from it:
//   * BST / AVL — insert / erase values into a plain BST or a self-balancing AVL (toggle), and
//     see the tree drawn with its in-order sequence and height.
//   * Heap — push / pop into a binary max-heap and see its level-order array and implicit tree.
//   * Range queries — an editable array with Fenwick range sums and a segment-tree range min.
//   * Trie — insert words and see the prefix tree; test whole-word and prefix membership.
class TreeController : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString studioName READ studioName CONSTANT)

    // ---- BST / AVL ----
    Q_PROPERTY(bool useAvl READ useAvl WRITE setUseAvl NOTIFY treeChanged)
    Q_PROPERTY(QVariantList treeNodes READ treeNodes NOTIFY treeChanged)  // {value,depth,index,parent}
    Q_PROPERTY(int treeSpan READ treeSpan NOTIFY treeChanged)             // node count (x scale)
    Q_PROPERTY(int treeMaxDepth READ treeMaxDepth NOTIFY treeChanged)     // deepest level (y scale)
    Q_PROPERTY(int treeHeight READ treeHeight NOTIFY treeChanged)         // height() from the core
    Q_PROPERTY(QString treeInorderText READ treeInorderText NOTIFY treeChanged)

    // ---- Heap ----
    Q_PROPERTY(QVariantList heapArray READ heapArray NOTIFY heapChanged)
    Q_PROPERTY(QString heapTopText READ heapTopText NOTIFY heapChanged)

    // ---- Range queries ----
    Q_PROPERTY(int rangeN READ rangeN CONSTANT)
    Q_PROPERTY(QVariantList rangeArray READ rangeArray NOTIFY rangeChanged)
    Q_PROPERTY(QVariantList rangePrefix READ rangePrefix NOTIFY rangeChanged)
    Q_PROPERTY(int rangeL READ rangeL WRITE setRangeL NOTIFY rangeChanged)
    Q_PROPERTY(int rangeR READ rangeR WRITE setRangeR NOTIFY rangeChanged)
    Q_PROPERTY(QString rangeSumText READ rangeSumText NOTIFY rangeChanged)
    Q_PROPERTY(QString rangeMinText READ rangeMinText NOTIFY rangeChanged)

    // ---- Trie ----
    Q_PROPERTY(QVariantList trieNodes READ trieNodes NOTIFY trieChanged)   // {label,depth,x,parent,word}
    Q_PROPERTY(double trieSpan READ trieSpan NOTIFY trieChanged)           // max x + 1 (x scale)
    Q_PROPERTY(int trieMaxDepth READ trieMaxDepth NOTIFY trieChanged)      // deepest level (y scale)
    Q_PROPERTY(int trieWordCount READ trieWordCount NOTIFY trieChanged)
    Q_PROPERTY(QStringList trieWords READ trieWords NOTIFY trieChanged)
    Q_PROPERTY(QString trieQuery READ trieQuery WRITE setTrieQuery NOTIFY trieChanged)
    Q_PROPERTY(bool trieHasWord READ trieHasWord NOTIFY trieChanged)
    Q_PROPERTY(bool trieHasPrefix READ trieHasPrefix NOTIFY trieChanged)

public:
    explicit TreeController(QObject* parent = nullptr);

    QString studioName() const { return QStringLiteral("Tree"); }

    // BST / AVL
    bool useAvl() const { return m_useAvl; }
    void setUseAvl(bool v);
    QVariantList treeNodes() const { return m_treeNodes; }
    int treeSpan() const { return m_treeSpan; }
    int treeMaxDepth() const { return m_treeMaxDepth; }
    int treeHeight() const { return m_treeHeight; }
    QString treeInorderText() const { return m_treeInorderText; }
    Q_INVOKABLE void insertValue(int v);
    Q_INVOKABLE void eraseValue(int v);
    Q_INVOKABLE void clearTree();
    Q_INVOKABLE void randomTree();

    // Heap
    QVariantList heapArray() const { return m_heapArray; }
    QString heapTopText() const { return m_heapTopText; }
    Q_INVOKABLE void heapPush(int v);
    Q_INVOKABLE void heapPop();
    Q_INVOKABLE void heapClear();
    Q_INVOKABLE void heapRandom();

    // Range queries
    int rangeN() const { return kRangeN; }
    QVariantList rangeArray() const { return m_rangeArray; }
    QVariantList rangePrefix() const { return m_rangePrefix; }
    int rangeL() const { return m_rangeL; }
    int rangeR() const { return m_rangeR; }
    void setRangeL(int v);
    void setRangeR(int v);
    QString rangeSumText() const { return m_rangeSumText; }
    QString rangeMinText() const { return m_rangeMinText; }
    Q_INVOKABLE void setCell(int i, int v);

    // Trie
    QVariantList trieNodes() const { return m_trieNodes; }
    double trieSpan() const { return m_trieSpan; }
    int trieMaxDepth() const { return m_trieMaxDepth; }
    int trieWordCount() const { return m_trieWordCount; }
    QStringList trieWords() const { return m_trieWords; }
    QString trieQuery() const { return m_trieQuery; }
    void setTrieQuery(const QString& s);
    bool trieHasWord() const { return m_trieHasWord; }
    bool trieHasPrefix() const { return m_trieHasPrefix; }
    Q_INVOKABLE void insertWord(const QString& w);
    Q_INVOKABLE void clearTrie();
    Q_INVOKABLE void trieRandom();

signals:
    void treeChanged();
    void heapChanged();
    void rangeChanged();
    void trieChanged();

private:
    void recomputeTree();
    void recomputeHeap();
    void recomputeRange();
    void recomputeTrie();
    void recomputeTrieQuery();

    // BST / AVL — values_ holds the set in insertion order so rebuilds (and the BST-vs-AVL
    // toggle) reproduce the same shape; the active structure is rebuilt from it.
    bool m_useAvl = false;
    std::vector<int> m_values;
    QVariantList m_treeNodes;
    int m_treeSpan = 1;
    int m_treeMaxDepth = 0;
    int m_treeHeight = 0;
    QString m_treeInorderText;

    // Heap
    algorithms::tree::heap<int> m_heap;
    QVariantList m_heapArray;
    QString m_heapTopText;

    // Range queries
    static constexpr int kRangeN = 12;
    std::vector<int> m_range;
    QVariantList m_rangeArray;
    QVariantList m_rangePrefix;
    int m_rangeL = 2;
    int m_rangeR = 7;
    QString m_rangeSumText;
    QString m_rangeMinText;

    // Trie — m_trie has no erase, so clear rebuilds it; m_trieWords drives the chips + rebuild.
    algorithms::tree::trie m_trie;
    QStringList m_trieWords;
    QVariantList m_trieNodes;
    double m_trieSpan = 1.0;
    int m_trieMaxDepth = 0;
    int m_trieWordCount = 0;
    QString m_trieQuery;
    bool m_trieHasWord = false;
    bool m_trieHasPrefix = false;
};

}  // namespace algorithms::tree::studio
