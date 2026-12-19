pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Tree studio landing page: logo + name over four entry cards routing to the BST/AVL
// visualizer, the Heap, Range queries, and the Reference. TreeRoot wires the signals to
// its page navigation.
Item {
    id: home

    property string studioName: "Tree"

    signal treeRequested()
    signal heapRequested()
    signal rangeRequested()
    signal trieRequested()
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
            source: "qrc:/qt/qml/TreeStudio/tr_logo.svg"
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
            text: "Search trees, heaps and range structures"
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
                glyph: "🌳"
                heading: "BST / AVL"
                blurb: "Insert and erase values and watch the tree take shape. Flip between a plain BST and a self-balancing AVL to see rotations keep it shallow."
                onActivated: home.treeRequested()
            }
            EntryCard {
                glyph: "⛰️"
                heading: "Binary Heap"
                blurb: "Push and pop on a max-heap and see both its level-order array and the implicit binary tree that the array encodes."
                onActivated: home.heapRequested()
            }
            EntryCard {
                glyph: "📊"
                heading: "Range Queries"
                blurb: "Edit an array and read prefix sums, a range sum (Fenwick tree) and a range minimum (segment tree) over any window you pick."
                onActivated: home.rangeRequested()
            }
            EntryCard {
                glyph: "🔤"
                heading: "Trie"
                blurb: "Insert words and watch the prefix tree grow — shared prefixes merge into one path. Test whole-word and prefix membership live."
                onActivated: home.trieRequested()
            }
            EntryCard {
                glyph: "📚"
                heading: "Tree Reference"
                blurb: "The ideas behind the structures — BST order, AVL balancing, the heap property, and how Fenwick and segment trees answer range queries."
                onActivated: home.knowledgeRequested()
            }
        }
    }
}
