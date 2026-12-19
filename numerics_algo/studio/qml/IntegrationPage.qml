pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Integration: choose a preset function and a window [a, b], set the number of subintervals,
// and read the trapezoid and Simpson estimates of the integral — the area shaded under the
// curve on the plot.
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
                text: "Integration"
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
                    Layout.preferredWidth: 180
                    model: page.ctl.intFunctions
                    currentIndex: page.ctl.intFunction
                    onActivated: page.ctl.intFunction = currentIndex
                }
            }
            RowLayout {
                spacing: 8
                Label { text: "a"; color: UiPalette.textPrimary; font.pixelSize: 15 }
                TextField {
                    Layout.preferredWidth: 80
                    text: page.ctl.intA.toFixed(2)
                    font.family: "Consolas, 'Courier New', monospace"
                    selectByMouse: true
                    validator: DoubleValidator {}
                    onEditingFinished: page.ctl.intA = parseFloat(text)
                }
                Label { text: "b"; color: UiPalette.textPrimary; font.pixelSize: 15 }
                TextField {
                    Layout.preferredWidth: 80
                    text: page.ctl.intB.toFixed(2)
                    font.family: "Consolas, 'Courier New', monospace"
                    selectByMouse: true
                    validator: DoubleValidator {}
                    onEditingFinished: page.ctl.intB = parseFloat(text)
                }
            }
            RowLayout {
                spacing: 8
                Label { text: "n ="; color: UiPalette.textPrimary; font.pixelSize: 15; font.bold: true }
                SpinBox {
                    from: 2; to: 1000; stepSize: 2
                    value: page.ctl.intN
                    onValueModified: page.ctl.intN = value
                }
            }
            Item { Layout.fillWidth: true }
        }

        // Plot with shaded area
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

                readonly property var curve: page.ctl.intCurve
                readonly property double lo: Math.min(page.ctl.intA, page.ctl.intB)
                readonly property double hi: Math.max(page.ctl.intA, page.ctl.intB)
                readonly property double ymin: page.ctl.intYmin
                readonly property double ymax: page.ctl.intYmax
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

                    const pts = plot.curve;
                    const y0 = py(0);

                    // Shaded area between the curve and the y = 0 baseline.
                    if (pts && pts.length > 1) {
                        ctx.beginPath();
                        ctx.moveTo(px(pts[0][0]), y0);
                        for (let i = 0; i < pts.length; ++i)
                            ctx.lineTo(px(pts[i][0]), py(pts[i][1]));
                        ctx.lineTo(px(pts[pts.length - 1][0]), y0);
                        ctx.closePath();
                        ctx.fillStyle = UiPalette.accent;
                        ctx.globalAlpha = 0.22;
                        ctx.fill();
                        ctx.globalAlpha = 1.0;
                    }

                    // y = 0 baseline.
                    ctx.strokeStyle = UiPalette.panelBorder;
                    ctx.lineWidth = 1;
                    ctx.beginPath(); ctx.moveTo(0, y0); ctx.lineTo(W, y0); ctx.stroke();

                    // Curve.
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
                }
            }
        }

        // Results
        RowLayout {
            Layout.fillWidth: true
            spacing: 16
            Repeater {
                model: [
                    { label: "trapezoid rule", value: page.ctl.intTrapezoidText, note: "piecewise-linear" },
                    { label: "Simpson's rule", value: page.ctl.intSimpsonText, note: "piecewise-quadratic (more accurate)" }
                ]
                delegate: Rectangle {
                    id: card
                    required property var modelData
                    Layout.fillWidth: true
                    implicitHeight: 76
                    radius: 10
                    color: UiPalette.panelBg
                    border.color: UiPalette.panelBorder
                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 14
                        spacing: 2
                        Label {
                            text: "∫ₐᵇ f(x) dx  —  " + card.modelData.label
                            color: UiPalette.textMuted
                            font.pixelSize: 12
                        }
                        Label {
                            text: card.modelData.value
                            color: UiPalette.accent
                            font.pixelSize: 24; font.bold: true
                            font.family: "Consolas, 'Courier New', monospace"
                        }
                        Label {
                            text: card.modelData.note
                            color: UiPalette.textMuted
                            font.pixelSize: 11
                        }
                    }
                }
            }
        }
    }
}
