pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Functions & Mappings: define a mapping A → B by clicking a left (domain) node to cycle
// its arrow through the codomain. fo.function classifies it live — total, injective,
// surjective, bijective — and the diagram highlights codomain collisions (non-injective)
// and un-hit targets (non-surjective).
Item {
    id: page
    required property var ctl
    signal homeRequested()

    Connections {
        target: page.ctl
        function onMappingChanged() { diagram.requestPaint(); }
        function onShapeChanged()   { diagram.requestPaint(); }
    }

    component PropChip: Rectangle {
        property string label: ""
        property bool ok: false
        radius: 6
        implicitWidth: row.implicitWidth + 20
        implicitHeight: 30
        color: ok ? UiPalette.successSurface : UiPalette.panelBg
        border.color: ok ? UiPalette.successBorder : UiPalette.panelBorder
        RowLayout {
            id: row
            anchors.centerIn: parent
            spacing: 6
            Label { text: parent.parent.ok ? "✓" : "·"; color: parent.parent.ok ? UiPalette.successText : UiPalette.textMuted; font.bold: true }
            Label { text: parent.parent.label; color: UiPalette.textPrimary; font.pixelSize: 14 }
        }
    }

    // Shared node layout — kept identical between paint and hit-test.
    readonly property int nodeR: 18
    readonly property int colMargin: 56
    function domainY(i, h) { return h * (i + 1) / (page.ctl.domainSize + 1); }
    function codomainY(j, h) { return h * (j + 1) / (page.ctl.codomainSize + 1); }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 14

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Button { text: "← Home"; onClicked: page.homeRequested() }
            Label {
                text: "Functions & Mappings"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 18

            // ---- controls ----
            ColumnLayout {
                Layout.preferredWidth: 300
                Layout.alignment: Qt.AlignTop
                spacing: 12

                RowLayout {
                    spacing: 10
                    Label { text: "Domain |A|"; color: UiPalette.textMuted; font.pixelSize: 14 }
                    SpinBox { from: 1; to: 8; value: page.ctl.domainSize; onValueModified: page.ctl.domainSize = value }
                }
                RowLayout {
                    spacing: 10
                    Label { text: "Codomain |B|"; color: UiPalette.textMuted; font.pixelSize: 14 }
                    SpinBox { from: 1; to: 8; value: page.ctl.codomainSize; onValueModified: page.ctl.codomainSize = value }
                }
                RowLayout {
                    spacing: 8
                    Button { text: "Clear"; onClicked: page.ctl.clearAll() }
                    Button { text: "Random"; onClicked: page.ctl.makeRandom() }
                }
                Label {
                    text: "Click a left node to cycle its arrow (—, 0, 1, …)."
                    color: UiPalette.textMuted; font.pixelSize: 12
                    wrapMode: Text.WordWrap; Layout.fillWidth: true
                }

                Flow {
                    Layout.fillWidth: true
                    Layout.topMargin: 6
                    spacing: 8
                    PropChip { label: "Total (function)"; ok: page.ctl.total }
                    PropChip { label: "Injective"; ok: page.ctl.injective }
                    PropChip { label: "Surjective"; ok: page.ctl.surjective }
                    PropChip { label: "Bijective"; ok: page.ctl.bijective }
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.topMargin: 6
                    radius: 8
                    color: UiPalette.panelBg
                    border.color: UiPalette.panelBorder
                    implicitHeight: mapCol.implicitHeight + 20
                    ColumnLayout {
                        id: mapCol
                        anchors.fill: parent
                        anchors.margins: 10
                        spacing: 4
                        Label { text: "f ="; color: UiPalette.textMuted; font.pixelSize: 13 }
                        Label {
                            text: page.ctl.mapText
                            color: UiPalette.textPrimary; font.pixelSize: 14
                            wrapMode: Text.WordWrap; Layout.fillWidth: true
                        }
                        Label {
                            text: "image = { " + page.ctl.imageSet.join(", ") + " }"
                            color: UiPalette.accent; font.pixelSize: 14
                            wrapMode: Text.WordWrap; Layout.fillWidth: true
                        }
                    }
                }
            }

            // ---- arrow diagram ----
            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: 10
                color: UiPalette.canvasBg
                border.color: UiPalette.panelBorder

                Canvas {
                    id: diagram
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

                        const dn = page.ctl.domainSize, cn = page.ctl.codomainSize;
                        const nodeR = page.nodeR;
                        const leftX = page.colMargin, rightX = width - page.colMargin;
                        const imgs = page.ctl.images;

                        // column captions
                        c.fillStyle = UiPalette.textMuted;
                        c.font = "bold 15px 'Segoe UI'";
                        c.textAlign = "center"; c.textBaseline = "middle";
                        c.fillText("A", leftX, 12);
                        c.fillText("B", rightX, 12);

                        // arrows A → B
                        c.strokeStyle = UiPalette.accent;
                        c.fillStyle = UiPalette.accent;
                        c.lineWidth = 2;
                        for (let a = 0; a < dn; ++a) {
                            const b = imgs[a];
                            if (b < 0) continue;
                            const p = { x: leftX, y: page.domainY(a, height) };
                            const q = { x: rightX, y: page.codomainY(b, height) };
                            const dx = q.x - p.x, dy = q.y - p.y;
                            const len = Math.sqrt(dx * dx + dy * dy) || 1;
                            const ux = dx / len, uy = dy / len;
                            const sx = p.x + ux * nodeR, sy = p.y + uy * nodeR;
                            const ex = q.x - ux * nodeR, ey = q.y - uy * nodeR;
                            c.beginPath(); c.moveTo(sx, sy); c.lineTo(ex, ey); c.stroke();
                            const ah = 9, aw = 4.5;
                            c.beginPath();
                            c.moveTo(ex, ey);
                            c.lineTo(ex - ah * ux + aw * uy, ey - ah * uy - aw * ux);
                            c.lineTo(ex - ah * ux - aw * uy, ey - ah * uy + aw * ux);
                            c.closePath(); c.fill();
                        }

                        function node(x, y, label, fill, stroke) {
                            c.beginPath(); c.arc(x, y, nodeR, 0, 2 * Math.PI);
                            c.fillStyle = fill; c.fill();
                            c.lineWidth = 2; c.strokeStyle = stroke; c.stroke();
                            c.fillStyle = UiPalette.textPrimary;
                            c.font = "bold 14px 'Segoe UI'";
                            c.textAlign = "center"; c.textBaseline = "middle";
                            c.fillText(String(label), x, y);
                        }

                        // domain nodes (dim when unassigned)
                        for (let a = 0; a < dn; ++a) {
                            const assigned = imgs[a] >= 0;
                            node(leftX, page.domainY(a, height), a,
                                 assigned ? UiPalette.panelBg : UiPalette.canvasBg,
                                 assigned ? UiPalette.accent : UiPalette.panelBorder);
                        }
                        // codomain nodes: green = hit once, red = collision (>1), plain = unhit
                        for (let b = 0; b < cn; ++b) {
                            const k = page.ctl.fanIn(b);
                            const fill = k > 1 ? UiPalette.errorSurface
                                       : k === 1 ? UiPalette.successSurface
                                       : UiPalette.panelBg;
                            const stroke = k > 1 ? UiPalette.errorBorder
                                         : k === 1 ? UiPalette.successBorder
                                         : UiPalette.panelBorder;
                            node(rightX, page.codomainY(b, height), b, fill, stroke);
                        }
                    }

                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: (mouse) => {
                            // hit-test the left (domain) column and cycle that node's arrow
                            const dn = page.ctl.domainSize;
                            const leftX = page.colMargin;
                            for (let a = 0; a < dn; ++a) {
                                const y = page.domainY(a, diagram.height);
                                const dx = mouse.x - leftX, dy = mouse.y - y;
                                if (dx * dx + dy * dy <= (page.nodeR + 4) * (page.nodeR + 4)) {
                                    page.ctl.cycleImage(a);
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
