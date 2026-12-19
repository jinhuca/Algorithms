pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Numerics studio landing page: logo + name over four entry cards routing to Primes &
// Factorization, the Root Finder, the Number Theory calculator, and the Reference.
// NumericsRoot wires the signals to its page navigation.
Item {
    id: home

    property string studioName: "Numerics"

    signal primesRequested()
    signal rootsRequested()
    signal integrationRequested()
    signal theoryRequested()
    signal linalgRequested()
    signal knowledgeRequested()

    component EntryCard: Rectangle {
        id: card
        property string glyph: ""
        property string heading: ""
        property string blurb: ""
        signal activated()

        implicitWidth: 300
        implicitHeight: 220
        radius: 12
        color: cardArea.containsMouse ? UiPalette.buttonHover : UiPalette.panelBg
        border.width: cardArea.containsMouse ? 2 : 1
        border.color: cardArea.containsMouse ? UiPalette.accent : UiPalette.panelBorder

        ColumnLayout {
            anchors.centerIn: parent
            width: card.width - 48
            spacing: 14
            Label {
                text: card.glyph
                font.family: "Segoe UI Emoji"
                font.pixelSize: 54
                horizontalAlignment: Text.AlignHCenter
                Layout.preferredHeight: 68
                Layout.fillWidth: true
            }
            Label {
                text: card.heading
                color: UiPalette.textPrimary
                font.pixelSize: 20; font.bold: true
                Layout.alignment: Qt.AlignHCenter
            }
            Label {
                text: card.blurb
                color: UiPalette.textMuted
                font.pixelSize: 13
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
            }
        }
        MouseArea {
            id: cardArea
            anchors.fill: parent
            hoverEnabled: true
            cursorShape: Qt.PointingHandCursor
            onClicked: card.activated()
        }
        Behavior on border.color { ColorAnimation { duration: 120 } }
    }

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 24

        Image {
            source: "qrc:/qt/qml/NumericsStudio/nu_logo.svg"
            Layout.preferredWidth: 96; Layout.preferredHeight: 96
            sourceSize.width: 192; sourceSize.height: 192
            fillMode: Image.PreserveAspectFit; smooth: true
            Layout.alignment: Qt.AlignHCenter
        }
        Label {
            text: home.studioName + " Algorithm Studio"
            color: UiPalette.textPrimary
            font.pixelSize: 30; font.bold: true
            Layout.alignment: Qt.AlignHCenter
        }
        Label {
            text: "Primes, roots and modular arithmetic"
            color: UiPalette.textMuted
            font.pixelSize: 15
            Layout.alignment: Qt.AlignHCenter
            Layout.bottomMargin: 8
        }

        GridLayout {
            columns: 4
            rowSpacing: 24
            columnSpacing: 24
            Layout.alignment: Qt.AlignHCenter

            EntryCard {
                glyph: "🔱"
                heading: "Primes & Factorization"
                blurb: "Enter any number: test it for primality with Miller–Rabin and break it into prime factors with Pollard's rho — instantly, even for big values."
                onActivated: home.primesRequested()
            }
            EntryCard {
                glyph: "📉"
                heading: "Root Finder"
                blurb: "Pick a function and a method — bisection or Newton–Raphson — and watch the root converge, plotted on the curve."
                onActivated: home.rootsRequested()
            }
            EntryCard {
                glyph: "∫"
                heading: "Integration"
                blurb: "Estimate the area under a curve over [a, b] with the trapezoid and Simpson rules — the shaded region drawn and refined as you add subintervals."
                onActivated: home.integrationRequested()
            }
            EntryCard {
                glyph: "🧮"
                heading: "Number Theory"
                blurb: "A calculator for gcd, lcm, the extended Euclidean algorithm, modular exponentiation and modular inverses."
                onActivated: home.theoryRequested()
            }
            EntryCard {
                glyph: "🔢"
                heading: "Linear Algebra"
                blurb: "Enter a square system A·x = b and solve it by Gaussian elimination with partial pivoting — with the determinant, and a flag when A is singular."
                onActivated: home.linalgRequested()
            }
            EntryCard {
                glyph: "📚"
                heading: "Numerics Reference"
                blurb: "The ideas behind the tools — Euclid, Miller–Rabin, Pollard's rho, and the bracketing vs. open root-finding methods."
                onActivated: home.knowledgeRequested()
            }
        }
    }
}
