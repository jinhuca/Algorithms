import QtQuick
import TreeStudio
import UiKit

// Tree Algorithm Studio content, chrome-free like the other studios' Roots so the Algorithms
// umbrella can host it. Exposes `page`, `pageTitle`, `goHome()`, `titleControls`, `iconSource`
// and `version` for the host title bar — same contract as the other Roots.
Item {
    id: root

    property Component titleControls: null
    readonly property string iconSource: "qrc:/qt/qml/TreeStudio/tr_logo.svg"
    readonly property string version: "0.2.0"

    property string page: "home"
    function goHome()        { root.page = "home"; }
    function showTree()      { root.page = "tree"; }
    function showHeap()      { root.page = "heap"; }
    function showRange()     { root.page = "range"; }
    function showTrie()      { root.page = "trie"; }
    function showKnowledge() { root.page = "knowledge"; }

    readonly property string pageTitle:
          page === "tree"      ? "Binary Search Tree / AVL"
        : page === "heap"      ? "Binary Heap"
        : page === "range"     ? "Range Queries"
        : page === "trie"      ? "Trie"
        : page === "knowledge" ? "Tree Reference"
        :                        "Tree Algorithm Studio"

    TreeController { id: engine }

    HomePage {
        anchors.fill: parent
        visible: root.page === "home"
        studioName: engine.studioName
        onTreeRequested: root.showTree()
        onHeapRequested: root.showHeap()
        onRangeRequested: root.showRange()
        onTrieRequested: root.showTrie()
        onKnowledgeRequested: root.showKnowledge()
    }
    TreePage {
        anchors.fill: parent
        visible: root.page === "tree"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    HeapPage {
        anchors.fill: parent
        visible: root.page === "heap"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    RangePage {
        anchors.fill: parent
        visible: root.page === "range"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    TriePage {
        anchors.fill: parent
        visible: root.page === "trie"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    KnowledgePage {
        anchors.fill: parent
        visible: root.page === "knowledge"
        onHomeRequested: root.goHome()
    }
}
