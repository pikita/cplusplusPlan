#include <iostream>

template <typename T>
void f(T &param);

int main()
{
    std::cout << "Hello, World!" << "\n";

    int x = 27;        // x is an int
    const int cx = x;  // cx is a const int
    const int &rx = x; // rx is a reference to x as a const int

    // reference-ness is ignored during type deduction
    // f(expr)

    // case 1:  void f(T &param);
    //  expr = reference or pointer, works the same
    //  for T&
    f(x);  // T is int, param's type is int&
    f(cx); // T is const int,  param's type is const int&
    f(rx); // T is const int, param's type is const int&

    // for const T&
    f(x);  // T is int, param's type is const int&
    f(cx); // T is int, param's type is const int&
    f(rx); // T is int, param's type is const int&

    // case 2: void f(T &&param);
    //  expr = universal reference
    f(x); // x is lvalue, so T is int&,
    // param's type is also int&
    f(cx); // cx is lvalue, so T is const int&,
    // param's type is also const int&
    f(rx); // rx is lvalue, so T is const int&,
    // param's type is also const int&
    f(27); // 27 is rvalue, so T is int,
           // param's type is therefore int&&

    // void f(T param); // param is now passed by value
    // case 3: expr is nor a pointer or universal referance
    f(x);  // T's and param's types are both int
    f(cx); // T's and param's types are again both int
    f(rx); // T's and param's types are still both int

    

    return 0;
}
