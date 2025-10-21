// Advanced Template Programming
// Template specialization, variadic templates, SFINAE, type traits, and more
#include <iostream>
#include <type_traits>
#include <string>
#include <vector>
#include <array>

using namespace std;

// =========================
// FUNCTION TEMPLATE BASICS
// =========================

template<typename T>
T max_value(T a, T b) {
    return (a > b) ? a : b;
}

// Template with multiple type parameters
template<typename T, typename U>
auto add(T a, U b) -> decltype(a + b) {
    return a + b;
}

void templateBasics() {
    cout << "\n=== TEMPLATE BASICS ===" << endl;

    cout << "max_value(10, 20) = " << max_value(10, 20) << endl;
    cout << "max_value(3.14, 2.71) = " << max_value(3.14, 2.71) << endl;

    cout << "add(5, 3.14) = " << add(5, 3.14) << endl;
    cout << "add(2.5, 10) = " << add(2.5, 10) << endl;
}

// =========================
// TEMPLATE SPECIALIZATION
// =========================

// Primary template
template<typename T>
class Container {
public:
    void print() {
        cout << "Generic Container" << endl;
    }
};

// Full specialization for int
template<>
class Container<int> {
public:
    void print() {
        cout << "Specialized Container for int" << endl;
    }
};

// Full specialization for bool
template<>
class Container<bool> {
public:
    void print() {
        cout << "Specialized Container for bool" << endl;
    }
};

// Partial specialization for pointers
template<typename T>
class Container<T*> {
public:
    void print() {
        cout << "Specialized Container for pointer type" << endl;
    }
};

void templateSpecialization() {
    cout << "\n=== TEMPLATE SPECIALIZATION ===" << endl;

    Container<double> c1;
    c1.print();

    Container<int> c2;
    c2.print();

    Container<bool> c3;
    c3.print();

    Container<int*> c4;
    c4.print();
}

// =========================
// VARIADIC TEMPLATES
// =========================

// Base case for recursion
void print() {
    cout << endl;
}

// Variadic template
template<typename T, typename... Args>
void print(T first, Args... args) {
    cout << first << " ";
    print(args...); // Recursive call
}

// Fold expressions (C++17)
template<typename... Args>
auto sum(Args... args) {
    return (args + ...); // Unary right fold
}

template<typename... Args>
auto multiply(Args... args) {
    return (args * ...);
}

// Variadic class template
template<typename... Types>
class Tuple;

template<>
class Tuple<> {
public:
    void print() const {
        cout << "()" << endl;
    }
};

template<typename Head, typename... Tail>
class Tuple<Head, Tail...> : private Tuple<Tail...> {
    Head head;
public:
    Tuple(Head h, Tail... t) : Tuple<Tail...>(t...), head(h) {}

    void print() const {
        cout << head << " ";
        Tuple<Tail...>::print();
    }
};

void variadicTemplates() {
    cout << "\n=== VARIADIC TEMPLATES ===" << endl;

    print(1, 2.5, "hello", 'c', true);

    cout << "sum(1, 2, 3, 4, 5) = " << sum(1, 2, 3, 4, 5) << endl;
    cout << "multiply(2, 3, 4) = " << multiply(2, 3, 4) << endl;

    Tuple<int, double, string> t(42, 3.14, "test");
    t.print();
}

// =========================
// SFINAE (Substitution Failure Is Not An Error)
// =========================

// Enable if type has size() method
template<typename T>
auto getSize(const T& container) -> decltype(container.size()) {
    return container.size();
}

// Fallback for types without size()
template<typename T>
size_t getSize(...) {
    return 0;
}

// Using enable_if
template<typename T>
typename enable_if<is_integral<T>::value, T>::type
square(T value) {
    return value * value;
}

template<typename T>
typename enable_if<is_floating_point<T>::value, T>::type
square(T value) {
    return value * value;
}

// Modern C++20 approach with concepts (shown earlier in BasicControlFlows.cpp)

void sfinaeExamples() {
    cout << "\n=== SFINAE EXAMPLES ===" << endl;

    vector<int> vec = {1, 2, 3, 4, 5};
    cout << "Vector size: " << getSize(vec) << endl;

    int x = 42;
    cout << "Int 'size': " << getSize(x) << endl;

    cout << "square(5) = " << square(5) << endl;
    cout << "square(3.14) = " << square(3.14) << endl;
}

// =========================
// TYPE TRAITS
// =========================

template<typename T>
void analyzeType(T value) {
    cout << "\n--- Type Analysis ---" << endl;
    cout << "is_integral: " << is_integral<T>::value << endl;
    cout << "is_floating_point: " << is_floating_point<T>::value << endl;
    cout << "is_pointer: " << is_pointer<T>::value << endl;
    cout << "is_reference: " << is_reference<T>::value << endl;
    cout << "is_const: " << is_const<T>::value << endl;
    cout << "is_class: " << is_class<T>::value << endl;
    cout << "is_polymorphic: " << is_polymorphic<T>::value << endl;
}

class MyClass {
    virtual void foo() {}
};

void typeTraits() {
    cout << "\n=== TYPE TRAITS ===" << endl;

    analyzeType(42);
    analyzeType(3.14);

    int* ptr = nullptr;
    analyzeType(ptr);

    MyClass obj;
    analyzeType(obj);

    // Type transformations
    cout << "\n--- Type Transformations ---" << endl;
    using T1 = int;
    using T2 = remove_const<const int>::type;
    using T3 = add_pointer<int>::type;
    using T4 = remove_reference<int&>::type;

    cout << "is_same<int, T1>: " << is_same<int, T1>::value << endl;
    cout << "is_same<int, T2>: " << is_same<int, T2>::value << endl;
    cout << "is_same<int*, T3>: " << is_same<int*, T3>::value << endl;
    cout << "is_same<int, T4>: " << is_same<int, T4>::value << endl;
}

// =========================
// TAG DISPATCHING
// =========================

// Tags for different iterator categories
struct input_iterator_tag {};
struct random_access_iterator_tag {};

// Implementation for input iterator
template<typename Iterator>
void advance_impl(Iterator& it, int n, input_iterator_tag) {
    cout << "Advancing input iterator (slow)" << endl;
    for (int i = 0; i < n; i++) {
        ++it;
    }
}

// Implementation for random access iterator
template<typename Iterator>
void advance_impl(Iterator& it, int n, random_access_iterator_tag) {
    cout << "Advancing random access iterator (fast)" << endl;
    it += n;
}

// Main interface using tag dispatching
template<typename Iterator, typename Tag>
void advance(Iterator& it, int n, Tag tag) {
    advance_impl(it, n, tag);
}

void tagDispatching() {
    cout << "\n=== TAG DISPATCHING ===" << endl;

    vector<int> vec = {1, 2, 3, 4, 5};
    auto it1 = vec.begin();
    advance(it1, 2, random_access_iterator_tag{});

    auto it2 = vec.begin();
    advance(it2, 2, input_iterator_tag{});
}

// =========================
// TEMPLATE TEMPLATE PARAMETERS
// =========================

template<typename T, template<typename, typename> class Container>
class Stack {
    Container<T, allocator<T>> data;

public:
    void push(const T& value) {
        data.push_back(value);
    }

    T pop() {
        T value = data.back();
        data.pop_back();
        return value;
    }

    bool empty() const {
        return data.empty();
    }

    size_t size() const {
        return data.size();
    }
};

void templateTemplateParameters() {
    cout << "\n=== TEMPLATE TEMPLATE PARAMETERS ===" << endl;

    Stack<int, vector> stack;
    stack.push(10);
    stack.push(20);
    stack.push(30);

    cout << "Stack size: " << stack.size() << endl;
    cout << "Popping: " << stack.pop() << endl;
    cout << "Popping: " << stack.pop() << endl;
}

// =========================
// NON-TYPE TEMPLATE PARAMETERS
// =========================

template<typename T, size_t N>
class FixedArray {
    T data[N];

public:
    constexpr size_t size() const { return N; }

    T& operator[](size_t index) {
        return data[index];
    }

    const T& operator[](size_t index) const {
        return data[index];
    }
};

void nonTypeTemplateParameters() {
    cout << "\n=== NON-TYPE TEMPLATE PARAMETERS ===" << endl;

    FixedArray<int, 5> arr;
    for (size_t i = 0; i < arr.size(); i++) {
        arr[i] = i * 10;
    }

    cout << "Array elements: ";
    for (size_t i = 0; i < arr.size(); i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// =========================
// TEMPLATE ALIASES
// =========================

template<typename T>
using Vec = vector<T>;

template<typename T>
using PtrVec = vector<T*>;

template<typename Key, typename Value>
using Map = std::unordered_map<Key, Value>;

void templateAliases() {
    cout << "\n=== TEMPLATE ALIASES ===" << endl;

    Vec<int> v = {1, 2, 3, 4, 5};
    cout << "Vec size: " << v.size() << endl;

    int a = 10, b = 20, c = 30;
    PtrVec<int> pv = {&a, &b, &c};
    cout << "PtrVec size: " << pv.size() << endl;
}

// =========================
// EXPRESSION TEMPLATES (Advanced)
// =========================

template<typename E>
class VecExpression {
public:
    double operator[](size_t i) const {
        return static_cast<const E&>(*this)[i];
    }

    size_t size() const {
        return static_cast<const E&>(*this).size();
    }
};

class Vec3 : public VecExpression<Vec3> {
    array<double, 3> data;

public:
    Vec3(double x, double y, double z) : data{{x, y, z}} {}

    double operator[](size_t i) const { return data[i]; }
    size_t size() const { return 3; }

    // Enable assignment from any VecExpression
    template<typename E>
    Vec3& operator=(const VecExpression<E>& expr) {
        for (size_t i = 0; i < size(); i++) {
            data[i] = expr[i];
        }
        return *this;
    }

    void print() const {
        cout << "(" << data[0] << ", " << data[1] << ", " << data[2] << ")" << endl;
    }
};

template<typename E1, typename E2>
class VecSum : public VecExpression<VecSum<E1, E2>> {
    const E1& u;
    const E2& v;

public:
    VecSum(const E1& u, const E2& v) : u(u), v(v) {}

    double operator[](size_t i) const {
        return u[i] + v[i];
    }

    size_t size() const { return u.size(); }
};

template<typename E1, typename E2>
VecSum<E1, E2> operator+(const VecExpression<E1>& u, const VecExpression<E2>& v) {
    return VecSum<E1, E2>(static_cast<const E1&>(u), static_cast<const E2&>(v));
}

void expressionTemplates() {
    cout << "\n=== EXPRESSION TEMPLATES ===" << endl;

    Vec3 v1(1, 2, 3);
    Vec3 v2(4, 5, 6);
    Vec3 v3(7, 8, 9);

    Vec3 result(0, 0, 0);
    result = v1 + v2 + v3; // No temporary objects created!

    cout << "v1 + v2 + v3 = ";
    result.print();
}

// =========================
// MAIN FUNCTION
// =========================

void advancedTemplates() {
    templateBasics();
    templateSpecialization();
    variadicTemplates();
    sfinaeExamples();
    typeTraits();
    tagDispatching();
    templateTemplateParameters();
    nonTypeTemplateParameters();
    templateAliases();
    expressionTemplates();

    cout << "\n=== ALL ADVANCED TEMPLATE EXAMPLES COMPLETED ===" << endl;
}
