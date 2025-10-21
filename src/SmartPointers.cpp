// Smart Pointers in C++11/14/17
// Demonstrates unique_ptr, shared_ptr, weak_ptr, and custom deleters
#include <iostream>
#include <memory>
#include <vector>

using namespace std;

// Custom class for demonstration
class Resource {
public:
    int id;
    Resource(int id) : id(id) {
        cout << "Resource " << id << " acquired" << endl;
    }
    ~Resource() {
        cout << "Resource " << id << " released" << endl;
    }
    void use() {
        cout << "Using resource " << id << endl;
    }
};

// Custom deleter function
void customDeleter(Resource* ptr) {
    cout << "Custom deleter called for resource " << ptr->id << endl;
    delete ptr;
}

// Custom deleter lambda
auto lambdaDeleter = [](Resource* ptr) {
    cout << "Lambda deleter called for resource " << ptr->id << endl;
    delete ptr;
};

void uniquePtrExamples() {
    cout << "\n=== UNIQUE_PTR EXAMPLES ===" << endl;

    // Basic unique_ptr
    unique_ptr<Resource> ptr1(new Resource(1));
    ptr1->use();

    // Using make_unique (preferred, C++14)
    auto ptr2 = make_unique<Resource>(2);
    ptr2->use();

    // unique_ptr with array
    auto arrPtr = make_unique<int[]>(5);
    for (int i = 0; i < 5; i++) {
        arrPtr[i] = i * 10;
    }
    cout << "Array element 3: " << arrPtr[3] << endl;

    // Moving ownership (unique_ptr cannot be copied)
    unique_ptr<Resource> ptr3 = move(ptr1);
    if (!ptr1) {
        cout << "ptr1 is now null after move" << endl;
    }
    ptr3->use();

    // Custom deleter with unique_ptr
    unique_ptr<Resource, decltype(&customDeleter)> ptr4(new Resource(4), customDeleter);
    ptr4->use();

    // Lambda deleter
    unique_ptr<Resource, decltype(lambdaDeleter)> ptr5(new Resource(5), lambdaDeleter);
    ptr5->use();

    // Releasing ownership
    Resource* rawPtr = ptr2.release();
    cout << "Released raw pointer, resource id: " << rawPtr->id << endl;
    delete rawPtr; // We now own the memory

    // Reset to manage new object
    unique_ptr<Resource> ptr6 = make_unique<Resource>(6);
    ptr6.reset(new Resource(7)); // Old resource (6) is deleted
}

void sharedPtrExamples() {
    cout << "\n=== SHARED_PTR EXAMPLES ===" << endl;

    // Basic shared_ptr
    shared_ptr<Resource> sptr1 = make_shared<Resource>(10);
    cout << "Reference count: " << sptr1.use_count() << endl;

    // Sharing ownership
    {
        shared_ptr<Resource> sptr2 = sptr1;
        cout << "Reference count after copy: " << sptr1.use_count() << endl;

        shared_ptr<Resource> sptr3 = sptr1;
        cout << "Reference count with 3 owners: " << sptr1.use_count() << endl;

        sptr2->use();
    } // sptr2 and sptr3 go out of scope
    cout << "Reference count after scope: " << sptr1.use_count() << endl;

    // shared_ptr with custom deleter
    shared_ptr<Resource> sptr4(new Resource(11), customDeleter);

    // Aliasing constructor - shared_ptr that shares ownership but points to different object
    struct Container {
        Resource res;
        Container(int id) : res(id) {}
    };

    auto containerPtr = make_shared<Container>(12);
    shared_ptr<Resource> aliasPtr(containerPtr, &containerPtr->res);
    cout << "Container ref count: " << containerPtr.use_count() << endl;
    cout << "Alias ref count: " << aliasPtr.use_count() << endl;

    // Vector of shared_ptrs
    vector<shared_ptr<Resource>> resources;
    resources.push_back(make_shared<Resource>(13));
    resources.push_back(make_shared<Resource>(14));

    // Reset
    shared_ptr<Resource> sptr5 = make_shared<Resource>(15);
    cout << "Before reset, use_count: " << sptr5.use_count() << endl;
    sptr5.reset(); // Releases ownership
    cout << "After reset, sptr5 is null: " << (sptr5 == nullptr) << endl;
}

void weakPtrExamples() {
    cout << "\n=== WEAK_PTR EXAMPLES ===" << endl;

    // weak_ptr doesn't increase reference count
    weak_ptr<Resource> wptr1;

    {
        shared_ptr<Resource> sptr = make_shared<Resource>(20);
        cout << "shared_ptr use_count: " << sptr.use_count() << endl;

        wptr1 = sptr;
        cout << "After weak_ptr assignment, use_count: " << sptr.use_count() << endl;
        cout << "weak_ptr expired: " << wptr1.expired() << endl;

        // Lock weak_ptr to get shared_ptr
        if (auto locked = wptr1.lock()) {
            cout << "Locked weak_ptr, use_count: " << locked.use_count() << endl;
            locked->use();
        }
    } // sptr goes out of scope, resource is deleted

    cout << "After shared_ptr destroyed, weak_ptr expired: " << wptr1.expired() << endl;

    // Attempting to lock expired weak_ptr
    if (auto locked = wptr1.lock()) {
        locked->use();
    } else {
        cout << "Cannot lock expired weak_ptr" << endl;
    }
}

// Solving circular reference problem with weak_ptr
class Node {
public:
    int value;
    shared_ptr<Node> next;
    weak_ptr<Node> prev; // Use weak_ptr to break circular reference

    Node(int val) : value(val) {
        cout << "Node " << value << " created" << endl;
    }
    ~Node() {
        cout << "Node " << value << " destroyed" << endl;
    }
};

void circularReferenceExample() {
    cout << "\n=== CIRCULAR REFERENCE SOLUTION ===" << endl;

    auto node1 = make_shared<Node>(1);
    auto node2 = make_shared<Node>(2);

    node1->next = node2;
    node2->prev = node1; // weak_ptr doesn't create circular reference

    cout << "node1 use_count: " << node1.use_count() << endl;
    cout << "node2 use_count: " << node2.use_count() << endl;

    // Accessing prev through weak_ptr
    if (auto prevNode = node2->prev.lock()) {
        cout << "Previous node value: " << prevNode->value << endl;
    }
}

// Smart pointer with polymorphism
class Base {
public:
    virtual ~Base() {
        cout << "Base destructor" << endl;
    }
    virtual void display() {
        cout << "Base class" << endl;
    }
};

class Derived : public Base {
public:
    ~Derived() override {
        cout << "Derived destructor" << endl;
    }
    void display() override {
        cout << "Derived class" << endl;
    }
};

void polymorphismWithSmartPointers() {
    cout << "\n=== POLYMORPHISM WITH SMART POINTERS ===" << endl;

    unique_ptr<Base> ptr = make_unique<Derived>();
    ptr->display();

    // shared_ptr with polymorphism
    shared_ptr<Base> sptr = make_shared<Derived>();
    sptr->display();
}

// Factory function returning unique_ptr
unique_ptr<Resource> createResource(int id) {
    return make_unique<Resource>(id);
}

void smartPointerPatterns() {
    cout << "\n=== SMART POINTER PATTERNS ===" << endl;

    // Factory pattern with unique_ptr
    auto resource = createResource(30);
    resource->use();

    // Using get() to access raw pointer (use carefully)
    Resource* rawPtr = resource.get();
    cout << "Raw pointer access: " << rawPtr->id << endl;

    // Comparison operators
    auto ptr1 = make_unique<Resource>(31);
    auto ptr2 = make_unique<Resource>(32);

    cout << "ptr1 == ptr2: " << (ptr1 == ptr2) << endl;
    cout << "ptr1 != ptr2: " << (ptr1 != ptr2) << endl;

    // Boolean conversion
    unique_ptr<Resource> nullPtr;
    if (!nullPtr) {
        cout << "Pointer is null" << endl;
    }
    if (ptr1) {
        cout << "ptr1 is not null" << endl;
    }
}

void smartPointers() {
    uniquePtrExamples();
    sharedPtrExamples();
    weakPtrExamples();
    circularReferenceExample();
    polymorphismWithSmartPointers();
    smartPointerPatterns();

    cout << "\n=== ALL SMART POINTER EXAMPLES COMPLETED ===" << endl;
}
