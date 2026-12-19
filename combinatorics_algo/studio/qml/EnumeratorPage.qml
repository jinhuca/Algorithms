pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Permutations & Combinations enumerator: lists the actual arrangements of {1..setSize} for
// the chosen mode, straight from the cb.permutations / cb.combinations generators. The exact
// total always comes from the counting formulas; the list itself is capped for large inputs.
Item {
    id: page
    required property var ctl
    signal homeRequested()

    readonly property bool usesK: ctl.mode !== 0   // "all permutations" ignores k

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 16

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Button { text: "← Home"; onClicked: page.homeRequested() }
            Label {
                text: "Permutations & Combinations"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
        }

        // controls
        RowLayout {
            Layout.fillWidth: true
            spacing: 20
            RowLayout {
                spacing: 8
                Label { text: "set {1.."; color: UiPalette.textPrimary; font.pixelSize: 15 }
                SpinBox {
                    from: 1; to: page.ctl.maxSetSize; value: page.ctl.setSize
                    onValueModified: page.ctl.setSize = value
                }
                Label { text: "}"; color: UiPalette.textPrimary; font.pixelSize: 15 }
            }
            RowLayout {
                spacing: 8
                enabled: page.usesK
                opacity: enabled ? 1 : 0.4
                Label { text: "k ="; color: UiPalette.textPrimary; font.pixelSize: 15 }
                SpinBox {
                    from: 0; to: page.ctl.mode === 3 ? 12 : page.ctl.setSize
                    value: page.ctl.chooseK
                    onValueModified: page.ctl.chooseK = value
                }
            }
            ComboBox {
                Layout.preferredWidth: 280
                model: ["All permutations (n!)",
                        "k-permutations  P(n,k)",
                        "k-combinations  C(n,k)",
                        "k-combinations with repetition"]
                currentIndex: page.ctl.mode
                onActivated: page.ctl.mode = currentIndex
            }
            Item { Layout.fillWidth: true }
        }

        // count summary
        RowLayout {
            Layout.fillWidth: true
            spacing: 10
            Label {
                text: page.ctl.arrangementCountText + " total"
                color: UiPalette.accent
                font.pixelSize: 16; font.bold: true
                font.family: "Consolas, 'Courier New', monospace"
            }
            Label {
                visible: page.ctl.truncated
                text: "— showing the first " + page.ctl.shownCount
                color: UiPalette.textMuted
                font.pixelSize: 13
            }
            Item { Layout.fillWidth: true }
        }

        // the arrangements
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 10
            color: UiPalette.canvasBg
            border.color: UiPalette.panelBorder

            ListView {
                id: list
                anchors.fill: parent
                anchors.margins: 10
                clip: true
                model: page.ctl.arrangements
                spacing: 2
                ScrollBar.vertical: ScrollBar {}
                delegate: Rectangle {
                    required property int index
                    required property var modelData
                    width: ListView.view.width
                    height: 26
                    radius: 5
                    color: index % 2 === 0 ? "transparent" : UiPalette.panelBg
                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 10; anchors.rightMargin: 10
                        spacing: 12
                        Label {
                            text: "#" + (index + 1)
                            color: UiPalette.textMuted
                            font.pixelSize: 12
                            font.family: "Consolas, 'Courier New', monospace"
                            Layout.preferredWidth: 56
                        }
                        Label {
                            text: modelData
                            color: UiPalette.textPrimary
                            font.pixelSize: 14
                            font.family: "Consolas, 'Courier New', monospace"
                            Layout.fillWidth: true
                        }
                    }
                }
            }
        }
    }
}
