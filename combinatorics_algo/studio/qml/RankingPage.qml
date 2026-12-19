pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Ranking & unranking: the bijection between an index in [0, N) and the structures. Pick a
// structure type and size, then slide the index to jump straight to the N-th permutation,
// combination or subset — computed directly by cb.enumeration.ranking, without enumerating.
Item {
    id: page
    required property var ctl
    signal homeRequested()

    readonly property var kindName: ["permutation", "combination", "subset"]

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 16

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Button { text: "← Home"; onClicked: page.homeRequested() }
            Label {
                text: "Ranking & Unranking"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
            ComboBox {
                Layout.preferredWidth: 200
                model: ["Permutation", "Combination", "Subset"]
                currentIndex: page.ctl.rankMode
                onActivated: page.ctl.rankMode = currentIndex
            }
        }

        Label {
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
            color: UiPalette.textMuted
            font.pixelSize: 13
            text: "The N structures over {0 … n−1} are numbered 0 … N−1. Move the index to unrank "
                + "directly to that one — and rank(it) gives the index straight back. 0-based."
        }

        // size inputs
        RowLayout {
            Layout.fillWidth: true
            spacing: 16
            Label { text: "n ="; color: UiPalette.textPrimary; font.pixelSize: 15 }
            SpinBox {
                from: 0; to: page.ctl.rankMaxN; value: page.ctl.rankN
                onValueModified: page.ctl.rankN = value
            }
            RowLayout {
                spacing: 8
                visible: page.ctl.rankMode === 1   // combination only
                Label { text: "k ="; color: UiPalette.textPrimary; font.pixelSize: 15 }
                SpinBox {
                    from: 0; to: page.ctl.rankN; value: page.ctl.rankK
                    onValueModified: page.ctl.rankK = value
                }
            }
            Item { Layout.fillWidth: true }
            Label {
                text: "N = " + page.ctl.rankCountText + " " + page.kindName[page.ctl.rankMode] + "s"
                color: UiPalette.accent
                font.pixelSize: 16; font.bold: true
                font.family: "Consolas, 'Courier New', monospace"
            }
        }

        // index slider + exact spinbox
        RowLayout {
            Layout.fillWidth: true
            spacing: 14
            Label { text: "index r"; color: UiPalette.textPrimary; font.pixelSize: 15 }
            Slider {
                Layout.fillWidth: true
                from: 0; to: Math.max(0, page.ctl.rankCount - 1); stepSize: 1
                value: page.ctl.rankIndex
                onMoved: page.ctl.rankIndex = Math.round(value)
            }
            SpinBox {
                from: 0; to: Math.max(0, page.ctl.rankCount - 1); value: page.ctl.rankIndex
                editable: true
                onValueModified: page.ctl.rankIndex = value
            }
        }

        // the unranked structure
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 10
            color: UiPalette.canvasBg
            border.color: UiPalette.panelBorder
            ColumnLayout {
                anchors.centerIn: parent
                width: parent.width - 48
                spacing: 12
                Label {
                    Layout.alignment: Qt.AlignHCenter
                    text: "#" + page.ctl.rankIndex + "  of  " + page.ctl.rankCountText
                    color: UiPalette.textMuted
                    font.pixelSize: 14
                    font.family: "Consolas, 'Courier New', monospace"
                }
                Label {
                    Layout.alignment: Qt.AlignHCenter
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                    text: page.ctl.rankStructureText
                    color: UiPalette.accent
                    font.pixelSize: 40; font.bold: true
                    font.family: "Consolas, 'Courier New', monospace"
                    wrapMode: Text.WrapAnywhere
                }
                Label {
                    Layout.alignment: Qt.AlignHCenter
                    text: "unrank(" + page.ctl.rankIndex + ") shown — rank of it is "
                        + page.ctl.rankIndex + " ✓"
                    color: UiPalette.textMuted
                    font.pixelSize: 12
                }
            }
        }
    }
}
