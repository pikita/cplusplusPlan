In a function call, the expressions passed at the call site are the function’s arguments.
The arguments are used to initialize the function’s parameters. In the first call to
someFunc above, the argument is wid. In the second call, the argument is
std::move(wid). In both calls, the parameter is w. The distinction between arguments
and parameters is important, because parameters are lvalues, but the arguments
with which they are initialized may be rvalues or lvalues. This is especially
relevant during the process of perfect forwarding, whereby an argument passed to a
function is passed to a second function such that the original argument’s rvalueness
or lvalueness is preserved.

Well-designed functions are exception safe, meaning they offer at least the basic
exception safety guarantee.
So even if and exception is thrown, no data is corrupted and no resource is leaked.

### extern
tells the compiler: "This variable x exists somewhere else in the program, but I'm just letting you know about it here so you can use it."
It doesn't allocate memory for x or initialize it
It's promising that x is defined (actually created) in another source file or elsewhere in the same file


if you have:
bool func(const Widget& w) noexcept;
bool(const Widget&) is the signature 
for the author of this book.
Cause the pointer is:
bool (*funcPtr)(const Widget&);



int* p1 = new int;           // Uninitialized
int* ptr = new int(42);       // Initialized to 42
int* p3 = new int{42};       // C++11 uniform initialization
int* arr = new int[5]{1,2,3,4,5};  // Array with values
Widget* obj = new Widget;  // Allocate object (calls constructor)

delete ptr;      // Free single object
delete[] arr;    // Free array (note the [])


# TYPE DEDUCTION:
During compilation, compilers use expr to deduce two types: one for T and one for
ParamType.
It’s natural to expect that the type deduced for T is the same as the type of the argument
passed to the function, i.e., that T is the type of expr.

• ParamType is a pointer or reference type, but not a universal reference. (Universal
references are described in Item 24. At this point, all you need to know is that
they exist and that they’re not the same as lvalue references or rvalue references.)
• ParamType is a universal reference.
• ParamType is neither a pointer nor a reference.

reference-ness is ignored during type deduction.


Because array parameter declarations are treated as if they were pointer parameters,
the type of an array that’s passed to a template function by value is deduced to be a
pointer type. That means that in the call to the template f, its type parameter T is
deduced to be const char*:
f(name); // name is array, but T deduced as const char*
But now comes a curve ball. Although functions can’t declare parameters that are
truly arrays, they can declare parameters that are references to arrays! So if we modify
the template f to take its argument by reference,
template<typename T>
void f(T& param); // template with by-reference parameter
and we pass an array to it,
f(name); // pass array to f
the type deduced for T is the actual type of the array! That type includes the size of
the array, so in this example, T is deduced to be const char [13], and the type of f’s
parameter (a reference to this array) is const char (&)[13]. Yes, the syntax looks
toxic, but knowing it will score you mondo points with those few souls who care.

## ARRAYS
// return size of an array as a compile-time constant. (The
// array parameter has no name, because we care only about
// the number of elements it contains.)
template<typename T, std::size_t N> // see info
constexpr std::size_t arraySize(T (&)[N]) noexcept // below on
{ // constexpr
return N; // and
} // noexcept

## FUNCTION ARGUMENTS
void someFunc(int, double); // someFunc is a function;
// type is void(int, double)
template<typename T>
void f1(T param); // in f1, param passed by value
template<typename T>
void f2(T& param); // in f2, param passed by ref
f1(someFunc); // param deduced as ptr-to-func;
// type is void (*)(int, double)
f2(someFunc); // param deduced as ref-to-func;
// type is void (&)(int, double)

## Things to Remember
• During template type deduction, arguments that are references are treated as
non-references, i.e., their reference-ness is ignored.
• When deducing types for universal reference parameters, lvalue arguments get
special treatment.
• When deducing types for by-value parameters, const and/or volatile arguments
are treated as non-const and non-volatile.
• During template type deduction, arguments that are array or function names
decay to pointers, unless they’re used to initialize references.

@@ sono arrivato a pagina 13 del pdf