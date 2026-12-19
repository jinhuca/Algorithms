pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Relations & Order: define a relation R on the carrier {0 … n-1} by toggling an adjacency
// matrix, read its properties and order structure (computed by fo.relation / fo.order), and
// apply closures. The diagram draws R as a directed graph, or — when R is a partial order —
// as a layered Hasse diagram of its cover relation.
Item {
    id: page
    required property var ctl
    signal homeRequested()

    property bool hasse: false

    Connections {
        target: page.ctl
        function onRelationChanged() { graph.requestPaint(); }
        function onCarrierChanged()  { graph.requestPaint(); }
    }
    onHasseChanged: graph.requestPaint()

    component PropChip: Rectangle {
        property string label: ""
        property bool ok: false
        radius: 6
        implicitWidth: chipRow.implicitWidth + 20
        implicitHeight: 28
        color: ok ? UiPalette.successSurface : UiPalette.panelBg
        border.color: ok ? UiPalette.successBorder : UiPalette.panelBorder
        RowLayout {
            id: chipRow
            anchors.centerIn: parent
            spacing: 6
            Label { text: parent.parent.ok ? "✓" : "·"; color: parent.parent.ok ? UiPalette.successText : UiPalette.textMuted; font.bold: true }
            Label { text: parent.parent.label; color: UiPalette.textPrimary; font.pixelSize: 13 }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 14

        // ---- header ----
        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Button { text: "← Home"; onClicked: page.homeRequested() }
            Label {
                text: "Relations & Order"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 18

            // ---- left: editor ----
            ColumnLayout {
                Layout.preferredWidth: 340
                Layout.alignment: Qt.AlignTop
                spacing: 12

                RowLayout {
                    spacing: 10
                    Label { text: "Carrier size"; color: UiPalette.textMuted; font.pixelSize: 14 }
                    SpinBox {
                        from: 1; to: 9
                        value: page.ctl.carrierSize
                        onValueModified: page.ctl.carrierSize = value
                    }
                }

                Label {
                    text: "Relation R — tap cell (row a → col b):"
                    color: UiPalette.textMuted; font.pixelSize: 13
                }

                // adjacency matrix with row/column headers
                Grid {
                    id: matrix
                    columns: page.ctl.carrierSize + 1
                    spacing: 3
                    Repeater {
                        model: (page.ctl.carrierSize + 1) * (page.ctl.carrierSize + 1)
                        delegate: Rectangle {
                            id: cell
                            required property int index
                            readonly property int gRow: Math.floor(index / (page.ctl.carrierSize + 1))
                            readonly property int gCol: index % (page.ctl.carrierSize + 1)
                            readonly property bool isHeader: gRow === 0 || gCol === 0
                            readonly property int a: gRow - 1
                            readonly property int b: gCol - 1
                            // membership; reference allPairs so the binding refreshes on change
                            readonly property bool member: !isHeader && (page.ctl.allPairs, page.ctl.has(a, b))
                            width: 32; height: 32; radius: 4
                            color: isHeader ? "transparent"
                                 : member   ? UiPalette.accent
                                 :            UiPalette.panelBg
                            border.color: isHeader ? "transparent" : UiPalette.panelBorder
                            Label {
                                anchors.centerIn: parent
                                visible: cell.isHeader && !(cell.gRow === 0 && cell.gCol === 0)
                                text: cell.gRow === 0 ? cell.gCol - 1 : cell.gRow - 1
                                color: UiPalette.textMuted; font.pixelSize: 13; font.bold: true
                            }
                            MouseArea {
                                anchors.fill: parent
                                enabled: !cell.isHeader
                                cursorShape: Qt.PointingHandCursor
                                onClicked: page.ctl.toggle(cell.a, cell.b)
                            }
                        }
                    }
                }

                RowLayout {
                    spacing: 8
                    Button { text: "Clear"; onClicked: page.ctl.clearAll() }
                    Button { text: "Identity"; onClicked: page.ctl.makeIdentity() }
                }

                Label { text: "Closures:"; color: UiPalette.textMuted; font.pixelSize: 13; Layout.topMargin: 4 }
                Flow {
                    Layout.fillWidth: true
                    spacing: 8
                    Button { text: "Reflexive"; onClicked: page.ctl.reflexiveClosure() }
                    Button { text: "Symmetric"; onClicked: page.ctl.symmetricClosure() }
                    Button { text: "Transitive"; onClicked: page.ctl.transitiveClosure() }
                    Button { text: "Refl-Trans"; onClicked: page.ctl.reflexiveTransitiveClosure() }
                }
            }

            // ---- right: properties + diagram + order facts ----
            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 12

                Flow {
                    Layout.fillWidth: true
                    spacing: 8
                    PropChip { label: "Reflexive";     ok: page.ctl.reflexive }
                    PropChip { label: "Irreflexive";   ok: page.ctl.irreflexive }
                    PropChip { label: "Symmetric";     ok: page.ctl.symmetric }
                    PropChip { label: "Antisymmetric"; ok: page.ctl.antisymmetric }
                    PropChip { label: "Transitive";    ok: page.ctl.transitive }
                    PropChip { label: "Equivalence";   ok: page.ctl.equivalence }
                    PropChip { label: "Partial order"; ok: page.ctl.partialOrder }
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 10
                    CheckBox {
                        text: "Hasse (cover) diagram"
                        enabled: page.ctl.partialOrder
                        checked: page.hasse && page.ctl.partialOrder
                        onToggled: page.hasse = checked
                    }
                    Label {
                        visible: !page.ctl.partialOrder
                        text: "(Hasse view needs a partial order)"
                        color: UiPalette.textMuted; font.pixelSize: 12
                    }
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
                        onPaint: {
                            if (width <= 0 || height <= 0) return;
                            const c = getContext("2d");
                            c.reset();
                            c.clearRect(0, 0, width, height);

                            const n = page.ctl.carrierSize;
                            if (n <= 0) return;
                            const nodeR = 16;
                            const pos = [];               // pos[i] = {x, y}
                            const useHasse = page.hasse && page.ctl.partialOrder;

                            if (useHasse) {
                                // layer each node by longest chain below it (from cover edges)
                                const cover = page.ctl.coverPairs;
                                const level = new Array(n).fill(0);
                                for (let pass = 0; pass < n; ++pass)
                                    for (let e = 0; e < cover.length; ++e) {
                                        const a = cover[e][0], b = cover[e][1];
                                        if (level[b] < level[a] + 1) level[b] = level[a] + 1;
                                    }
                                let maxL = 0;
                                for (let i = 0; i < n; ++i) maxL = Math.max(maxL, level[i]);
                                const byLevel = [];
                                for (let L = 0; L <= maxL; ++L) byLevel.push([]);
                                for (let i = 0; i < n; ++i) byLevel[level[i]].push(i);
                                const topM = 30, botM = 30;
                                const gapY = (maxL > 0) ? (height - topM - botM) / maxL : 0;
                                for (let L = 0; L <= maxL; ++L) {
                                    const row = byLevel[L];
                                    for (let k = 0; k < row.length; ++k) {
                                        const x = width * (k + 1) / (row.length + 1);
                                        const y = height - botM - L * gapY;
                                        pos[row[k]] = { x: x, y: y };
                                    }
                                }
                                // cover edges (lower → upper), no arrowheads
                                c.strokeStyle = UiPalette.textMuted;
                                c.lineWidth = 2;
                                for (let e = 0; e < cover.length; ++e) {
                                    const p = pos[cover[e][0]], q = pos[cover[e][1]];
                                    if (!p || !q) continue;
                                    c.beginPath(); c.moveTo(p.x, p.y); c.lineTo(q.x, q.y); c.stroke();
                                }
                            } else {
                                // circle layout + directed arrows for every pair
                                const cx = width / 2, cy = height / 2;
                                const rad = Math.max(10, Math.min(width, height) / 2 - nodeR - 18);
                                for (let i = 0; i < n; ++i) {
                                    const ang = -Math.PI / 2 + i * 2 * Math.PI / n;
                                    pos[i] = { x: cx + rad * Math.cos(ang), y: cy + rad * Math.sin(ang) };
                                }
                                const pairs = page.ctl.allPairs;
                                c.strokeStyle = UiPalette.accent;
                                c.fillStyle = UiPalette.accent;
                                c.lineWidth = 1.6;
                                for (let e = 0; e < pairs.length; ++e) {
                                    const a = pairs[e][0], b = pairs[e][1];
                                    if (a === b) {
                                        // self-loop: a small circle above the node
                                        const p = pos[a];
                                        if (!p) continue;
                                        c.beginPath(); c.arc(p.x, p.y - nodeR - 7, 7, 0, 2 * Math.PI); c.stroke();
                                        continue;
                                    }
                                    const p = pos[a], q = pos[b];
                                    if (!p || !q) continue;
                                    const dx = q.x - p.x, dy = q.y - p.y;
                                    const len = Math.sqrt(dx * dx + dy * dy) || 1;
                                    const ux = dx / len, uy = dy / len;
                                    const sx = p.x + ux * nodeR, sy = p.y + uy * nodeR;
                                    const ex = q.x - ux * nodeR, ey = q.y - uy * nodeR;
                                    c.beginPath(); c.moveTo(sx, sy); c.lineTo(ex, ey); c.stroke();
                                    // arrowhead
                                    const ah = 8, aw = 4;
                                    c.beginPath();
                                    c.moveTo(ex, ey);
                                    c.lineTo(ex - ah * ux + aw * uy, ey - ah * uy - aw * ux);
                                    c.lineTo(ex - ah * ux - aw * uy, ey - ah * uy + aw * ux);
                                    c.closePath(); c.fill();
                                }
                            }

                            // nodes on top
                            c.lineWidth = 2;
                            for (let i = 0; i < n; ++i) {
                                const p = pos[i];
                                if (!p) continue;
                                c.beginPath(); c.arc(p.x, p.y, nodeR, 0, 2 * Math.PI);
                                c.fillStyle = UiPalette.panelBg; c.fill();
                                c.strokeStyle = UiPalette.textMuted; c.stroke();
                                c.fillStyle = UiPalette.textPrimary;
                                c.textAlign = "center"; c.textBaseline = "middle";
                                c.font = "bold 14px 'Segoe UI'";
                                c.fillText(String(i), p.x, p.y);
                            }
                        }
                    }
                }

                // ---- order / equivalence facts ----
                Label {
                    Layout.fillWidth: true
                    visible: page.ctl.partialOrder
                    wrapMode: Text.WordWrap
                    color: UiPalette.textMuted
                    font.pixelSize: 14
                    text: "Minimal: " + page.ctl.minimal.join(", ")
                        + "   •   Maximal: " + page.ctl.maximal.join(", ")
                        + "\nLeast: " + (page.ctl.least.length ? page.ctl.least.join(", ") : "none")
                        + "   •   Greatest: " + (page.ctl.greatest.length ? page.ctl.greatest.join(", ") : "none")
                        + "\nLinear extension: " + page.ctl.linearExtension.join(" ≤ ")
                }
                Label {
                    Layout.fillWidth: true
                    visible: page.ctl.equivalence
                    wrapMode: Text.WordWrap
                    color: UiPalette.textMuted
                    font.pixelSize: 14
                    text: "Equivalence classes: "
                        + page.ctl.equivalenceClasses.map((cls) => "{" + cls.join(", ") + "}").join("  ")
                }
            }
        }
    }
}
