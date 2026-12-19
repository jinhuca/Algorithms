pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Foundation studio landing page: logo + name over three entry cards routing to the Set
// Visualizer, the Practice quiz and the Set-theory Reference. FoundationRoot wires the
// signals to its page navigation.
Item {
    id: home

    property string studioName: "Foundation"

    signal visualizerRequested()
    signal relationsRequested()
    signal functionsRequested()
    signal practiceRequested()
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
                font.pixelSize: 58
                horizontalAlignment: Text.AlignHCenter
                Layout.preferredHeight: 72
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
            source: "qrc:/qt/qml/FoundationStudio/fo_logo.svg"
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
            text: "Finite set theory — operations, laws and practice"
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
                glyph: "⊕"
                heading: "Set Visualizer"
                blurb: "Edit A, B and the universe and watch a Venn diagram light up union, intersection, difference and complement."
                onActivated: home.visualizerRequested()
            }
            EntryCard {
                glyph: "⇄"
                heading: "Relations & Order"
                blurb: "Build a relation on a small carrier; see its properties and closures, and a digraph or Hasse diagram of the order."
                onActivated: home.relationsRequested()
            }
            EntryCard {
                glyph: "↦"
                heading: "Functions & Mappings"
                blurb: "Draw arrows from a domain to a codomain and watch the map be classified live — injective, surjective, bijective."
                onActivated: home.functionsRequested()
            }
            EntryCard {
                glyph: "✎"
                heading: "Set Practice"
                blurb: "Answer generated questions — compute a set or judge a claim — checked against the real set engine, with a score."
                onActivated: home.practiceRequested()
            }
            EntryCard {
                glyph: "📚"
                heading: "Set Theory Reference"
                blurb: "The operations and the algebra of sets — identities, De Morgan's laws and the vocabulary of relations and functions."
                onActivated: home.knowledgeRequested()
            }
        }
    }
}
