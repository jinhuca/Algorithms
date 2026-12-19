pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Set Practice: the controller generates a question (compute a set, or judge a true/false
// claim) over random sets; the user answers and it is checked against the real fo::set
// engine, with a running score.
Item {
    id: page
    required property var ctl
    signal homeRequested()

    // Elements the user has toggled on for a "compute" answer.
    property var selected: []

    // Reset the selection whenever a fresh question arrives.
    Connections {
        target: page.ctl
        function onQuestionChanged() { page.selected = []; }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 16

        // ---- header ----
        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Button { text: "← Home"; onClicked: page.homeRequested() }
            Label {
                text: "Set Practice"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
            Label {
                text: "Score: " + page.ctl.score + " / " + page.ctl.attempts
                color: UiPalette.textMuted
                font.pixelSize: 15
            }
        }

        // ---- question card ----
        Rectangle {
            Layout.fillWidth: true
            radius: 10
            color: UiPalette.panelBg
            border.color: UiPalette.panelBorder
            implicitHeight: qCol.implicitHeight + 32

            ColumnLayout {
                id: qCol
                anchors.fill: parent
                anchors.margins: 16
                spacing: 10

                Label {
                    text: page.ctl.questionPrompt
                    color: UiPalette.textPrimary
                    font.pixelSize: 20; font.bold: true
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                }
                Label {
                    text: page.ctl.questionDetail
                    color: UiPalette.textMuted
                    font.pixelSize: 15
                    font.family: "Consolas, 'Courier New', monospace"
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                }
            }
        }

        // ---- compute answer: toggle the elements of U ----
        ColumnLayout {
            Layout.fillWidth: true
            visible: page.ctl.questionKind === "compute"
            spacing: 8

            Label {
                text: "Build the answer set — tap the elements it contains:"
                color: UiPalette.textMuted; font.pixelSize: 14
            }
            Flow {
                Layout.fillWidth: true
                spacing: 8
                Repeater {
                    model: page.ctl.questionChoices
                    delegate: Button {
                        id: chip
                        required property var modelData
                        checkable: true
                        text: modelData
                        implicitWidth: 52
                        onToggled: {
                            let s = page.selected.slice();
                            if (checked) s.push(chip.modelData);
                            else s = s.filter((x) => x !== chip.modelData);
                            page.selected = s;
                        }
                    }
                }
            }
            RowLayout {
                spacing: 10
                Button {
                    text: "Check"
                    enabled: page.ctl.lastResult === -1
                    onClicked: page.ctl.submitSet(page.selected)
                }
                Label {
                    text: "Selected: " + page.ctl.formatSet(page.selected)
                    color: UiPalette.textMuted; font.pixelSize: 14
                }
            }
        }

        // ---- true/false answer ----
        RowLayout {
            Layout.fillWidth: true
            visible: page.ctl.questionKind === "truefalse"
            spacing: 10
            Button {
                text: "True"
                enabled: page.ctl.lastResult === -1
                onClicked: page.ctl.submitBool(true)
            }
            Button {
                text: "False"
                enabled: page.ctl.lastResult === -1
                onClicked: page.ctl.submitBool(false)
            }
        }

        // ---- feedback + next ----
        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Rectangle {
                Layout.fillWidth: true
                visible: page.ctl.lastResult !== -1
                radius: 8
                implicitHeight: fb.implicitHeight + 20
                color: page.ctl.lastResult === 1 ? UiPalette.successSurface : UiPalette.errorSurface
                border.color: page.ctl.lastResult === 1 ? UiPalette.successBorder : UiPalette.errorBorder
                Label {
                    id: fb
                    anchors.fill: parent
                    anchors.margins: 10
                    text: page.ctl.feedback
                    color: page.ctl.lastResult === 1 ? UiPalette.successText : UiPalette.errorText
                    font.pixelSize: 15; font.bold: true
                    verticalAlignment: Text.AlignVCenter
                    wrapMode: Text.WordWrap
                }
            }
            Button {
                text: "Next question →"
                onClicked: page.ctl.newQuestion()
            }
        }

        Item { Layout.fillHeight: true }   // push everything up
    }
}
