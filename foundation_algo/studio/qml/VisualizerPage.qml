pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Set Visualizer: edit A, B and the universe, pick an operation, and a 2-set Venn diagram
// highlights the regions that make up the result. Everything is computed by the C++
// FoundationController (the real fo::set engine), so the picture always matches the math.
Item {
    id: page
    required property var ctl
    signal homeRequested()

    // Repaint the diagram whenever the inputs or the chosen operation change.
    Connections {
        target: page.ctl
        function onResultChanged() { venn.requestPaint(); }
        function onInputsChanged() { venn.requestPaint(); }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 16

        // ---- header ----
        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Button {
                text: "← Home"
                onClicked: page.homeRequested()
            }
            Label {
                text: "Set Visualizer"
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

                component SetField: ColumnLayout {
                    id: field
                    property string caption: ""
                    property alias text: input.text
                    spacing: 4
                    Label { text: field.caption; color: UiPalette.textMuted; font.pixelSize: 13 }
                    TextField {
                        id: input
                        Layout.fillWidth: true
                        color: UiPalette.textPrimary
                        selectByMouse: true
                        placeholderText: "e.g. 1, 2, 3"
                    }
                }

                SetField {
                    caption: "Set A"
                    text: page.ctl.aText
                    onTextChanged: page.ctl.aText = text
                }
                SetField {
                    caption: "Set B"
                    text: page.ctl.bText
                    onTextChanged: page.ctl.bText = text
                }
                SetField {
                    caption: "Universe U"
                    text: page.ctl.uText
                    onTextChanged: page.ctl.uText = text
                }

                Label { text: "Operation"; color: UiPalette.textMuted; font.pixelSize: 13; Layout.topMargin: 4 }
                ComboBox {
                    id: opBox
                    Layout.fillWidth: true
                    model: page.ctl.operationLabels
                    // Keep the combo in step with the controller's current operation key.
                    currentIndex: page.ctl.operationKeys.indexOf(page.ctl.operation)
                    onActivated: (i) => page.ctl.operation = page.ctl.operationKeys[i]
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.topMargin: 8
                    radius: 8
                    color: UiPalette.panelBg
                    border.color: UiPalette.panelBorder
                    implicitHeight: resultCol.implicitHeight + 24
                    ColumnLayout {
                        id: resultCol
                        anchors.fill: parent
                        anchors.margins: 12
                        spacing: 4
                        Label {
                            text: page.ctl.operationExpr + "  ="
                            color: UiPalette.textMuted; font.pixelSize: 13
                        }
                        Label {
                            text: page.ctl.resultText
                            color: UiPalette.accent
                            font.pixelSize: 18; font.bold: true
                            wrapMode: Text.WordWrap
                            Layout.fillWidth: true
                        }
                    }
                }
            }

            // ---- Venn diagram ----
            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: 10
                color: UiPalette.canvasBg
                border.color: UiPalette.panelBorder

                Canvas {
                    id: venn
                    anchors.fill: parent
                    anchors.margins: 10
                    onPaint: {
                        // Before the first layout the anchored canvas can report a
                        // non-positive size (parent size 0 minus the margins); bail out so
                        // the radius below never goes negative.
                        if (width <= 0 || height <= 0)
                            return;

                        const c = getContext("2d");
                        c.reset();
                        c.clearRect(0, 0, width, height);

                        const r  = Math.min(width * 0.26, height * 0.40);
                        const cy = height * 0.52;
                        const cxA = width * 0.40;
                        const cxB = width * 0.60;

                        const accent = UiPalette.accent;
                        const activeFill   = Qt.rgba(accent.r, accent.g, accent.b, 0.55);
                        const inactiveFill = Qt.rgba(accent.r, accent.g, accent.b, 0.10);

                        function circleA() { c.beginPath(); c.arc(cxA, cy, r, 0, Math.PI * 2); }
                        function circleB() { c.beginPath(); c.arc(cxB, cy, r, 0, Math.PI * 2); }

                        // outside = U minus (A ∪ B): fill the panel, then punch out both circles.
                        c.save();
                        c.fillStyle = page.ctl.outsideActive ? activeFill : inactiveFill;
                        c.fillRect(0, 0, width, height);
                        c.globalCompositeOperation = "destination-out";
                        circleA(); c.fill();
                        circleB(); c.fill();
                        c.restore();

                        // only-A = A minus B: clip to A, flood, punch out B.
                        c.save();
                        circleA(); c.clip();
                        c.fillStyle = page.ctl.onlyAActive ? activeFill : inactiveFill;
                        c.fillRect(0, 0, width, height);
                        c.globalCompositeOperation = "destination-out";
                        circleB(); c.fill();
                        c.restore();

                        // only-B = B minus A.
                        c.save();
                        circleB(); c.clip();
                        c.fillStyle = page.ctl.onlyBActive ? activeFill : inactiveFill;
                        c.fillRect(0, 0, width, height);
                        c.globalCompositeOperation = "destination-out";
                        circleA(); c.fill();
                        c.restore();

                        // both = A ∩ B: clip to A, fill B.
                        c.save();
                        circleA(); c.clip();
                        c.fillStyle = page.ctl.bothActive ? activeFill : inactiveFill;
                        circleB(); c.fill();
                        c.restore();

                        // circle outlines
                        c.lineWidth = 2;
                        c.strokeStyle = UiPalette.textMuted;
                        circleA(); c.stroke();
                        circleB(); c.stroke();

                        // element labels per region + set names
                        c.fillStyle = UiPalette.textPrimary;
                        c.textAlign = "center";
                        c.textBaseline = "middle";
                        c.font = "15px 'Segoe UI'";
                        function join(list) { return list.length ? list.join(", ") : ""; }
                        c.fillText(join(page.ctl.onlyA), cxA - r * 0.45, cy);
                        c.fillText(join(page.ctl.onlyB), cxB + r * 0.45, cy);
                        c.fillText(join(page.ctl.both),  (cxA + cxB) / 2, cy);
                        c.fillStyle = UiPalette.textMuted;
                        c.fillText(join(page.ctl.outside), width - 42, 24);

                        // A / B captions above each circle
                        c.fillStyle = UiPalette.textPrimary;
                        c.font = "bold 18px 'Segoe UI'";
                        c.fillText("A", cxA - r * 0.7, cy - r - 12);
                        c.fillText("B", cxB + r * 0.7, cy - r - 12);
                        c.fillStyle = UiPalette.textMuted;
                        c.font = "13px 'Segoe UI'";
                        c.textAlign = "left";
                        c.fillText("U", 10, 20);
                    }
                    onWidthChanged: requestPaint()
                    onHeightChanged: requestPaint()
                    Component.onCompleted: requestPaint()
                }
            }
        }
    }
}
