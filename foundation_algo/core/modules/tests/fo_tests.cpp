// Native Unit Test runner for the foundation core. Each module's property test lives in
// its own translation unit (test_<m>.cpp) as a void fo_check::<m>(); this TU holds the
// TEST_CLASS with one TEST_METHOD per module, discovered and run by VS Test Explorer /
// vstest.console.exe. A method passes iff its fo_check::<m>() returns without an Assert
// failure.
#include "fo_test.h"

namespace fo_check {
void set();
void set_laws();
void product();
void powerset();
void relation();
void function();
void order();
void cardinality();
}  // namespace fo_check

namespace algorithms::foundation {

TEST_CLASS(FoundationTests) {
public:
    TEST_METHOD(Set)       { fo_check::set(); }
    TEST_METHOD(SetLaws)   { fo_check::set_laws(); }
    TEST_METHOD(Product)   { fo_check::product(); }
    TEST_METHOD(PowerSet)  { fo_check::powerset(); }
    TEST_METHOD(Relation)  { fo_check::relation(); }
    TEST_METHOD(Function)  { fo_check::function(); }
    TEST_METHOD(Order)       { fo_check::order(); }
    TEST_METHOD(Cardinality) { fo_check::cardinality(); }
};

}  // namespace algorithms::foundation
