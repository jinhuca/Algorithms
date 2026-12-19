pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Sudoku solver: edit a 9×9 grid of clues and solve it as an exact-cover problem (Algorithm X,
// cb.search.exact_cover). Clues show bold; solver-filled cells show in the accent color.
Item {
    id: page
    required property var ctl
    signal homeRequested()

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 14

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Button { text: "← Home"; onClicked: page.homeRequested() }
            Label {
                text: "Sudoku Solver"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
            Button { text: "Solve"; highlighted: true; onClicked: page.ctl.sudokuSolve() }
            Button { text: "Clear"; onClicked: page.ctl.sudokuClear() }
            Button { text: "Example"; onClicked: page.ctl.sudokuExample() }
        }

        Label {
            Layout.fillWidth: true
            visible: page.ctl.sudokuStatus.length > 0
            text: page.ctl.sudokuStatus
            color: page.ctl.sudokuSolved ? UiPalette.success : UiPalette.error
            font.pixelSize: 14; font.bold: true
        }

        // the board
        Item {
            id: boardArea
            Layout.fillWidth: true
            Layout.fillHeight: true
            readonly property int cell: Math.max(24, Math.floor(Math.min(width, height) / 9))

            Item {
                id: board
                width: boardArea.cell * 9
                height: boardArea.cell * 9
                anchors.centerIn: parent

                Grid {
                    anchors.fill: parent
                    columns: 9
                    Repeater {
                        model: 81
                        delegate: Rectangle {
                            id: cellBox
                            required property int index
                            readonly property int val: page.ctl.sudokuCells[index]
                            readonly property bool given: page.ctl.sudokuGiven[index]
                            width: boardArea.cell; height: boardArea.cell
                            color: cellBox.given ? UiPalette.panelBg : UiPalette.canvasBg
                            border.color: UiPalette.panelBorder
                            border.width: 1
                            TextInput {
                                anchors.fill: parent
                                text: cellBox.val > 0 ? String(cellBox.val) : ""
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                                font.pixelSize: Math.floor(boardArea.cell * 0.5)
                                font.bold: cellBox.given
                                color: cellBox.given ? UiPalette.textPrimary
                                     : (page.ctl.sudokuSolved ? UiPalette.accent : UiPalette.textPrimary)
                                maximumLength: 1
                                inputMethodHints: Qt.ImhDigitsOnly
                                validator: IntValidator { bottom: 1; top: 9 }
                                clip: true
                                onTextEdited: page.ctl.sudokuSetCell(cellBox.index, text.length ? parseInt(text) : 0)
                            }
                        }
                    }
                }

                // heavy 3×3 separators + outer frame (painted over the thin cell grid)
                Repeater {
                    model: [3, 6]
                    delegate: Rectangle {
                        required property int modelData
                        x: boardArea.cell * modelData - 1; y: 0
                        width: 2; height: board.height
                        color: UiPalette.textMuted
                    }
                }
                Repeater {
                    model: [3, 6]
                    delegate: Rectangle {
                        required property int modelData
                        y: boardArea.cell * modelData - 1; x: 0
                        height: 2; width: board.width
                        color: UiPalette.textMuted
                    }
                }
                Rectangle {
                    anchors.fill: parent
                    color: "transparent"
                    border.color: UiPalette.textMuted
                    border.width: 2
                }
            }
        }

        Label {
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            text: "Type 1–9 in a cell (blank to clear), then Solve. Bold = your clues, accent = solved."
            color: UiPalette.textMuted
            font.pixelSize: 12
        }
    }
}
