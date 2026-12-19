pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// BST / AVL visualizer: insert and erase values into a plain BST or a self-balancing AVL and
// see the tree drawn (x by in-order rank, y by depth) with its in-order sequence and height.
Item {
    id: page
    required property var ctl
    signal homeRequested()

    function submit() {
        const v = parseInt(valueField.text);
        if (!isNaN(v)) page.ctl.insertValue(v);
        valueField.clear();
        valueField.forceActiveFocus();
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 14

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Button { text: "← Home"; onClicked: page.homeRequested() }
            Label {
                text: "Binary Search Tree / AVL"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
            // BST vs AVL toggle.
            RowLayout {
                spacing: 8
                Label { text: "BST"; color: page.ctl.useAvl ? UiPalette.textMuted : UiPalette.textPrimary; font.pixelSize: 14; font.bold: true }
                Switch {
                    checked: page.ctl.useAvl
                    onToggled: page.ctl.useAvl = checked
                }
                Label { text: "AVL"; color: page.ctl.useAvl ? UiPalette.textPrimary : UiPalette.textMuted; font.pixelSize: 14; font.bold: true }
            }
        }

        // Controls
        RowLayout {
            Layout.fillWidth: true
            spacing: 10
            TextField {
                id: valueField
                Layout.preferredWidth: 120
                placeholderText: "value"
                inputMethodHints: Qt.ImhDigitsOnly
                validator: IntValidator { bottom: 0; top: 999 }
                selectByMouse: true
                onAccepted: page.submit()
            }
            Button { text: "Insert"; onClicked: page.submit() }
            Button {
                text: "Erase"
                onClicked: {
                    const v = parseInt(valueField.text);
                    if (!isNaN(v)) page.ctl.eraseValue(v);
                    valueField.clear();
                }
            }
            Item { Layout.preferredWidth: 8 }
            Button { text: "Random"; onClicked: page.ctl.randomTree() }
            Button { text: "Clear"; onClicked: page.ctl.clearTree() }
            Item { Layout.fillWidth: true }
            Label {
                text: (page.ctl.useAvl ? "AVL" : "BST") + " · nodes " + page.ctl.treeSpan +
                      " · height " + page.ctl.treeHeight
                color: UiPalette.textMuted
                font.pixelSize: 14
            }
        }

        // Tree canvas
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 10
            color: UiPalette.canvasBg
            border.color: UiPalette.panelBorder

            Canvas {
                id: treeCanvas
                anchors.fill: parent
                anchors.margins: 16

                readonly property var nodes: page.ctl.treeNodes
                readonly property int span: page.ctl.treeSpan
                readonly property int maxDepth: page.ctl.treeMaxDepth
                onNodesChanged: requestPaint()
                onWidthChanged: requestPaint()
                onHeightChanged: requestPaint()

                onPaint: {
                    const ctx = getContext("2d");
                    ctx.reset();
                    const W = width, H = height;
                    const nodes = treeCanvas.nodes;
                    if (!nodes || nodes.length === 0) {
                        ctx.fillStyle = UiPalette.textMuted;
                        ctx.font = "15px 'Segoe UI'";
                        ctx.textAlign = "center";
                        ctx.fillText("empty tree — insert a value", W / 2, H / 2);
                        return;
                    }
                    const span = Math.max(1, treeCanvas.span);
                    const levels = treeCanvas.maxDepth + 1;
                    const R = Math.min(22, Math.max(12, W / (span * 2.4)));
                    function xOf(index) { return (index + 0.5) / span * W; }
                    function yOf(depth) { return levels === 1 ? H / 2 : (depth + 0.5) / levels * H; }

                    // Edges first (so nodes sit on top). parent is the in-order rank of the parent.
                    ctx.strokeStyle = UiPalette.panelBorder;
                    ctx.lineWidth = 2;
                    for (let i = 0; i < nodes.length; ++i) {
                        const n = nodes[i];
                        if (n.parent >= 0) {
                            ctx.beginPath();
                            ctx.moveTo(xOf(n.index), yOf(n.depth));
                            ctx.lineTo(xOf(n.parent), yOf(n.depth - 1));
                            ctx.stroke();
                        }
                    }
                    // Nodes.
                    ctx.font = "bold 14px 'Consolas','Courier New',monospace";
                    ctx.textAlign = "center";
                    ctx.textBaseline = "middle";
                    for (let i = 0; i < nodes.length; ++i) {
                        const n = nodes[i];
                        const x = xOf(n.index), y = yOf(n.depth);
                        ctx.beginPath();
                        ctx.arc(x, y, R, 0, 2 * Math.PI);
                        ctx.fillStyle = UiPalette.accent;
                        ctx.fill();
                        ctx.lineWidth = 1.5;
                        ctx.strokeStyle = UiPalette.panelBg;
                        ctx.stroke();
                        ctx.fillStyle = "#ffffff";
                        ctx.fillText(String(n.value), x, y);
                    }
                }
            }
        }

        // In-order readout
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 52
            radius: 10
            color: UiPalette.panelBg
            border.color: UiPalette.panelBorder
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 16; anchors.rightMargin: 16
                spacing: 12
                Label { text: "in-order"; color: UiPalette.textMuted; font.pixelSize: 13; font.bold: true }
                Label {
                    Layout.fillWidth: true
                    text: page.ctl.treeInorderText.length > 0 ? page.ctl.treeInorderText : "—"
                    color: UiPalette.textPrimary
                    font.pixelSize: 15
                    font.family: "Consolas, 'Courier New', monospace"
                    elide: Text.ElideRight
                }
            }
        }
    }
}
