pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Range queries: edit a small array and read prefix sums, a range sum (Fenwick tree) and a
// range minimum (segment tree) over the window [l, r] you choose.
Item {
    id: page
    required property var ctl
    signal homeRequested()

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 16

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Button { text: "← Home"; onClicked: page.homeRequested() }
            Label {
                text: "Range Queries"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
        }

        // The array — each cell editable.
        Label {
            text: "array — edit any value"
            color: UiPalette.textMuted
            font.pixelSize: 13; font.bold: true
        }
        Flow {
            Layout.fillWidth: true
            spacing: 8
            Repeater {
                model: page.ctl.rangeArray
                delegate: Rectangle {
                    id: cell
                    required property int index
                    required property var modelData
                    readonly property bool inRange: cell.index >= page.ctl.rangeL && cell.index <= page.ctl.rangeR
                    implicitWidth: 64
                    implicitHeight: 76
                    radius: 8
                    color: inRange ? UiPalette.successSurface : UiPalette.panelBg
                    border.width: inRange ? 2 : 1
                    border.color: inRange ? UiPalette.successBorder : UiPalette.panelBorder
                    ColumnLayout {
                        anchors.centerIn: parent
                        spacing: 2
                        Label {
                            text: "i=" + cell.index
                            color: UiPalette.textMuted
                            font.pixelSize: 10
                            Layout.alignment: Qt.AlignHCenter
                        }
                        SpinBox {
                            from: 0; to: 99
                            value: cell.modelData
                            Layout.preferredWidth: 58
                            onValueModified: page.ctl.setCell(cell.index, value)
                        }
                    }
                }
            }
        }

        // Window pickers + results
        RowLayout {
            Layout.fillWidth: true
            spacing: 24
            RowLayout {
                spacing: 8
                Label { text: "l ="; color: UiPalette.textPrimary; font.pixelSize: 15; font.bold: true }
                SpinBox {
                    from: 0; to: page.ctl.rangeN - 1
                    value: page.ctl.rangeL
                    onValueModified: page.ctl.rangeL = value
                }
                Label { text: "r ="; color: UiPalette.textPrimary; font.pixelSize: 15; font.bold: true }
                SpinBox {
                    from: 0; to: page.ctl.rangeN - 1
                    value: page.ctl.rangeR
                    onValueModified: page.ctl.rangeR = value
                }
            }
            Item { Layout.fillWidth: true }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 16
            Rectangle {
                Layout.fillWidth: true
                implicitHeight: 76
                radius: 10
                color: UiPalette.panelBg
                border.color: UiPalette.panelBorder
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 14
                    spacing: 2
                    Label {
                        text: "range sum  [" + page.ctl.rangeL + ", " + page.ctl.rangeR + "]"
                        color: UiPalette.textMuted
                        font.pixelSize: 12
                    }
                    Label {
                        text: page.ctl.rangeSumText
                        color: UiPalette.accent
                        font.pixelSize: 26; font.bold: true
                        font.family: "Consolas, 'Courier New', monospace"
                    }
                    Label {
                        text: "Fenwick (binary indexed) tree"
                        color: UiPalette.textMuted
                        font.pixelSize: 11
                    }
                }
            }
            Rectangle {
                Layout.fillWidth: true
                implicitHeight: 76
                radius: 10
                color: UiPalette.panelBg
                border.color: UiPalette.panelBorder
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 14
                    spacing: 2
                    Label {
                        text: "range min  [" + page.ctl.rangeL + ", " + page.ctl.rangeR + "]"
                        color: UiPalette.textMuted
                        font.pixelSize: 12
                    }
                    Label {
                        text: page.ctl.rangeMinText
                        color: UiPalette.accent
                        font.pixelSize: 26; font.bold: true
                        font.family: "Consolas, 'Courier New', monospace"
                    }
                    Label {
                        text: "segment tree (min combine)"
                        color: UiPalette.textMuted
                        font.pixelSize: 11
                    }
                }
            }
        }

        // Prefix sums strip
        Label {
            text: "prefix sums  (sum of [0, i])"
            color: UiPalette.textMuted
            font.pixelSize: 13; font.bold: true
        }
        Flow {
            Layout.fillWidth: true
            spacing: 6
            Repeater {
                model: page.ctl.rangePrefix
                delegate: Rectangle {
                    id: pcell
                    required property int index
                    required property var modelData
                    implicitWidth: 52
                    implicitHeight: 40
                    radius: 6
                    color: UiPalette.panelBg
                    border.color: UiPalette.panelBorder
                    Label {
                        anchors.centerIn: parent
                        text: String(pcell.modelData)
                        color: UiPalette.textPrimary
                        font.pixelSize: 14; font.bold: true
                        font.family: "Consolas, 'Courier New', monospace"
                    }
                }
            }
        }

        Item { Layout.fillHeight: true }
    }
}
