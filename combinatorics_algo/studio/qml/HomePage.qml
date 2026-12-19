pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Combinatorics studio landing page: logo + name over four entry cards routing to the
// Counting Calculator, Pascal's Triangle, the Permutations & Combinations enumerator, and the
// Reference. CombinatoricsRoot wires the signals to its page navigation.
Item {
    id: home

    property string studioName: "Combinatorics"

    signal calculatorRequested()
    signal pascalRequested()
    signal enumeratorRequested()
    signal rankingRequested()
    signal searchRequested()
    signal sudokuRequested()
    signal knowledgeRequested()

    component EntryCard: Rectangle {
        id: card
        property string glyph: ""
        property string heading: ""
        property string blurb: ""
        signal activated()

        implicitWidth: 300
        implicitHeight: 220
        radius: 12
        color: cardArea.containsMouse ? UiPalette.buttonHover : UiPalette.panelBg
        border.width: cardArea.containsMouse ? 2 : 1
        border.color: cardArea.containsMouse ? UiPalette.accent : UiPalette.panelBorder

        ColumnLayout {
            anchors.centerIn: parent
            width: card.width - 48
            spacing: 14
            Label {
                text: card.glyph
                font.family: "Segoe UI Emoji"
                font.pixelSize: 54
                horizontalAlignment: Text.AlignHCenter
                Layout.preferredHeight: 68
                Layout.fillWidth: true
            }
            Label {
                text: card.heading
                color: UiPalette.textPrimary
                font.pixelSize: 20; font.bold: true
                Layout.alignment: Qt.AlignHCenter
            }
            Label {
                text: card.blurb
                color: UiPalette.textMuted
                font.pixelSize: 13
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
            }
        }
        MouseArea {
            id: cardArea
            anchors.fill: parent
            hoverEnabled: true
            cursorShape: Qt.PointingHandCursor
            onClicked: card.activated()
        }
        Behavior on border.color { ColorAnimation { duration: 120 } }
    }

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 24

        Image {
            source: "qrc:/qt/qml/CombinatoricsStudio/cb_logo.svg"
            Layout.preferredWidth: 96; Layout.preferredHeight: 96
            sourceSize.width: 192; sourceSize.height: 192
            fillMode: Image.PreserveAspectFit; smooth: true
            Layout.alignment: Qt.AlignHCenter
        }
        Label {
            text: home.studioName + " Algorithm Studio"
            color: UiPalette.textPrimary
            font.pixelSize: 30; font.bold: true
            Layout.alignment: Qt.AlignHCenter
        }
        Label {
            text: "Counting, permutations and combinations"
            color: UiPalette.textMuted
            font.pixelSize: 15
            Layout.alignment: Qt.AlignHCenter
            Layout.bottomMargin: 8
        }

        GridLayout {
            columns: 4
            rowSpacing: 24
            columnSpacing: 24
            Layout.alignment: Qt.AlignHCenter

            EntryCard {
                glyph: "🔢"
                heading: "Counting Calculator"
                blurb: "Pick n and k and read off n!, the permutation count P(n,k), the combination count C(n,k), the multiset count and the Catalan number."
                onActivated: home.calculatorRequested()
            }
            EntryCard {
                glyph: "🔺"
                heading: "Pascal's Triangle"
                blurb: "See the binomial coefficients laid out row by row, with C(n,k) highlighted — the symmetry and Pascal's rule made visible."
                onActivated: home.pascalRequested()
            }
            EntryCard {
                glyph: "🔀"
                heading: "Permutations & Combinations"
                blurb: "List the actual arrangements of a small set: all orderings, k-permutations, k-subsets, or k-multisets — with the exact total."
                onActivated: home.enumeratorRequested()
            }
            EntryCard {
                glyph: "🔎"
                heading: "Ranking & Unranking"
                blurb: "Jump straight to the N-th permutation, combination or subset — the bijection with [0, count) computed directly, no enumeration."
                onActivated: home.rankingRequested()
            }
            EntryCard {
                glyph: "🎯"
                heading: "Combinatorial Search"
                blurb: "Find one example if it exists — a subset summing to a target, an n-queens placement, or a proper graph coloring — by backtracking."
                onActivated: home.searchRequested()
            }
            EntryCard {
                glyph: "🧩"
                heading: "Sudoku Solver"
                blurb: "Edit a 9×9 grid and solve it as an exact-cover problem (Algorithm X) — the big classic, solved instantly."
                onActivated: home.sudokuRequested()
            }
            EntryCard {
                glyph: "📚"
                heading: "Combinatorics Reference"
                blurb: "The formulas and when to use them — ordered vs unordered, with or without repetition — plus factorials and Catalan numbers."
                onActivated: home.knowledgeRequested()
            }
        }
    }
}
