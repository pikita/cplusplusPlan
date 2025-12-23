// Lvalues vs Rvalues in C++ (non-class types)
//
// +-------------------------+---------------------+----------------+
// | Category                | Can take address(&) | Can assign to  |
// +-------------------------+---------------------+----------------+
// | lvalue                  | yes                 | yes            |
// | non-modifiable lvalue   | yes                 | no             |
// | (non-class) rvalue      | no                  | no             |
// +-------------------------+---------------------+----------------+

#include <iostream>

int main()
{
    // ===========================================
    // LVALUE - has a persistent memory location, can be modified
    // ===========================================
    int x = 5;
    &x;      // OK - can take address
    x = 10;  // OK - can assign to it

    // ===========================================
    // NON-MODIFIABLE LVALUE - has a memory location, but is const
    // ===========================================
    const int y = 5;
    &y;      // OK - can take address
    // y = 10;  // ERROR - can't modify a const

    // ===========================================
    // (NON-CLASS) RVALUE - temporary value, no persistent location
    // ===========================================
    int a = 5, b = 3;
    // &(a + b);    // ERROR - can't take address of temporary
    // (a + b) = 8; // ERROR - can't assign to temporary

    // ===========================================
    // KEY INSIGHT
    // ===========================================
    // lvalues  = "locator values" - they refer to a memory location that persists
    // rvalues  = temporary values that exist only during expression evaluation
    //
    // This matters for:
    // - References: int& binds to lvalues, int&& binds to rvalues
    // - Move semantics

    return 0;
}
