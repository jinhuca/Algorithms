import QtQuick
import NumericsStudio
import UiKit

// Numerics Algorithm Studio content, chrome-free like the other studios' Roots so the
// Algorithms umbrella can host it. Exposes `page`, `pageTitle`, `goHome()`, `titleControls`,
// `iconSource` and `version` for the host title bar — same contract as the other Roots.
Item {
    id: root

    property Component titleControls: null
    readonly property string iconSource: "qrc:/qt/qml/NumericsStudio/nu_logo.svg"
    readonly property string version: "0.2.0"

    property string page: "home"
    function goHome()          { root.page = "home"; }
    function showPrimes()      { root.page = "primes"; }
    function showRoots()       { root.page = "roots"; }
    function showIntegration() { root.page = "integration"; }
    function showTheory()      { root.page = "theory"; }
    function showLinalg()      { root.page = "linalg"; }
    function showKnowledge()   { root.page = "knowledge"; }

    readonly property string pageTitle:
          page === "primes"      ? "Primes & Factorization"
        : page === "roots"       ? "Root Finder"
        : page === "integration" ? "Integration"
        : page === "theory"      ? "Number Theory Calculator"
        : page === "linalg"      ? "Linear Algebra"
        : page === "knowledge"   ? "Numerics Reference"
        :                          "Numerics Algorithm Studio"

    NumericsController { id: engine }

    HomePage {
        anchors.fill: parent
        visible: root.page === "home"
        studioName: engine.studioName
        onPrimesRequested: root.showPrimes()
        onRootsRequested: root.showRoots()
        onIntegrationRequested: root.showIntegration()
        onTheoryRequested: root.showTheory()
        onLinalgRequested: root.showLinalg()
        onKnowledgeRequested: root.showKnowledge()
    }
    PrimesPage {
        anchors.fill: parent
        visible: root.page === "primes"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    RootFinderPage {
        anchors.fill: parent
        visible: root.page === "roots"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    IntegrationPage {
        anchors.fill: parent
        visible: root.page === "integration"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    NumberTheoryPage {
        anchors.fill: parent
        visible: root.page === "theory"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    LinearAlgebraPage {
        anchors.fill: parent
        visible: root.page === "linalg"
        ctl: engine
        onHomeRequested: root.goHome()
    }
    KnowledgePage {
        anchors.fill: parent
        visible: root.page === "knowledge"
        onHomeRequested: root.goHome()
    }
}
