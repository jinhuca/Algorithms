pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Linear Algebra: edit a square system A·x = b and solve it by Gaussian elimination with
// partial pivoting (nu.gaussian), shown with the determinant and a singular-matrix flag.
Item {
    id: page
    required property var ctl
    signal homeRequested()

    component NumCell: TextField {
        id: field
        Layout.preferredWidth: 70
        horizontalAlignment: TextInput.AlignHCenter
        font.family: "Consolas, 'Courier New', monospace"
        font.pixelSize: 15
        selectByMouse: true
        validator: DoubleValidator {}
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
                text: "Linear Algebra — solve A·x = b"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
            RowLayout {
                spacing: 8
                Label { text: "size"; color: UiPalette.textPrimary; font.pixelSize: 14; font.bold: true }
                ComboBox {
                    Layout.preferredWidth: 90
                    model: ["2 × 2", "3 × 3", "4 × 4"]
                    currentIndex: page.ctl.laSize - 2
                    onActivated: page.ctl.laSize = currentIndex + 2
                }
            }
        }

        // A · x = b editor
        RowLayout {
            Layout.alignment: Qt.AlignHCenter
            spacing: 16

            Label { text: "A"; color: UiPalette.textMuted; font.pixelSize: 16; font.bold: true }
            GridLayout {
                columns: page.ctl.laSize
                rowSpacing: 8
                columnSpacing: 8
                Repeater {
                    model: page.ctl.laMatrix
                    delegate: NumCell {
                        required property var modelData
                        required property int index
                        readonly property int row: Math.floor(index / page.ctl.laSize)
                        readonly property int col: index % page.ctl.laSize
                        text: Number(modelData).toString()
                        onEditingFinished: page.ctl.setMatrixCell(row, col, parseFloat(text))
                    }
                }
            }

            Label { text: "·  x  ="; color: UiPalette.textMuted; font.pixelSize: 16; font.bold: true }

            ColumnLayout {
                spacing: 8
                Repeater {
                    model: page.ctl.laVector
                    delegate: NumCell {
                        required property var modelData
                        required property int index
                        text: Number(modelData).toString()
                        onEditingFinished: page.ctl.setVectorCell(index, parseFloat(text))
                    }
                }
            }
        }

        // Solution
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 72
            radius: 10
            color: page.ctl.laSolvable ? UiPalette.successSurface : UiPalette.errorSurface
            border.color: page.ctl.laSolvable ? UiPalette.successBorder : UiPalette.errorBorder
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 14
                spacing: 2
                Label {
                    text: "solution"
                    color: UiPalette.textMuted
                    font.pixelSize: 12
                }
                Label {
                    Layout.fillWidth: true
                    text: page.ctl.laSolutionText
                    color: UiPalette.textPrimary
                    font.pixelSize: 20; font.bold: true
                    font.family: "Consolas, 'Courier New', monospace"
                    wrapMode: Text.WrapAnywhere
                }
            }
        }

        // Determinant
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 60
            radius: 10
            color: UiPalette.panelBg
            border.color: UiPalette.panelBorder
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 16; anchors.rightMargin: 16
                spacing: 12
                Label {
                    text: "det(A)"
                    color: UiPalette.textMuted
                    font.pixelSize: 14; font.bold: true
                }
                Label {
                    Layout.fillWidth: true
                    text: page.ctl.laDeterminantText
                    color: UiPalette.accent
                    font.pixelSize: 20; font.bold: true
                    font.family: "Consolas, 'Courier New', monospace"
                    horizontalAlignment: Text.AlignRight
                }
            }
        }

        Item { Layout.fillHeight: true }

        Label {
            Layout.fillWidth: true
            text: "Gaussian elimination with partial pivoting: O(n³). A unique solution exists exactly " +
                  "when det(A) ≠ 0 — otherwise the system is singular (no solution, or infinitely many)."
            color: UiPalette.textMuted
            font.pixelSize: 12
            wrapMode: Text.WordWrap
        }
    }
}
