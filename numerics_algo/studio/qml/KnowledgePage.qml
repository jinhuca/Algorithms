pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Numerics Reference: the ideas behind the tools — the Euclidean algorithm, primality
// testing (Miller–Rabin), integer factorization (Pollard's rho), and root finding.
Item {
    id: page
    signal homeRequested()

    component Entry: RowLayout {
        property string lhs: ""
        property string rhs: ""
        Layout.fillWidth: true
        spacing: 16
        Label {
            text: parent.lhs
            color: UiPalette.accent
            font.pixelSize: 15; font.bold: true
            font.family: "Consolas, 'Courier New', monospace"
            Layout.preferredWidth: 230
        }
        Label {
            text: parent.rhs
            color: UiPalette.textMuted
            font.pixelSize: 14
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
        }
    }

    component Section: ColumnLayout {
        property string title: ""
        property var rows: []
        Layout.fillWidth: true
        spacing: 10
        Label {
            text: parent.title
            color: UiPalette.textPrimary
            font.pixelSize: 18; font.bold: true
        }
        Repeater {
            model: parent.rows
            delegate: Entry {
                required property var modelData
                lhs: modelData[0]
                rhs: modelData[1]
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 12

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Button { text: "← Home"; onClicked: page.homeRequested() }
            Label {
                text: "Numerics Reference"
                color: UiPalette.textPrimary
                font.pixelSize: 22; font.bold: true
                Layout.fillWidth: true
            }
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            contentWidth: availableWidth

            ColumnLayout {
                width: parent.width
                spacing: 22

                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    color: UiPalette.textMuted
                    font.pixelSize: 14
                    text: "Classic number theory and numerical methods — the algorithms this studio runs, "
                        + "and why each one is the right tool."
                }

                Section {
                    title: "The Euclidean algorithm"
                    rows: [
                        ["gcd(a,b) = gcd(b, a mod b)", "repeat until the remainder is 0 — the last nonzero remainder is the gcd"],
                        ["extended Euclid",            "also returns x, y with a·x + b·y = gcd(a,b) (Bézout)"],
                        ["modular inverse",            "a⁻¹ mod m is the x from extended Euclid, and exists iff gcd(a,m) = 1"]
                    ]
                }

                Section {
                    title: "Primality — Miller–Rabin"
                    rows: [
                        ["idea",          "write n−1 = d·2^s; a prime leaves no \u201cnontrivial square root of 1\u201d mod n"],
                        ["witnesses",     "a composite fails the test for most bases a — a few fixed bases suffice"],
                        ["deterministic", "for all 64-bit n, the bases {2,3,5,…,37} give a certain answer"]
                    ]
                }

                Section {
                    title: "Factorization — Pollard's rho"
                    rows: [
                        ["idea",      "iterate x ← x²+c mod n; a repeated residue mod a factor p reveals p via gcd"],
                        ["speed",     "finds a factor p in about √p steps — far faster than trial division for big n"],
                        ["recursion", "split n by one factor, test each part with Miller–Rabin, recurse until all prime"]
                    ]
                }

                Section {
                    title: "Root finding"
                    rows: [
                        ["bisection",  "needs a bracket [a,b] with f(a), f(b) opposite signs; halves it — always converges, linearly"],
                        ["Newton",     "xₙ₊₁ = xₙ − f(xₙ)/f′(xₙ); converges quadratically near a root, but can diverge"],
                        ["trade-off",  "bisection is safe but slow; Newton is fast but needs a good start and the derivative"]
                    ]
                }

                Section {
                    title: "Numerical integration"
                    rows: [
                        ["trapezoid rule", "approximate f by straight segments on each subinterval; error O(h²)"],
                        ["Simpson's rule", "fit a parabola over each pair of subintervals (n even); error O(h⁴) — far more accurate"],
                        ["refining",       "both shrink error as the subinterval count n grows; Simpson gains much faster"]
                    ]
                }

                Section {
                    title: "Linear systems (A·x = b)"
                    rows: [
                        ["Gaussian elimination", "row-reduce A to triangular form, then back-substitute; O(n³)"],
                        ["partial pivoting",     "swap in the largest-magnitude pivot each step for numerical stability"],
                        ["determinant",          "the product of the pivots (sign flipped per row swap); det = 0 ⇔ A is singular"]
                    ]
                }
                Item { Layout.fillHeight: true; Layout.preferredHeight: 1 }
            }
        }
    }
}
