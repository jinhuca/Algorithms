pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Pascal's Triangle: binomial coefficients C(r,c) for rows 0..n, with the C(n,k) cell
// highlighted. Shares n and k with the Counting Calculator through the controller.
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
                text: "Pascal's Triangle"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 24
            RowLayout {
                spacing: 8
                Label { text: "rows n ="; color: UiPalette.textPrimary; font.pixelSize: 16; font.bold: true }
                SpinBox {
                    from: 0; to: page.ctl.maxN; value: page.ctl.n
                    onValueModified: page.ctl.n = value
                }
            }
            RowLayout {
                spacing: 8
                Label { text: "highlight k ="; color: UiPalette.textPrimary; font.pixelSize: 16; font.bold: true }
                SpinBox {
                    from: 0; to: page.ctl.n; value: page.ctl.k
                    onValueModified: page.ctl.k = value
                }
            }
            Label {
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignRight
                text: "C(" + page.ctl.n + "," + page.ctl.k + ") = " + page.ctl.combinationsText
                color: UiPalette.accent
                font.pixelSize: 15; font.bold: true
                font.family: "Consolas, 'Courier New', monospace"
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 10
            color: UiPalette.canvasBg
            border.color: UiPalette.panelBorder

            ScrollView {
                anchors.fill: parent
                anchors.margins: 10
                clip: true
                contentWidth: availableWidth

                Column {
                    width: parent.width
                    spacing: 5

                    Repeater {
                        model: page.ctl.pascalRows
                        delegate: Row {
                            id: triRow
                            required property int index
                            required property var modelData
                            anchors.horizontalCenter: parent.horizontalCenter
                            spacing: 5

                            Repeater {
                                model: triRow.modelData
                                delegate: Rectangle {
                                    id: cell
                                    required property int index
                                    required property var modelData
                                    readonly property bool hot: triRow.index === page.ctl.n && index === page.ctl.k
                                    width: 48; height: 32; radius: 6
                                    color: hot ? UiPalette.accent : UiPalette.panelBg
                                    border.width: hot ? 2 : 1
                                    border.color: hot ? UiPalette.accent : UiPalette.panelBorder
                                    Label {
                                        anchors.centerIn: parent
                                        text: cell.modelData
                                        color: cell.hot ? "#ffffff" : UiPalette.textPrimary
                                        font.pixelSize: 12
                                        font.family: "Consolas, 'Courier New', monospace"
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
