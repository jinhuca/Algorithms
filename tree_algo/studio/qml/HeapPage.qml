pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Binary heap: push and pop on a max-heap and see both its level-order array and the implicit
// binary tree that the array encodes (children of index i live at 2i+1 and 2i+2).
Item {
    id: page
    required property var ctl
    signal homeRequested()

    function submit() {
        const v = parseInt(valueField.text);
        if (!isNaN(v)) page.ctl.heapPush(v);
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
                text: "Binary Heap (max-heap)"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
            Label {
                text: "top = " + page.ctl.heapTopText
                color: UiPalette.accent
                font.pixelSize: 16; font.bold: true
                font.family: "Consolas, 'Courier New', monospace"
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
            Button { text: "Push"; onClicked: page.submit() }
            Button { text: "Pop max"; onClicked: page.ctl.heapPop() }
            Item { Layout.preferredWidth: 8 }
            Button { text: "Random"; onClicked: page.ctl.heapRandom() }
            Button { text: "Clear"; onClicked: page.ctl.heapClear() }
            Item { Layout.fillWidth: true }
        }

        // Implicit tree
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 10
            color: UiPalette.canvasBg
            border.color: UiPalette.panelBorder

            Canvas {
                id: heapCanvas
                anchors.fill: parent
                anchors.margins: 16

                readonly property var arr: page.ctl.heapArray
                onArrChanged: requestPaint()
                onWidthChanged: requestPaint()
                onHeightChanged: requestPaint()

                onPaint: {
                    const ctx = getContext("2d");
                    ctx.reset();
                    const W = width, H = height;
                    const a = heapCanvas.arr;
                    if (!a || a.length === 0) {
                        ctx.fillStyle = UiPalette.textMuted;
                        ctx.font = "15px 'Segoe UI'";
                        ctx.textAlign = "center";
                        ctx.fillText("empty heap — push a value", W / 2, H / 2);
                        return;
                    }
                    const n = a.length;
                    const levels = Math.floor(Math.log2(n)) + 1;
                    const R = Math.min(22, Math.max(12, H / (levels * 3)));
                    function depthOf(i) { return Math.floor(Math.log2(i + 1)); }
                    function xOf(i) {
                        const d = depthOf(i);
                        const slot = i - (Math.pow(2, d) - 1);   // position within the level
                        return (slot + 0.5) / Math.pow(2, d) * W; // spread across the level's full width
                    }
                    function yOf(i) { return levels === 1 ? H / 2 : (depthOf(i) + 0.5) / levels * H; }

                    // Edges to parent (i-1)/2.
                    ctx.strokeStyle = UiPalette.panelBorder;
                    ctx.lineWidth = 2;
                    for (let i = 1; i < n; ++i) {
                        const p = Math.floor((i - 1) / 2);
                        ctx.beginPath();
                        ctx.moveTo(xOf(i), yOf(i));
                        ctx.lineTo(xOf(p), yOf(p));
                        ctx.stroke();
                    }
                    // Nodes — the root (max) stands out.
                    ctx.font = "bold 14px 'Consolas','Courier New',monospace";
                    ctx.textAlign = "center";
                    ctx.textBaseline = "middle";
                    for (let i = 0; i < n; ++i) {
                        const x = xOf(i), y = yOf(i);
                        ctx.beginPath();
                        ctx.arc(x, y, R, 0, 2 * Math.PI);
                        ctx.fillStyle = (i === 0) ? UiPalette.success : UiPalette.accent;
                        ctx.fill();
                        ctx.lineWidth = 1.5;
                        ctx.strokeStyle = UiPalette.panelBg;
                        ctx.stroke();
                        ctx.fillStyle = "#ffffff";
                        ctx.fillText(String(a[i]), x, y);
                    }
                }
            }
        }

        // Level-order array
        Label {
            text: "level-order array (index i → children 2i+1, 2i+2)"
            color: UiPalette.textMuted
            font.pixelSize: 13; font.bold: true
        }
        Flow {
            Layout.fillWidth: true
            spacing: 6
            Repeater {
                model: page.ctl.heapArray
                delegate: Rectangle {
                    id: cell
                    required property int index
                    required property var modelData
                    implicitWidth: 44
                    implicitHeight: 44
                    radius: 6
                    color: index === 0 ? UiPalette.successSurface : UiPalette.panelBg
                    border.color: index === 0 ? UiPalette.successBorder : UiPalette.panelBorder
                    ColumnLayout {
                        anchors.centerIn: parent
                        spacing: 0
                        Label {
                            text: String(cell.modelData)
                            color: UiPalette.textPrimary
                            font.pixelSize: 15; font.bold: true
                            font.family: "Consolas, 'Courier New', monospace"
                            Layout.alignment: Qt.AlignHCenter
                        }
                        Label {
                            text: String(cell.index)
                            color: UiPalette.textMuted
                            font.pixelSize: 9
                            Layout.alignment: Qt.AlignHCenter
                        }
                    }
                }
            }
        }
    }
}
