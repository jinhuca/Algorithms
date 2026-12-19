import QtQuick
import CombinatoricsStudio
import UiKit

// Combinatorics Studio content, chrome-free like the other studios' Roots so the Algorithms
// umbrella can host it. Exposes `page`, `pageTitle`, `goHome()`, `titleControls`, `iconSource`
// and `version` for the host title bar — same contract as FoundationRoot / SortRoot.
Item {
    id: root

    property Component titleControls: null
    readonly property string iconSource: "qrc:/qt/qml/CombinatoricsStudio/cb_logo.svg"
    readonly property string version: "0.2.0"

    property string page: "home"
    function goHome()         { root.page = "home"; }
    function showCalculator() { root.page = "calculator"; }
    function showPascal()     { root.page = "pascal"; }
    function showEnumerator() { root.page = "enumerator"; }
    function showRanking()    { root.page = "ranking"; }
    function showSearch()     { root.page = "search"; }
    function showSudoku()     { root.page = "sudoku"; }
    function showKnowledge()  { root.page = "knowledge"; }

    readonly property string pageTitle:
          page === "calculator" ? "Counting Calculator"
        : page === "pascal"     ? "Pascal's Triangle"
        : page === "enumerator" ? "Permutations & Combinations"
        : page === "ranking"    ? "Ranking & Unranking"
        : page === "search"     ? "Combinatorial Search"
        : page === "sudoku"     ? "Sudoku Solver"
        : page === "knowledge"  ? "Combinatorics Reference"
        :                         "Combinatorics Algorithm Studio"

    CombinatoricsController { id: engine }

    HomePage {
        anchors.fill: parent
        visible: root.page === "home"
        studioName: engine.studioName
        onCalculatorRequested: root.showCalculator()
        onPascalRequested: root.showPascal()
        onEnumeratorRequested: root.showEnumerator()
        onRankingRequested: root.showRanking()
        onSearchRequested: root.showSearch()
        onSudokuRequested: root.showSudoku()
        onKnowledgeRequested: root.showKnowledge()
    }
    CalculatorPage {
        anchors.fill: parent
        visible: root.page === "calculator"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    PascalPage {
        anchors.fill: parent
        visible: root.page === "pascal"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    EnumeratorPage {
        anchors.fill: parent
        visible: root.page === "enumerator"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    RankingPage {
        anchors.fill: parent
        visible: root.page === "ranking"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    SearchPage {
        anchors.fill: parent
        visible: root.page === "search"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    SudokuPage {
        anchors.fill: parent
        visible: root.page === "sudoku"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    KnowledgePage {
        anchors.fill: parent
        visible: root.page === "knowledge"
        onHomeRequested: root.goHome()
    }
}
