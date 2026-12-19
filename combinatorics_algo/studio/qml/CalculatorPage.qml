pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Counting Calculator: pick n and k, read the counting formulas live from the cb.counting
// core. n, k are clamped to [0, maxN] by the controller so every value is exact.
Item {
    id: page
    required property var ctl
    signal homeRequested()

    // One result: a formula on the left, its value big on the right, with a one-line gloss.
    component ResultRow: Rectangle {
        id: rr
        property string formula: ""
        property string value: ""
        property string gloss: ""
        Layout.fillWidth: true
        implicitHeight: 64
        radius: 10
        color: UiPalette.panelBg
        border.color: UiPalette.panelBorder
        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 18; anchors.rightMargin: 18
            spacing: 16
            ColumnLayout {
                spacing: 2
                Layout.fillWidth: true
                Label {
                    text: rr.formula
                    color: UiPalette.textPrimary
                    font.pixelSize: 17; font.bold: true
                    font.family: "Consolas, 'Courier New', monospace"
                }
                Label {
                    text: rr.gloss
                    color: UiPalette.textMuted
                    font.pixelSize: 12
                }
            }
            Label {
                text: rr.value
                color: UiPalette.accent
                font.pixelSize: 22; font.bold: true
                font.family: "Consolas, 'Courier New', monospace"
                horizontalAlignment: Text.AlignRight
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 16

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Button { text: "← Home"; onClicked: page.homeRequested() }
            Label {
                text: "Counting Calculator"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
        }

        // n / k pickers
        RowLayout {
            Layout.fillWidth: true
            spacing: 24
            RowLayout {
                spacing: 8
                Label { text: "n ="; color: UiPalette.textPrimary; font.pixelSize: 16; font.bold: true }
                SpinBox {
                    from: 0; to: page.ctl.maxN; value: page.ctl.n
                    onValueModified: page.ctl.n = value
                }
            }
            RowLayout {
                spacing: 8
                Label { text: "k ="; color: UiPalette.textPrimary; font.pixelSize: 16; font.bold: true }
                SpinBox {
                    from: 0; to: page.ctl.n; value: page.ctl.k
                    onValueModified: page.ctl.k = value
                }
            }
            Label {
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignRight
                text: "choosing k = " + page.ctl.k + " of n = " + page.ctl.n
                color: UiPalette.textMuted
                font.pixelSize: 13
            }
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            contentWidth: availableWidth

            ColumnLayout {
                width: parent.width
                spacing: 12

                Label {
                    text: "Basic counts"
                    color: UiPalette.textMuted
                    font.pixelSize: 13; font.bold: true
                    Layout.topMargin: 2
                }
                ResultRow {
                    formula: "n!  =  " + page.ctl.n + "!"
                    gloss: "orderings of all n items (factorial)"
                    value: page.ctl.factorialText
                }
                ResultRow {
                    formula: "P(n,k)  =  n! / (n−k)!"
                    gloss: "ordered arrangements of k of the n items"
                    value: page.ctl.permutationsText
                }
                ResultRow {
                    formula: "C(n,k)  =  n! / (k!(n−k)!)"
                    gloss: "unordered k-subsets — \u201cn choose k\u201d"
                    value: page.ctl.combinationsText
                }
                ResultRow {
                    formula: "C(n+k−1, k)"
                    gloss: "k-multisets — unordered, repetition allowed"
                    value: page.ctl.multisetText
                }
                ResultRow {
                    formula: "Catalan(n)  =  C(2n,n)/(n+1)"
                    gloss: "e.g. balanced bracketings, binary trees"
                    value: page.ctl.catalanText
                }

                Label {
                    text: "Partitions, Stirling & Bell"
                    color: UiPalette.textMuted
                    font.pixelSize: 13; font.bold: true
                    Layout.topMargin: 8
                }
                ResultRow {
                    formula: "p(n)"
                    gloss: "integer partitions of n — unordered sums of positive parts"
                    value: page.ctl.partitionCountText
                }
                ResultRow {
                    formula: "p(n, k)"
                    gloss: "integer partitions of n into exactly k parts"
                    value: page.ctl.partitionsIntoText
                }
                ResultRow {
                    formula: "B(n)"
                    gloss: "Bell number — all set partitions of an n-element set"
                    value: page.ctl.bellText
                }
                ResultRow {
                    formula: "S(n,k)  — Stirling 2nd"
                    gloss: "set partitions of n into k nonempty blocks"
                    value: page.ctl.stirling2Text
                }
                ResultRow {
                    formula: "c(n,k)  — Stirling 1st"
                    gloss: "permutations of n with exactly k cycles"
                    value: page.ctl.stirling1Text
                }
            }
        }
    }
}
