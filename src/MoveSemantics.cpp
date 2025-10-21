// Move Semantics, Perfect Forwarding, and Rvalue References
// C++11 and beyond
#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <algorithm>

using namespace std;

// =========================
// LVALUE vs RVALUE BASICS
// =========================

void lvalueRvalueBasics() {
    cout << "\n=== LVALUE vs RVALUE BASICS ===" << endl;

    int x = 10;        // x is lvalue, 10 is rvalue
    int y = x;         // Both x and y are lvalues
    int z = x + y;     // z is lvalue, (x + y) is rvalue

    // Lvalue reference (can only bind to lvalues)
    int& lref = x;     // OK
    // int& lref2 = 10;   // ERROR: cannot bind to rvalue

    // Const lvalue reference (can bind to both)
    const int& clref = x;    // OK
    const int& clref2 = 10;  // OK (lifetime extension)

    // Rvalue reference (can bind to rvalues)
    int&& rref = 10;          // OK
    int&& rref2 = x + y;      // OK
    // int&& rref3 = x;       // ERROR: cannot bind to lvalue

    // std::move converts lvalue to rvalue
    int&& rref4 = std::move(x); // OK

    cout << "lvalue: " << x << endl;
    cout << "rvalue ref: " << rref << endl;
    cout << "moved lvalue as rvalue: " << rref4 << endl;
}

// =========================
// MOVE CONSTRUCTOR & ASSIGNMENT
// =========================

class Buffer {
private:
    int* data;
    size_t size;

public:
    // Constructor
    Buffer(size_t size) : size(size), data(new int[size]) {
        cout << "Constructor: allocating " << size << " ints" << endl;
        for (size_t i = 0; i < size; i++) {
            data[i] = i;
        }
    }

    // Destructor
    ~Buffer() {
        cout << "Destructor: freeing memory" << endl;
        delete[] data;
    }

    // Copy constructor (deep copy)
    Buffer(const Buffer& other) : size(other.size), data(new int[other.size]) {
        cout << "Copy constructor: deep copy of " << size << " ints" << endl;
        copy(other.data, other.data + size, data);
    }

    // Copy assignment operator
    Buffer& operator=(const Buffer& other) {
        cout << "Copy assignment: deep copy of " << other.size << " ints" << endl;
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new int[size];
            copy(other.data, other.data + size, data);
        }
        return *this;
    }

    // Move constructor (steal resources)
    Buffer(Buffer&& other) noexcept : size(other.size), data(other.data) {
        cout << "Move constructor: stealing resources" << endl;
        other.data = nullptr;
        other.size = 0;
    }

    // Move assignment operator
    Buffer& operator=(Buffer&& other) noexcept {
        cout << "Move assignment: stealing resources" << endl;
        if (this != &other) {
            delete[] data;

            data = other.data;
            size = other.size;

            other.data = nullptr;
            other.size = 0;
        }
        return *this;
    }

    void print() const {
        if (data) {
            cout << "Buffer contents: ";
            for (size_t i = 0; i < min(size, size_t(5)); i++) {
                cout << data[i] << " ";
            }
            if (size > 5) cout << "...";
            cout << " (size: " << size << ")" << endl;
        } else {
            cout << "Buffer is empty (moved from)" << endl;
        }
    }

    size_t getSize() const { return size; }
};

void moveConstructorExample() {
    cout << "\n=== MOVE CONSTRUCTOR EXAMPLE ===" << endl;

    Buffer buf1(10);
    buf1.print();

    // Copy constructor (expensive)
    Buffer buf2 = buf1;
    buf2.print();

    // Move constructor (cheap) - using std::move
    Buffer buf3 = std::move(buf1);
    buf3.print();
    buf1.print(); // buf1 is now in valid but unspecified state

    cout << endl;
}

void moveAssignmentExample() {
    cout << "\n=== MOVE ASSIGNMENT EXAMPLE ===" << endl;

    Buffer buf1(10);
    Buffer buf2(5);

    cout << "\nBefore move assignment:" << endl;
    buf1.print();
    buf2.print();

    // Move assignment
    buf2 = std::move(buf1);

    cout << "\nAfter move assignment:" << endl;
    buf1.print();
    buf2.print();
}

// =========================
// RETURN VALUE OPTIMIZATION (RVO)
// =========================

Buffer createBuffer(size_t size) {
    return Buffer(size); // RVO: no copy, no move
}

void rvoExample() {
    cout << "\n=== RETURN VALUE OPTIMIZATION (RVO) ===" << endl;

    // Named Return Value Optimization (NRVO)
    Buffer buf = createBuffer(10);
    buf.print();
}

// =========================
// PERFECT FORWARDING
// =========================

// Function that forwards arguments perfectly
template<typename T>
void wrapper(T&& arg) {
    // std::forward preserves lvalue/rvalue nature
    processValue(std::forward<T>(arg));
}

void processValue(int& x) {
    cout << "Processing lvalue: " << x << endl;
}

void processValue(int&& x) {
    cout << "Processing rvalue: " << x << endl;
}

void perfectForwardingBasic() {
    cout << "\n=== PERFECT FORWARDING BASIC ===" << endl;

    int x = 10;
    processValue(x);          // Calls lvalue version
    processValue(20);         // Calls rvalue version

    // Using wrapper with perfect forwarding
    wrapper(x);               // Forwards as lvalue
    wrapper(30);              // Forwards as rvalue
}

// Template with variadic perfect forwarding
template<typename T, typename... Args>
unique_ptr<T> make_unique_custom(Args&&... args) {
    return unique_ptr<T>(new T(std::forward<Args>(args)...));
}

class Person {
public:
    string name;
    int age;

    Person(string n, int a) : name(std::move(n)), age(a) {
        cout << "Person created: " << name << ", " << age << endl;
    }
};

void perfectForwardingVariadic() {
    cout << "\n=== PERFECT FORWARDING VARIADIC ===" << endl;

    auto person = make_unique_custom<Person>("Alice", 30);

    string name = "Bob";
    auto person2 = make_unique_custom<Person>(name, 25); // Forwards lvalue
    auto person3 = make_unique_custom<Person>("Charlie", 35); // Forwards rvalue
}

// =========================
// UNIVERSAL REFERENCES
// =========================

template<typename T>
void universalRefExample(T&& param) {
    // T&& is universal reference only in template context
    // It can be lvalue ref or rvalue ref depending on argument

    if (is_lvalue_reference<T>::value) {
        cout << "Received lvalue reference" << endl;
    } else {
        cout << "Received rvalue reference" << endl;
    }
}

void universalReferences() {
    cout << "\n=== UNIVERSAL REFERENCES ===" << endl;

    int x = 10;
    universalRefExample(x);     // T deduced as int&
    universalRefExample(20);    // T deduced as int

    string str = "hello";
    universalRefExample(str);        // T deduced as string&
    universalRefExample(string("world")); // T deduced as string
}

// =========================
// MOVE SEMANTICS WITH STL
// =========================

void moveWithSTL() {
    cout << "\n=== MOVE SEMANTICS WITH STL ===" << endl;

    // Vector with move semantics
    vector<Buffer> buffers;

    cout << "Pushing buffer to vector:" << endl;
    buffers.push_back(Buffer(5)); // Temporary object, move constructor used

    cout << "\nCreating buffer and moving it:" << endl;
    Buffer buf(10);
    buffers.push_back(std::move(buf)); // Explicit move

    cout << "\nVector size: " << buffers.size() << endl;

    // Moving strings
    string s1 = "Hello, World!";
    string s2 = std::move(s1);
    cout << "s2: " << s2 << endl;
    cout << "s1 (moved from): " << s1 << " (size: " << s1.size() << ")" << endl;
}

// =========================
// MOVE-ONLY TYPES
// =========================

class MoveOnlyType {
private:
    unique_ptr<int> data;

public:
    MoveOnlyType(int val) : data(make_unique<int>(val)) {
        cout << "MoveOnlyType created with value: " << *data << endl;
    }

    // Delete copy constructor and copy assignment
    MoveOnlyType(const MoveOnlyType&) = delete;
    MoveOnlyType& operator=(const MoveOnlyType&) = delete;

    // Default move constructor and move assignment
    MoveOnlyType(MoveOnlyType&&) = default;
    MoveOnlyType& operator=(MoveOnlyType&&) = default;

    int getValue() const { return *data; }
};

MoveOnlyType createMoveOnly(int val) {
    return MoveOnlyType(val);
}

void moveOnlyTypes() {
    cout << "\n=== MOVE-ONLY TYPES ===" << endl;

    MoveOnlyType obj1 = createMoveOnly(42);
    cout << "obj1 value: " << obj1.getValue() << endl;

    // MoveOnlyType obj2 = obj1; // ERROR: copy is deleted
    MoveOnlyType obj2 = std::move(obj1); // OK: move is allowed
    cout << "obj2 value: " << obj2.getValue() << endl;

    vector<MoveOnlyType> vec;
    vec.push_back(createMoveOnly(10));
    vec.push_back(createMoveOnly(20));
    cout << "Vector of move-only types created" << endl;
}

// =========================
// REFERENCE COLLAPSING RULES
// =========================

void referenceCollapsing() {
    cout << "\n=== REFERENCE COLLAPSING RULES ===" << endl;
    cout << "& + &   -> &   (lvalue ref + lvalue ref = lvalue ref)" << endl;
    cout << "& + &&  -> &   (lvalue ref + rvalue ref = lvalue ref)" << endl;
    cout << "&& + &  -> &   (rvalue ref + lvalue ref = lvalue ref)" << endl;
    cout << "&& + && -> &&  (rvalue ref + rvalue ref = rvalue ref)" << endl;

    int x = 10;
    int& lref = x;

    // These demonstrate reference collapsing in action
    auto&& uref1 = x;           // int& && -> int&
    auto&& uref2 = 20;          // int&& && -> int&&
    auto&& uref3 = lref;        // int& && -> int&
}

// =========================
// PRACTICAL EXAMPLES
// =========================

class ResourceManager {
private:
    vector<Buffer> resources;

public:
    // Accept by value and move
    void addResource(Buffer buf) {
        resources.push_back(std::move(buf));
    }

    // Alternative: accept by rvalue reference
    void addResourceRvalue(Buffer&& buf) {
        resources.push_back(std::move(buf));
    }

    // Overload for lvalue and rvalue
    void addResourceOverload(const Buffer& buf) {
        cout << "Adding by copy (lvalue)" << endl;
        resources.push_back(buf);
    }

    void addResourceOverload(Buffer&& buf) {
        cout << "Adding by move (rvalue)" << endl;
        resources.push_back(std::move(buf));
    }

    size_t size() const { return resources.size(); }
};

void practicalExamples() {
    cout << "\n=== PRACTICAL EXAMPLES ===" << endl;

    ResourceManager manager;

    Buffer buf1(5);
    manager.addResourceOverload(buf1);              // Calls copy version
    manager.addResourceOverload(Buffer(10));        // Calls move version
    manager.addResourceOverload(std::move(buf1));   // Calls move version

    cout << "Total resources: " << manager.size() << endl;
}

// =========================
// MAIN FUNCTION
// =========================

void moveSemantics() {
    lvalueRvalueBasics();
    moveConstructorExample();
    moveAssignmentExample();
    rvoExample();
    perfectForwardingBasic();
    perfectForwardingVariadic();
    universalReferences();
    moveWithSTL();
    moveOnlyTypes();
    referenceCollapsing();
    practicalExamples();

    cout << "\n=== ALL MOVE SEMANTICS EXAMPLES COMPLETED ===" << endl;
}
