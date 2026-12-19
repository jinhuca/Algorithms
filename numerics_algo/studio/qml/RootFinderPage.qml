pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Root Finder: choose a preset function and a method (bisection or Newton), set the window
// [lo, hi], and see the root the nu core finds, marked on a plot of the curve.
Item {
    id: page
    required property var ctl
    signal homeRequested()

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 14

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Button { text: "← Home"; onClicked: page.homeRequested() }
            Label {
                text: "Root Finder"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
        }

        // Controls
        RowLayout {
            Layout.fillWidth: true
            spacing: 18
            RowLayout {
                spacing: 8
                Label { text: "f(x) ="; color: UiPalette.textPrimary; font.pixelSize: 15; font.bold: true }
                ComboBox {
                    id: fnBox
                    Layout.preferredWidth: 200
                    model: page.ctl.rfFunctions
                    currentIndex: page.ctl.rfFunction
                    onActivated: page.ctl.rfFunction = currentIndex
                }
            }
            RowLayout {
                spacing: 8
                Label { text: "method"; color: UiPalette.textPrimary; font.pixelSize: 15; font.bold: true }
                ComboBox {
                    id: methodBox
                    Layout.preferredWidth: 140
                    model: ["Bisection", "Newton"]
                    currentIndex: page.ctl.rfMethod
                    onActivated: page.ctl.rfMethod = currentIndex
                }
            }
            RowLayout {
                spacing: 8
                Label { text: "lo"; color: UiPalette.textPrimary; font.pixelSize: 15 }
                TextField {
                    Layout.preferredWidth: 90
                    text: page.ctl.rfLo.toFixed(2)
                    font.family: "Consolas, 'Courier New', monospace"
                    selectByMouse: true
                    validator: DoubleValidator {}
                    onEditingFinished: page.ctl.rfLo = parseFloat(text)
                }
                Label { text: "hi"; color: UiPalette.textPrimary; font.pixelSize: 15 }
                TextField {
                    Layout.preferredWidth: 90
                    text: page.ctl.rfHi.toFixed(2)
                    font.family: "Consolas, 'Courier New', monospace"
                    selectByMouse: true
                    validator: DoubleValidator {}
                    onEditingFinished: page.ctl.rfHi = parseFloat(text)
                }
            }
            Item { Layout.fillWidth: true }
        }

        // Plot
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 10
            color: UiPalette.canvasBg
            border.color: UiPalette.panelBorder

            Canvas {
                id: plot
                anchors.fill: parent
                anchors.margins: 12

                // Repaint whenever the curve or window changes.
                readonly property var curve: page.ctl.rfCurve
                readonly property double lo: page.ctl.rfLo
                readonly property double hi: page.ctl.rfHi
                readonly property double ymin: page.ctl.rfYmin
                readonly property double ymax: page.ctl.rfYmax
                readonly property double root: page.ctl.rfRoot
                readonly property bool rootValid: page.ctl.rfRootValid
                onCurveChanged: requestPaint()
                onWidthChanged: requestPaint()
                onHeightChanged: requestPaint()

                onPaint: {
                    const ctx = getContext("2d");
                    ctx.reset();
                    const W = width, H = height;
                    const lo = plot.lo, hi = plot.hi, ymin = plot.ymin, ymax = plot.ymax;
                    const xspan = (hi > lo) ? (hi - lo) : 1;
                    const yspan = (ymax > ymin) ? (ymax - ymin) : 1;
                    function px(x) { return (x - lo) / xspan * W; }
                    function py(y) { return H - (y - ymin) / yspan * H; }

                    // Axes (y = 0 and x = 0 when in range).
                    ctx.strokeStyle = UiPalette.panelBorder;
                    ctx.lineWidth = 1;
                    if (ymin <= 0 && ymax >= 0) {
                        const y0 = py(0);
                        ctx.beginPath(); ctx.moveTo(0, y0); ctx.lineTo(W, y0); ctx.stroke();
                    }
                    if (lo <= 0 && hi >= 0) {
                        const x0 = px(0);
                        ctx.beginPath(); ctx.moveTo(x0, 0); ctx.lineTo(x0, H); ctx.stroke();
                    }

                    // Curve.
                    const pts = plot.curve;
                    if (pts && pts.length > 1) {
                        ctx.strokeStyle = UiPalette.accent;
                        ctx.lineWidth = 2;
                        ctx.beginPath();
                        for (let i = 0; i < pts.length; ++i) {
                            const X = px(pts[i][0]), Y = py(pts[i][1]);
                            if (i === 0) ctx.moveTo(X, Y); else ctx.lineTo(X, Y);
                        }
                        ctx.stroke();
                    }

                    // Root marker.
                    if (plot.rootValid && plot.root >= lo && plot.root <= hi) {
                        const rx = px(plot.root), ry = py(0);
                        ctx.strokeStyle = UiPalette.success;
                        ctx.lineWidth = 1;
                        ctx.setLineDash([4, 4]);
                        ctx.beginPath(); ctx.moveTo(rx, 0); ctx.lineTo(rx, H); ctx.stroke();
                        ctx.setLineDash([]);
                        ctx.fillStyle = UiPalette.success;
                        ctx.beginPath(); ctx.arc(rx, ry, 5, 0, 2 * Math.PI); ctx.fill();
                    }
                }
            }
        }

        // Result
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 60
            radius: 10
            color: page.ctl.rfRootValid ? UiPalette.successSurface : UiPalette.errorSurface
            border.color: page.ctl.rfRootValid ? UiPalette.successBorder : UiPalette.errorBorder
            Label {
                anchors.fill: parent
                anchors.margins: 16
                verticalAlignment: Text.AlignVCenter
                text: page.ctl.rfRootText
                color: UiPalette.textPrimary
                font.pixelSize: 16; font.bold: true
                font.family: "Consolas, 'Courier New', monospace"
                wrapMode: Text.WordWrap
            }
        }
    }
}
