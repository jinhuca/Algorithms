pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Tree Reference: the ideas behind the structures — BST order, AVL balancing, the heap
// property, and how Fenwick and segment trees answer range queries.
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
                text: "Tree Reference"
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
                    text: "Four tree structures, each tuned for a different job — ordered lookup, "
                        + "priority access, and range aggregation."
                }

                Section {
                    title: "Binary search tree (BST)"
                    rows: [
                        ["invariant",  "left subtree < node < right subtree — so an in-order walk yields sorted order"],
                        ["operations", "search / insert / erase follow one root-to-leaf path"],
                        ["cost",       "O(h); h is O(log n) only if inserts stay balanced — adversarial order degrades to O(n)"]
                    ]
                }

                Section {
                    title: "AVL tree (self-balancing BST)"
                    rows: [
                        ["invariant",  "every node's subtree heights differ by at most 1"],
                        ["rotations",  "after each insert/erase, single or double rotations restore balance"],
                        ["cost",       "height stays ≤ 1.44·log₂n, so all operations are a guaranteed O(log n)"]
                    ]
                }

                Section {
                    title: "Binary heap"
                    rows: [
                        ["property",   "every parent ≥ its children (max-heap) — the max sits at the root"],
                        ["storage",    "a plain array; node i's children are 2i+1 and 2i+2, no pointers"],
                        ["cost",       "push sifts up, pop sifts down — both O(log n); peek top is O(1)"]
                    ]
                }

                Section {
                    title: "Range structures"
                    rows: [
                        ["Fenwick tree",  "prefix & range SUMS with point updates, in O(log n); very compact"],
                        ["segment tree",  "any associative combine (sum, min, max, gcd, …) over a range, in O(log n)"],
                        ["trade-off",     "Fenwick is smaller and faster for sums; the segment tree is more general"]
                    ]
                }

                Section {
                    title: "Trie (prefix tree)"
                    rows: [
                        ["idea",      "one node per prefix; a word's characters spell a root-to-node path, shared prefixes merge"],
                        ["queries",   "whole-word (ends-here flag) and prefix (path exists) membership in O(length)"],
                        ["use",       "autocomplete, dictionaries, longest-prefix matching — independent of how many words are stored"]
                    ]
                }
                Item { Layout.fillHeight: true; Layout.preferredHeight: 1 }
            }
        }
    }
}
