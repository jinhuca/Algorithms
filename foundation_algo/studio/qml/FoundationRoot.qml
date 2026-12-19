import QtQuick
import FoundationStudio
import UiKit

// Foundation (set-theory) Studio content, chrome-free like the other studios' Roots so the
// Algorithms umbrella can host it. Exposes `page`, `pageTitle`, `goHome()`, `titleControls`,
// `iconSource` and `version` for the host title bar — same contract as SortRoot.
Item {
    id: root

    property Component titleControls: null
    readonly property string iconSource: "qrc:/qt/qml/FoundationStudio/fo_logo.svg"
    readonly property string version: "0.2.0"

    // Which workspace is on screen ("home" = the landing card picker).
    property string page: "home"
    function goHome()        { root.page = "home"; }
    function showVisualizer(){ root.page = "visualizer"; }
    function showRelations() { root.page = "relations"; }
    function showFunctions() { root.page = "functions"; }
    function showPractice()  { root.page = "practice"; }
    function showKnowledge() { root.page = "knowledge"; }

    readonly property string pageTitle:
          page === "visualizer" ? "Set Visualizer"
        : page === "relations"  ? "Relations & Order"
        : page === "functions"  ? "Functions & Mappings"
        : page === "practice"   ? "Set Practice"
        : page === "knowledge"  ? "Set Theory Reference"
        :                         "Foundation Algorithm Studio"

    FoundationController { id: engine }
    RelationController { id: relEngine }
    FunctionController { id: fnEngine }

    HomePage {
        anchors.fill: parent
        visible: root.page === "home"
        studioName: engine.studioName
        onVisualizerRequested: root.showVisualizer()
        onRelationsRequested: root.showRelations()
        onFunctionsRequested: root.showFunctions()
        onPracticeRequested: root.showPractice()
        onKnowledgeRequested: root.showKnowledge()
    }
    VisualizerPage {
        anchors.fill: parent
        visible: root.page === "visualizer"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    RelationsPage {
        anchors.fill: parent
        visible: root.page === "relations"
        ctl: relEngine
        onHomeRequested: root.goHome()
    }
    FunctionPage {
        anchors.fill: parent
        visible: root.page === "functions"
        ctl: fnEngine
        onHomeRequested: root.goHome()
    }
    PracticePage {
        anchors.fill: parent
        visible: root.page === "practice"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    KnowledgePage {
        anchors.fill: parent
        visible: root.page === "knowledge"
        onHomeRequested: root.goHome()
    }
}
