// Compile-Time Programming in C++
// constexpr, if constexpr, template metaprogramming, and compile-time computation
#include <iostream>
#include <array>
#include <type_traits>
#include <string_view>

using namespace std;

// =========================
// CONSTEXPR BASICS
// =========================

// Constexpr function (C++11)
constexpr int square(int x) {
    return x * x;
}

// Constexpr function with conditions (C++14+)
constexpr int factorial(int n) {
    return (n <= 1) ? 1 : n * factorial(n - 1);
}

// More complex constexpr (C++14+)
constexpr int fibonacci(int n) {
    if (n <= 1) return n;
    int a = 0, b = 1;
    for (int i = 2; i <= n; i++) {
        int temp = a + b;
        a = b;
        b = temp;
    }
    return b;
}

void constexprBasics() {
    cout << "\n=== CONSTEXPR BASICS ===" << endl;

    // Computed at compile time
    constexpr int val1 = square(5);
    constexpr int val2 = factorial(5);
    constexpr int val3 = fibonacci(10);

    cout << "square(5) = " << val1 << endl;
    cout << "factorial(5) = " << val2 << endl;
    cout << "fibonacci(10) = " << val3 << endl;

    // Can also be used at runtime
    int x = 7;
    int val4 = square(x); // Evaluated at runtime
    cout << "square(7) at runtime = " << val4 << endl;
}

// =========================
// CONSTEXPR VARIABLES
// =========================

constexpr int MAX_SIZE = 100;
constexpr double PI = 3.14159265359;

// Constexpr array
constexpr array<int, 5> powers_of_two = {1, 2, 4, 8, 16};

void constexprVariables() {
    cout << "\n=== CONSTEXPR VARIABLES ===" << endl;

    cout << "MAX_SIZE = " << MAX_SIZE << endl;
    cout << "PI = " << PI << endl;

    cout << "Powers of two: ";
    for (int p : powers_of_two) {
        cout << p << " ";
    }
    cout << endl;
}

// =========================
// CONSTEXPR CLASSES (C++14+)
// =========================

class Point {
    int x_, y_;

public:
    constexpr Point(int x, int y) : x_(x), y_(y) {}

    constexpr int x() const { return x_; }
    constexpr int y() const { return y_; }

    constexpr Point operator+(const Point& other) const {
        return Point(x_ + other.x_, y_ + other.y_);
    }

    constexpr int distanceSquared() const {
        return x_ * x_ + y_ * y_;
    }
};

void constexprClasses() {
    cout << "\n=== CONSTEXPR CLASSES ===" << endl;

    constexpr Point p1(3, 4);
    constexpr Point p2(5, 12);
    constexpr Point p3 = p1 + p2;

    cout << "p1: (" << p1.x() << ", " << p1.y() << ")" << endl;
    cout << "p2: (" << p2.x() << ", " << p2.y() << ")" << endl;
    cout << "p3 = p1 + p2: (" << p3.x() << ", " << p3.y() << ")" << endl;

    constexpr int dist = p1.distanceSquared();
    cout << "Distance squared of p1: " << dist << endl;
}

// =========================
// IF CONSTEXPR (C++17)
// =========================

template<typename T>
auto getValue(T value) {
    if constexpr (is_integral_v<T>) {
        return value * 2;
    } else if constexpr (is_floating_point_v<T>) {
        return value * 3.14;
    } else {
        return value;
    }
}

template<typename T>
void printType() {
    if constexpr (is_integral_v<T>) {
        cout << "Type is integral" << endl;
    } else if constexpr (is_floating_point_v<T>) {
        cout << "Type is floating point" << endl;
    } else if constexpr (is_pointer_v<T>) {
        cout << "Type is pointer" << endl;
    } else {
        cout << "Type is something else" << endl;
    }
}

void ifConstexpr() {
    cout << "\n=== IF CONSTEXPR (C++17) ===" << endl;

    cout << "getValue(10) = " << getValue(10) << endl;
    cout << "getValue(2.0) = " << getValue(2.0) << endl;
    cout << "getValue('A') = " << getValue('A') << endl;

    printType<int>();
    printType<double>();
    printType<int*>();
    printType<string>();
}

// =========================
// TEMPLATE METAPROGRAMMING
// =========================

// Compile-time factorial
template<int N>
struct Factorial {
    static constexpr int value = N * Factorial<N - 1>::value;
};

template<>
struct Factorial<0> {
    static constexpr int value = 1;
};

// Compile-time Fibonacci
template<int N>
struct Fib {
    static constexpr int value = Fib<N - 1>::value + Fib<N - 2>::value;
};

template<>
struct Fib<0> {
    static constexpr int value = 0;
};

template<>
struct Fib<1> {
    static constexpr int value = 1;
};

// Compile-time power
template<int Base, int Exp>
struct Power {
    static constexpr int value = Base * Power<Base, Exp - 1>::value;
};

template<int Base>
struct Power<Base, 0> {
    static constexpr int value = 1;
};

void templateMetaprogramming() {
    cout << "\n=== TEMPLATE METAPROGRAMMING ===" << endl;

    cout << "Factorial<5>::value = " << Factorial<5>::value << endl;
    cout << "Fib<10>::value = " << Fib<10>::value << endl;
    cout << "Power<2, 10>::value = " << Power<2, 10>::value << endl;
}

// =========================
// TYPE COMPUTATIONS
// =========================

// Check if type is const
template<typename T>
struct IsConst {
    static constexpr bool value = false;
};

template<typename T>
struct IsConst<const T> {
    static constexpr bool value = true;
};

// Remove const
template<typename T>
struct RemoveConst {
    using type = T;
};

template<typename T>
struct RemoveConst<const T> {
    using type = T;
};

// Conditional type selection
template<bool Condition, typename TrueType, typename FalseType>
struct Conditional {
    using type = TrueType;
};

template<typename TrueType, typename FalseType>
struct Conditional<false, TrueType, FalseType> {
    using type = FalseType;
};

void typeComputations() {
    cout << "\n=== TYPE COMPUTATIONS ===" << endl;

    cout << "IsConst<int>::value = " << IsConst<int>::value << endl;
    cout << "IsConst<const int>::value = " << IsConst<const int>::value << endl;

    using T1 = RemoveConst<const int>::type;
    cout << "RemoveConst<const int> is same as int: "
         << is_same_v<T1, int> << endl;

    using T2 = Conditional<true, int, double>::type;
    using T3 = Conditional<false, int, double>::type;
    cout << "Conditional<true, int, double> is int: "
         << is_same_v<T2, int> << endl;
    cout << "Conditional<false, int, double> is double: "
         << is_same_v<T3, double> << endl;
}

// =========================
// COMPILE-TIME STRING MANIPULATION
// =========================

constexpr size_t strlen_constexpr(const char* str) {
    return *str ? 1 + strlen_constexpr(str + 1) : 0;
}

constexpr bool strcmp_constexpr(const char* s1, const char* s2) {
    return (*s1 == *s2) && (*s1 == '\0' || strcmp_constexpr(s1 + 1, s2 + 1));
}

void compileTimeStrings() {
    cout << "\n=== COMPILE-TIME STRINGS ===" << endl;

    constexpr size_t len = strlen_constexpr("Hello");
    cout << "Length of 'Hello': " << len << endl;

    constexpr bool equal = strcmp_constexpr("test", "test");
    cout << "Strings equal: " << equal << endl;

    // string_view is constexpr-friendly (C++17)
    constexpr string_view sv = "Hello, World!";
    constexpr size_t len2 = sv.length();
    cout << "string_view length: " << len2 << endl;
}

// =========================
// COMPILE-TIME LOOPS
// =========================

template<size_t N>
constexpr auto sumUpTo() {
    size_t sum = 0;
    for (size_t i = 1; i <= N; i++) {
        sum += i;
    }
    return sum;
}

// Unrolled loop using template recursion
template<size_t N>
struct Sum {
    static constexpr size_t value = N + Sum<N - 1>::value;
};

template<>
struct Sum<0> {
    static constexpr size_t value = 0;
};

void compileTimeLoops() {
    cout << "\n=== COMPILE-TIME LOOPS ===" << endl;

    constexpr auto sum1 = sumUpTo<100>();
    cout << "Sum 1 to 100 (constexpr loop): " << sum1 << endl;

    constexpr auto sum2 = Sum<100>::value;
    cout << "Sum 1 to 100 (template recursion): " << sum2 << endl;
}

// =========================
// CONSTEXPR LAMBDA (C++17)
// =========================

void constexprLambda() {
    cout << "\n=== CONSTEXPR LAMBDA (C++17) ===" << endl;

    constexpr auto squared = [](int x) constexpr {
        return x * x;
    };

    constexpr int val = squared(5);
    cout << "Squared(5) = " << val << endl;

    // Generic lambda with constexpr
    constexpr auto add = [](auto a, auto b) constexpr {
        return a + b;
    };

    constexpr int sum = add(10, 20);
    constexpr double dsum = add(3.14, 2.71);

    cout << "add(10, 20) = " << sum << endl;
    cout << "add(3.14, 2.71) = " << dsum << endl;
}

// =========================
// CONSTEVAL (C++20 concept)
// =========================

// consteval forces compile-time evaluation (C++20)
// consteval int mustBeCompileTime(int x) {
//     return x * x;
// }

void constevalConcept() {
    cout << "\n=== CONSTEVAL (C++20 concept) ===" << endl;
    cout << "consteval forces compile-time evaluation" << endl;
    cout << "Unlike constexpr, it MUST be evaluated at compile time" << endl;
    // Example: consteval int result = mustBeCompileTime(5);
}

// =========================
// CONSTINIT (C++20 concept)
// =========================

void constinitConcept() {
    cout << "\n=== CONSTINIT (C++20 concept) ===" << endl;
    cout << "constinit ensures variable is initialized at compile time" << endl;
    cout << "But unlike constexpr, the variable is not const" << endl;
    // Example: constinit int x = 42; // Initialized at compile time
}

// =========================
// PRACTICAL COMPILE-TIME EXAMPLE
// =========================

// Compile-time array generation
template<size_t N>
constexpr auto generateSquares() {
    array<int, N> result{};
    for (size_t i = 0; i < N; i++) {
        result[i] = i * i;
    }
    return result;
}

void practicalExample() {
    cout << "\n=== PRACTICAL COMPILE-TIME EXAMPLE ===" << endl;

    constexpr auto squares = generateSquares<10>();
    cout << "First 10 squares: ";
    for (int sq : squares) {
        cout << sq << " ";
    }
    cout << endl;
}

// =========================
// COMPILE-TIME PRIME CHECK
// =========================

constexpr bool isPrime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;

    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    return true;
}

template<int N>
constexpr int countPrimes() {
    int count = 0;
    for (int i = 2; i <= N; i++) {
        if (isPrime(i)) {
            count++;
        }
    }
    return count;
}

void compileTimePrimes() {
    cout << "\n=== COMPILE-TIME PRIME CHECK ===" << endl;

    constexpr bool is17Prime = isPrime(17);
    constexpr bool is18Prime = isPrime(18);

    cout << "17 is prime: " << is17Prime << endl;
    cout << "18 is prime: " << is18Prime << endl;

    constexpr int primesUpTo100 = countPrimes<100>();
    cout << "Number of primes up to 100: " << primesUpTo100 << endl;
}

// =========================
// MAIN FUNCTION
// =========================

void compileTime() {
    constexprBasics();
    constexprVariables();
    constexprClasses();
    ifConstexpr();
    templateMetaprogramming();
    typeComputations();
    compileTimeStrings();
    compileTimeLoops();
    constexprLambda();
    constevalConcept();
    constinitConcept();
    practicalExample();
    compileTimePrimes();

    cout << "\n=== ALL COMPILE-TIME PROGRAMMING EXAMPLES COMPLETED ===" << endl;
}
