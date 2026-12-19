pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Combinatorics Reference: a concise study page — the four basic counting rules (ordered vs
// unordered × with/without repetition), factorials, and Catalan numbers. Mirrors the
// cb.counting / cb.permutations / cb.combinations core.
Item {
    id: page
    signal homeRequested()

    component Entry: RowLayout {
        property string lhs: ""
        property string rhs: ""
        Layout.fillWidth: true
        spacing: 16
        Label {
            text: parent.lhs
            color: UiPalette.accent
            font.pixelSize: 15; font.bold: true
            font.family: "Consolas, 'Courier New', monospace"
            Layout.preferredWidth: 230
        }
        Label {
            text: parent.rhs
            color: UiPalette.textMuted
            font.pixelSize: 14
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
        }
    }

    component Section: ColumnLayout {
        property string title: ""
        property var rows: []
        Layout.fillWidth: true
        spacing: 10
        Label {
            text: parent.title
            color: UiPalette.textPrimary
            font.pixelSize: 18; font.bold: true
        }
        Repeater {
            model: parent.rows
            delegate: Entry {
                required property var modelData
                lhs: modelData[0]
                rhs: modelData[1]
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 12

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Button { text: "← Home"; onClicked: page.homeRequested() }
            Label {
                text: "Combinatorics Reference"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            contentWidth: availableWidth

            ColumnLayout {
                width: parent.width
                spacing: 22

                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    color: UiPalette.textMuted
                    font.pixelSize: 14
                    text: "Choosing k items from n comes in four flavours — does ORDER matter, and is "
                        + "REPETITION allowed? Each flavour has its own count."
                }

                Section {
                    title: "The four basic counts (choose k from n)"
                    rows: [
                        ["ordered, no repeat",   "P(n,k) = n! / (n−k)!  — k-permutations"],
                        ["unordered, no repeat", "C(n,k) = n! / (k!(n−k)!)  — k-combinations (\u201cn choose k\u201d)"],
                        ["ordered, repeat",      "n^k  — k-tuples (each of k slots is any of n)"],
                        ["unordered, repeat",    "C(n+k−1, k)  — k-multisets"]
                    ]
                }

                Section {
                    title: "Factorials & arrangements"
                    rows: [
                        ["n!",            "number of orderings of all n distinct items; 0! = 1"],
                        ["P(n,n) = n!",   "a permutation is a k-permutation with k = n"],
                        ["P(n,k) = k!·C(n,k)", "order the k-subset: choose, then arrange"]
                    ]
                }

                Section {
                    title: "Binomial identities (Pascal's triangle)"
                    rows: [
                        ["C(n,k) = C(n, n−k)",            "symmetry — mirror image across the triangle"],
                        ["C(n,k) = C(n−1,k−1)+C(n−1,k)",  "Pascal's rule — each cell sums the two above it"],
                        ["Σ_k C(n,k) = 2^n",              "all subsets of an n-set — a full triangle row sums to 2^n"]
                    ]
                }

                Section {
                    title: "Catalan numbers"
                    rows: [
                        ["Cat(n) = C(2n,n)/(n+1)", "1, 1, 2, 5, 14, 42, 132, …"],
                        ["counts",                 "balanced bracketings, full binary trees, lattice paths under the diagonal"]
                    ]
                }
                Item { Layout.fillHeight: true; Layout.preferredHeight: 1 }
            }
        }
    }
}
