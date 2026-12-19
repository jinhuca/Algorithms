pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Primes & Factorization: type a number, read its primality (Miller–Rabin) and its prime
// factorization (Pollard's rho) live from the nu core.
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
                text: "Primes & Factorization"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
        }

        // Input
        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Label { text: "n ="; color: UiPalette.textPrimary; font.pixelSize: 18; font.bold: true }
            TextField {
                id: nField
                Layout.preferredWidth: 320
                text: page.ctl.nText
                font.family: "Consolas, 'Courier New', monospace"
                font.pixelSize: 16
                inputMethodHints: Qt.ImhDigitsOnly
                selectByMouse: true
                onTextEdited: page.ctl.nText = text
            }
            Label {
                Layout.fillWidth: true
                text: "= " + page.ctl.nValueText
                color: UiPalette.textMuted
                font.pixelSize: 14
                font.family: "Consolas, 'Courier New', monospace"
            }
        }

        // Primality verdict
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 72
            radius: 10
            readonly property bool prime: page.ctl.nIsPrime
            color: prime ? UiPalette.successSurface : UiPalette.panelBg
            border.color: prime ? UiPalette.successBorder : UiPalette.panelBorder
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 18; anchors.rightMargin: 18
                spacing: 16
                Label {
                    text: page.ctl.nIsPrime ? "✓" : "•"
                    color: page.ctl.nIsPrime ? UiPalette.success : UiPalette.textMuted
                    font.pixelSize: 28; font.bold: true
                }
                ColumnLayout {
                    spacing: 2
                    Layout.fillWidth: true
                    Label {
                        text: page.ctl.nIsPrime ? "Prime" : "Composite / not prime"
                        color: UiPalette.textPrimary
                        font.pixelSize: 18; font.bold: true
                    }
                    Label {
                        text: "Miller–Rabin primality test (deterministic for 64-bit n)"
                        color: UiPalette.textMuted
                        font.pixelSize: 12
                    }
                }
            }
        }

        // Factorization
        Label {
            text: "Prime factorization"
            color: UiPalette.textMuted
            font.pixelSize: 13; font.bold: true
            Layout.topMargin: 4
        }
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 60
            radius: 10
            color: UiPalette.panelBg
            border.color: UiPalette.panelBorder
            Label {
                anchors.fill: parent
                anchors.margins: 16
                verticalAlignment: Text.AlignVCenter
                text: page.ctl.factorizationText.length > 0
                      ? page.ctl.nValueText + "  =  " + page.ctl.factorizationText
                      : "—"
                color: UiPalette.accent
                font.pixelSize: 18; font.bold: true
                font.family: "Consolas, 'Courier New', monospace"
                wrapMode: Text.WrapAnywhere
            }
        }

        // Factor chips
        Flow {
            Layout.fillWidth: true
            spacing: 8
            Repeater {
                model: page.ctl.primeFactors
                delegate: Rectangle {
                    id: chip
                    required property string modelData
                    implicitWidth: chipLabel.implicitWidth + 24
                    implicitHeight: 32
                    radius: 16
                    color: UiPalette.button
                    border.color: UiPalette.panelBorder
                    Label {
                        id: chipLabel
                        anchors.centerIn: parent
                        text: chip.modelData
                        color: UiPalette.textPrimary
                        font.pixelSize: 14; font.bold: true
                        font.family: "Consolas, 'Courier New', monospace"
                    }
                }
            }
        }

        Item { Layout.fillHeight: true }

        Label {
            Layout.fillWidth: true
            text: "Primality uses Miller–Rabin; factoring uses Pollard's rho (with Miller–Rabin to " +
                  "test the factors) — both fast even for large n. Try 600851475143 or a product of two big primes."
            color: UiPalette.textMuted
            font.pixelSize: 12
            wrapMode: Text.WordWrap
        }
    }
}
