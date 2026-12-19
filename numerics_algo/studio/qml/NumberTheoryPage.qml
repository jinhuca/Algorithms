pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Number Theory calculator: pick a, b and a modulus m, read gcd / lcm / extended Euclid /
// modular exponentiation / modular inverse live from the nu.number_theory core.
Item {
    id: page
    required property var ctl
    signal homeRequested()

    component ResultRow: Rectangle {
        id: rr
        property string formula: ""
        property string value: ""
        property string gloss: ""
        Layout.fillWidth: true
        implicitHeight: 64
        radius: 10
        color: UiPalette.panelBg
        border.color: UiPalette.panelBorder
        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 18; anchors.rightMargin: 18
            spacing: 16
            ColumnLayout {
                spacing: 2
                Layout.fillWidth: true
                Label {
                    text: rr.formula
                    color: UiPalette.textPrimary
                    font.pixelSize: 17; font.bold: true
                    font.family: "Consolas, 'Courier New', monospace"
                }
                Label {
                    text: rr.gloss
                    color: UiPalette.textMuted
                    font.pixelSize: 12
                }
            }
            Label {
                text: rr.value
                color: UiPalette.accent
                font.pixelSize: 20; font.bold: true
                font.family: "Consolas, 'Courier New', monospace"
                horizontalAlignment: Text.AlignRight
                Layout.maximumWidth: 320
                elide: Text.ElideRight
            }
        }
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
                text: "Number Theory Calculator"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
        }

        // a / b / m inputs
        RowLayout {
            Layout.fillWidth: true
            spacing: 20
            RowLayout {
                spacing: 8
                Label { text: "a ="; color: UiPalette.textPrimary; font.pixelSize: 16; font.bold: true }
                TextField {
                    Layout.preferredWidth: 150
                    text: page.ctl.ntA
                    font.family: "Consolas, 'Courier New', monospace"
                    selectByMouse: true
                    onTextEdited: page.ctl.ntA = text
                }
            }
            RowLayout {
                spacing: 8
                Label { text: "b ="; color: UiPalette.textPrimary; font.pixelSize: 16; font.bold: true }
                TextField {
                    Layout.preferredWidth: 150
                    text: page.ctl.ntB
                    font.family: "Consolas, 'Courier New', monospace"
                    selectByMouse: true
                    onTextEdited: page.ctl.ntB = text
                }
            }
            RowLayout {
                spacing: 8
                Label { text: "m ="; color: UiPalette.textPrimary; font.pixelSize: 16; font.bold: true }
                TextField {
                    Layout.preferredWidth: 150
                    text: page.ctl.ntM
                    font.family: "Consolas, 'Courier New', monospace"
                    selectByMouse: true
                    onTextEdited: page.ctl.ntM = text
                }
            }
            Item { Layout.fillWidth: true }
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            contentWidth: availableWidth

            ColumnLayout {
                width: parent.width
                spacing: 12

                Label {
                    text: "Euclid"
                    color: UiPalette.textMuted
                    font.pixelSize: 13; font.bold: true
                }
                ResultRow {
                    formula: "gcd(a, b)"
                    gloss: "greatest common divisor — Euclid's algorithm"
                    value: page.ctl.gcdText
                }
                ResultRow {
                    formula: "lcm(a, b)"
                    gloss: "least common multiple"
                    value: page.ctl.lcmText
                }
                ResultRow {
                    formula: "a·x + b·y = g"
                    gloss: "extended Euclid — Bézout coefficients x, y"
                    value: page.ctl.egcdText
                }

                Label {
                    text: "Modular arithmetic (mod m)"
                    color: UiPalette.textMuted
                    font.pixelSize: 13; font.bold: true
                    Layout.topMargin: 8
                }
                ResultRow {
                    formula: "a^b mod m"
                    gloss: "modular exponentiation (fast binary powering)"
                    value: page.ctl.modPowText
                }
                ResultRow {
                    formula: "a⁻¹ mod m"
                    gloss: "modular inverse — exists iff gcd(a, m) = 1"
                    value: page.ctl.modInvText
                }
            }
        }
    }
}
