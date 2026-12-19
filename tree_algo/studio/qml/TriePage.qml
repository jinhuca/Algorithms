pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Trie: insert lowercase words and see the prefix tree (shared prefixes merge into one path),
// with live whole-word and prefix membership for a query string.
Item {
    id: page
    required property var ctl
    signal homeRequested()

    function submit() {
        page.ctl.insertWord(wordField.text);
        wordField.clear();
        wordField.forceActiveFocus();
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 14

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Button { text: "← Home"; onClicked: page.homeRequested() }
            Label {
                text: "Trie (prefix tree)"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
            Label {
                text: page.ctl.trieWordCount + (page.ctl.trieWordCount === 1 ? " word" : " words")
                color: UiPalette.textMuted
                font.pixelSize: 14
            }
        }

        // Controls
        RowLayout {
            Layout.fillWidth: true
            spacing: 10
            TextField {
                id: wordField
                Layout.preferredWidth: 160
                placeholderText: "word (a–z)"
                inputMethodHints: Qt.ImhLowercaseOnly
                selectByMouse: true
                onAccepted: page.submit()
            }
            Button { text: "Insert"; onClicked: page.submit() }
            Item { Layout.preferredWidth: 8 }
            Button { text: "Random"; onClicked: page.ctl.trieRandom() }
            Button { text: "Clear"; onClicked: page.ctl.clearTrie() }
            Item { Layout.fillWidth: true }
        }

        // Word chips
        Flow {
            Layout.fillWidth: true
            spacing: 6
            Repeater {
                model: page.ctl.trieWords
                delegate: Rectangle {
                    id: chip
                    required property string modelData
                    implicitWidth: chipLabel.implicitWidth + 22
                    implicitHeight: 28
                    radius: 14
                    color: UiPalette.button
                    border.color: UiPalette.panelBorder
                    Label {
                        id: chipLabel
                        anchors.centerIn: parent
                        text: chip.modelData
                        color: UiPalette.textPrimary
                        font.pixelSize: 13; font.bold: true
                        font.family: "Consolas, 'Courier New', monospace"
                    }
                }
            }
        }

        // Trie canvas
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 10
            color: UiPalette.canvasBg
            border.color: UiPalette.panelBorder

            Canvas {
                id: trieCanvas
                anchors.fill: parent
                anchors.margins: 16

                readonly property var nodes: page.ctl.trieNodes
                readonly property double span: page.ctl.trieSpan
                readonly property int maxDepth: page.ctl.trieMaxDepth
                onNodesChanged: requestPaint()
                onWidthChanged: requestPaint()
                onHeightChanged: requestPaint()

                onPaint: {
                    const ctx = getContext("2d");
                    ctx.reset();
                    const W = width, H = height;
                    const nodes = trieCanvas.nodes;
                    if (!nodes || nodes.length <= 1) {
                        ctx.fillStyle = UiPalette.textMuted;
                        ctx.font = "15px 'Segoe UI'";
                        ctx.textAlign = "center";
                        ctx.fillText("empty trie — insert a word", W / 2, H / 2);
                        return;
                    }
                    const span = Math.max(1, trieCanvas.span);
                    const levels = trieCanvas.maxDepth + 1;
                    const R = Math.min(18, Math.max(10, W / (span * 2.6)));
                    function xOf(x) { return (x + 0.5) / span * W; }
                    function yOf(d) { return levels === 1 ? H / 2 : (d + 0.5) / levels * H; }

                    // Edges to parent (parent is an index into nodes).
                    ctx.strokeStyle = UiPalette.panelBorder;
                    ctx.lineWidth = 2;
                    for (let i = 0; i < nodes.length; ++i) {
                        const n = nodes[i];
                        if (n.parent >= 0) {
                            const p = nodes[n.parent];
                            ctx.beginPath();
                            ctx.moveTo(xOf(n.x), yOf(n.depth));
                            ctx.lineTo(xOf(p.x), yOf(p.depth));
                            ctx.stroke();
                        }
                    }
                    // Nodes.
                    ctx.font = "bold 13px 'Consolas','Courier New',monospace";
                    ctx.textAlign = "center";
                    ctx.textBaseline = "middle";
                    for (let i = 0; i < nodes.length; ++i) {
                        const n = nodes[i];
                        const x = xOf(n.x), y = yOf(n.depth);
                        const isRoot = (n.label === "");
                        const rr = isRoot ? R * 0.5 : R;
                        ctx.beginPath();
                        ctx.arc(x, y, rr, 0, 2 * Math.PI);
                        // Word-end nodes stand out; the root is a small neutral dot.
                        ctx.fillStyle = isRoot ? UiPalette.panelBorder
                                      : n.word ? UiPalette.success : UiPalette.accent;
                        ctx.fill();
                        if (n.word) {                       // ring to emphasise a complete word
                            ctx.lineWidth = 2;
                            ctx.strokeStyle = UiPalette.successBorder;
                            ctx.stroke();
                        }
                        if (!isRoot) {
                            ctx.fillStyle = "#ffffff";
                            ctx.fillText(n.label, x, y);
                        }
                    }
                }
            }
        }

        // Query
        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Label { text: "query"; color: UiPalette.textPrimary; font.pixelSize: 15; font.bold: true }
            TextField {
                Layout.preferredWidth: 200
                text: page.ctl.trieQuery
                placeholderText: "a–z"
                font.family: "Consolas, 'Courier New', monospace"
                inputMethodHints: Qt.ImhLowercaseOnly
                selectByMouse: true
                onTextEdited: page.ctl.trieQuery = text
            }
            // whole-word / prefix verdict badges (shown once a query is typed)
            Repeater {
                model: [
                    { label: "whole word", ok: page.ctl.trieHasWord },
                    { label: "prefix", ok: page.ctl.trieHasPrefix }
                ]
                delegate: Rectangle {
                    id: badge
                    required property var modelData
                    visible: page.ctl.trieQuery.length > 0
                    implicitWidth: badgeRow.implicitWidth + 24
                    implicitHeight: 34
                    radius: 8
                    color: badge.modelData.ok ? UiPalette.successSurface : UiPalette.errorSurface
                    border.color: badge.modelData.ok ? UiPalette.successBorder : UiPalette.errorBorder
                    RowLayout {
                        id: badgeRow
                        anchors.centerIn: parent
                        spacing: 6
                        Label {
                            text: badge.modelData.ok ? "✓" : "✗"
                            color: badge.modelData.ok ? UiPalette.success : UiPalette.error
                            font.pixelSize: 15; font.bold: true
                        }
                        Label {
                            text: badge.modelData.label
                            color: UiPalette.textPrimary
                            font.pixelSize: 13
                        }
                    }
                }
            }
            Item { Layout.fillWidth: true }
        }
    }
}
