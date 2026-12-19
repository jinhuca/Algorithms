pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Combinatorial SEARCH — "find at least one example". A mode switcher drives the cb.search
// solvers: subset-sum (backtracking over a bag of numbers), n-queens (place n non-attacking
// queens), and graph k-coloring (color an example graph so no edge is monochromatic). Each
// mode shows its own inputs, a visualization of the found example, and a result banner.
Item {
    id: page
    required property var ctl
    signal homeRequested()

    readonly property var paletteColors:
        ["#e8554e", "#f2a03d", "#f6d23c", "#59b35e", "#4f8fd0", "#9d6fd0"]

    component ResultBanner: Rectangle {
        id: banner
        property bool found: false
        property string summary: ""
        Layout.fillWidth: true
        implicitHeight: 54
        radius: 10
        color: banner.found ? UiPalette.successSurface : UiPalette.errorSurface
        border.color: banner.found ? UiPalette.successBorder : UiPalette.errorBorder
        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 16; anchors.rightMargin: 16
            spacing: 12
            Label {
                text: banner.found ? "✓" : "✗"
                color: banner.found ? UiPalette.success : UiPalette.error
                font.pixelSize: 22; font.bold: true
            }
            Label {
                Layout.fillWidth: true
                text: banner.summary
                color: UiPalette.textPrimary
                font.pixelSize: 16
                font.family: "Consolas, 'Courier New', monospace"
                wrapMode: Text.WordWrap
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
                text: "Combinatorial Search"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
            ComboBox {
                Layout.preferredWidth: 220
                model: ["Subset-sum", "N-Queens", "Graph coloring"]
                currentIndex: page.ctl.searchMode
                onActivated: page.ctl.searchMode = currentIndex
            }
        }

        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: page.ctl.searchMode

            // ---------- 0: subset-sum ----------
            ColumnLayout {
                spacing: 14
                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    color: UiPalette.textMuted
                    font.pixelSize: 13
                    text: "Is there a subset of these numbers adding up exactly to the target? "
                        + "Backtracking with a running-sum bound finds one if it exists."
                }
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 16
                    Label { text: "numbers"; color: UiPalette.textPrimary; font.pixelSize: 15 }
                    TextField {
                        Layout.fillWidth: true
                        text: page.ctl.weightsText
                        onEditingFinished: page.ctl.weightsText = text
                        placeholderText: "e.g. 3 34 4 12 5 2"
                        selectByMouse: true
                        font.family: "Consolas, 'Courier New', monospace"
                    }
                    Label { text: "target"; color: UiPalette.textPrimary; font.pixelSize: 15 }
                    SpinBox {
                        from: 0; to: page.ctl.maxTarget; value: page.ctl.target
                        editable: true
                        onValueModified: page.ctl.target = value
                    }
                }
                Flow {
                    Layout.fillWidth: true
                    spacing: 8
                    Repeater {
                        model: page.ctl.searchWeights
                        delegate: Rectangle {
                            id: chip
                            required property int index
                            required property var modelData
                            readonly property bool chosen: page.ctl.searchFound
                                && index < page.ctl.searchMask.length && page.ctl.searchMask[index]
                            implicitWidth: clbl.implicitWidth + 24
                            implicitHeight: 36
                            radius: 18
                            color: chip.chosen ? UiPalette.accent : UiPalette.panelBg
                            border.width: chip.chosen ? 2 : 1
                            border.color: chip.chosen ? UiPalette.accent : UiPalette.panelBorder
                            Label {
                                id: clbl
                                anchors.centerIn: parent
                                text: chip.modelData
                                color: chip.chosen ? "#ffffff" : UiPalette.textPrimary
                                font.pixelSize: 15; font.bold: chip.chosen
                                font.family: "Consolas, 'Courier New', monospace"
                            }
                        }
                    }
                }
                ResultBanner { found: page.ctl.searchFound; summary: page.ctl.searchSummary }
                Item { Layout.fillHeight: true }
            }

            // ---------- 1: n-queens ----------
            ColumnLayout {
                spacing: 14
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12
                    Label { text: "board n ="; color: UiPalette.textPrimary; font.pixelSize: 15 }
                    SpinBox {
                        from: 1; to: page.ctl.maxQueens; value: page.ctl.queensN
                        onValueModified: page.ctl.queensN = value
                    }
                    Label {
                        Layout.fillWidth: true
                        text: "place n queens so none share a row, column or diagonal"
                        color: UiPalette.textMuted; font.pixelSize: 13
                        horizontalAlignment: Text.AlignRight
                    }
                }
                // chessboard
                Item {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Rectangle {
                        id: board
                        readonly property int n: page.ctl.queensN
                        readonly property int cell: Math.max(8, Math.floor(Math.min(parent.width, parent.height) / Math.max(1, n)))
                        width: cell * n; height: cell * n
                        anchors.centerIn: parent
                        color: "transparent"
                        border.color: UiPalette.panelBorder
                        Repeater {
                            model: board.n * board.n
                            delegate: Rectangle {
                                required property int index
                                readonly property int row: Math.floor(index / board.n)
                                readonly property int col: index % board.n
                                readonly property bool hasQueen: page.ctl.queensFound
                                    && row < page.ctl.queensPlacement.length
                                    && page.ctl.queensPlacement[row] === col
                                x: col * board.cell; y: row * board.cell
                                width: board.cell; height: board.cell
                                color: (row + col) % 2 === 0 ? UiPalette.panelBg : UiPalette.canvasBg
                                Label {
                                    anchors.centerIn: parent
                                    visible: parent.hasQueen
                                    text: "♛"
                                    color: UiPalette.accent
                                    font.pixelSize: Math.floor(board.cell * 0.68)
                                }
                            }
                        }
                    }
                }
                ResultBanner { found: page.ctl.queensFound; summary: page.ctl.queensSummary }
            }

            // ---------- 2: graph coloring ----------
            ColumnLayout {
                spacing: 14
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12
                    Label { text: "graph"; color: UiPalette.textPrimary; font.pixelSize: 15 }
                    ComboBox {
                        Layout.preferredWidth: 180
                        model: page.ctl.colorPresetNames
                        currentIndex: page.ctl.colorPreset
                        onActivated: page.ctl.colorPreset = currentIndex
                    }
                    Label { text: "colors k ="; color: UiPalette.textPrimary; font.pixelSize: 15 }
                    SpinBox {
                        from: 1; to: page.ctl.maxColors; value: page.ctl.colorK
                        onValueModified: page.ctl.colorK = value
                    }
                    Item { Layout.fillWidth: true }
                }
                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    radius: 10
                    color: UiPalette.canvasBg
                    border.color: UiPalette.panelBorder
                    Canvas {
                        id: graph
                        anchors.fill: parent
                        anchors.margins: 12
                        onWidthChanged: requestPaint()
                        onHeightChanged: requestPaint()
                        Component.onCompleted: requestPaint()
                        Connections {
                            target: page.ctl
                            function onSearchChanged() { graph.requestPaint(); }
                        }
                        onPaint: {
                            if (width <= 0 || height <= 0) return;
                            const c = getContext("2d");
                            c.reset();
                            c.clearRect(0, 0, width, height);
                            const n = page.ctl.colorVertexCount;
                            if (n <= 0) return;
                            const cx = width / 2, cy = height / 2;
                            const R = Math.max(10, Math.min(width, height) / 2 - 34);
                            const nodeR = 16;
                            const pos = [];
                            for (let i = 0; i < n; ++i) {
                                const a = -Math.PI / 2 + i * 2 * Math.PI / n;
                                pos.push({ x: cx + R * Math.cos(a), y: cy + R * Math.sin(a) });
                            }
                            // edges
                            c.strokeStyle = UiPalette.textMuted;
                            c.lineWidth = 1.6;
                            const edges = page.ctl.colorEdges;
                            for (let e = 0; e < edges.length; ++e) {
                                const p = pos[edges[e][0]], q = pos[edges[e][1]];
                                if (!p || !q) continue;
                                c.beginPath(); c.moveTo(p.x, p.y); c.lineTo(q.x, q.y); c.stroke();
                            }
                            // nodes
                            const asg = page.ctl.colorAssignment;
                            const found = page.ctl.colorFound;
                            for (let i = 0; i < n; ++i) {
                                const p = pos[i];
                                let fill = UiPalette.panelBg;
                                if (found && i < asg.length)
                                    fill = page.paletteColors[asg[i] % page.paletteColors.length];
                                c.beginPath(); c.arc(p.x, p.y, nodeR, 0, 2 * Math.PI);
                                c.fillStyle = fill; c.fill();
                                c.lineWidth = 2; c.strokeStyle = UiPalette.textPrimary; c.stroke();
                                c.fillStyle = UiPalette.textPrimary;
                                c.textAlign = "center"; c.textBaseline = "middle";
                                c.font = "bold 13px 'Segoe UI'";
                                c.fillText(String(i), p.x, p.y + nodeR + 12);
                            }
                        }
                    }
                }
                ResultBanner { found: page.ctl.colorFound; summary: page.ctl.colorSummary }
            }
        }
    }
}
