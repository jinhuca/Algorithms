pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import UiKit

// Set Theory Reference: a concise, static study page — the operations, the algebra of sets
// (identities incl. De Morgan), and the vocabulary of products, power sets, relations and
// functions. Mirrors the fo::set / fo::laws / fo::relation / fo::function core.
Item {
    id: page
    signal homeRequested()

    // One labelled row: a name/notation on the left, its meaning on the right.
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
            Layout.preferredWidth: 190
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
                text: "Set Theory Reference"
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
                spacing: 24

                Section {
                    title: "Operations"
                    rows: [
                        ["A ∪ B", "Union — elements in A or B (or both)."],
                        ["A ∩ B", "Intersection — elements in both A and B."],
                        ["A − B", "Difference — elements in A but not B."],
                        ["A △ B", "Symmetric difference — in exactly one of A, B = (A−B) ∪ (B−A)."],
                        ["Aᶜ = U − A", "Complement — elements of the universe U not in A."],
                        ["A ⊆ B", "Subset — every element of A is in B."],
                        ["A ⊊ B", "Proper subset — A ⊆ B and A ≠ B."],
                        ["|A|", "Cardinality — the number of elements of A."],
                        ["A ∩ B = ∅", "Disjoint — A and B share no element."]
                    ]
                }

                Section {
                    title: "Algebra of sets (laws)"
                    rows: [
                        ["Commutative", "A ∪ B = B ∪ A   and   A ∩ B = B ∩ A."],
                        ["Associative", "(A ∪ B) ∪ C = A ∪ (B ∪ C)   (and for ∩)."],
                        ["Distributive", "A ∪ (B ∩ C) = (A ∪ B) ∩ (A ∪ C)   (and dual)."],
                        ["Identity", "A ∪ ∅ = A   and   A ∩ U = A."],
                        ["Domination", "A ∪ U = U   and   A ∩ ∅ = ∅."],
                        ["Idempotent", "A ∪ A = A   and   A ∩ A = A."],
                        ["Complement", "A ∪ Aᶜ = U   and   A ∩ Aᶜ = ∅."],
                        ["Involution", "(Aᶜ)ᶜ = A."],
                        ["De Morgan", "(A ∪ B)ᶜ = Aᶜ ∩ Bᶜ   and   (A ∩ B)ᶜ = Aᶜ ∪ Bᶜ."],
                        ["Absorption", "A ∪ (A ∩ B) = A   and   A ∩ (A ∪ B) = A."]
                    ]
                }

                Section {
                    title: "Products, power sets, relations & functions"
                    rows: [
                        ["A × B", "Cartesian product — the set of ordered pairs (a, b), a ∈ A, b ∈ B.  |A × B| = |A|·|B|."],
                        ["2^A", "Power set — the set of all subsets of A.  |2^A| = 2^|A|."],
                        ["R ⊆ X × Y", "Binary relation — a set of pairs; has domain, range, inverse and composition."],
                        ["equivalence", "Reflexive + symmetric + transitive; partitions the carrier into classes."],
                        ["partial order", "Reflexive + antisymmetric + transitive."],
                        ["function", "A single-valued, total relation; may be injective, surjective, or bijective."]
                    ]
                }

                Item { Layout.fillHeight: true; Layout.preferredHeight: 8 }
            }
        }
    }
}
