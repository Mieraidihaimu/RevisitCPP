// Design Patterns in Modern C++
// CRTP, Factory, Singleton, Observer, Strategy, PIMPL, and more
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <functional>
#include <map>

using namespace std;

// =========================
// CRTP (Curiously Recurring Template Pattern)
// =========================

// Base class using CRTP
template<typename Derived>
class Shape {
public:
    void draw() {
        static_cast<Derived*>(this)->drawImpl();
    }

    double area() {
        return static_cast<Derived*>(this)->areaImpl();
    }
};

class Circle : public Shape<Circle> {
    double radius;

public:
    Circle(double r) : radius(r) {}

    void drawImpl() {
        cout << "Drawing circle with radius " << radius << endl;
    }

    double areaImpl() {
        return 3.14159 * radius * radius;
    }
};

class Rectangle : public Shape<Rectangle> {
    double width, height;

public:
    Rectangle(double w, double h) : width(w), height(h) {}

    void drawImpl() {
        cout << "Drawing rectangle " << width << "x" << height << endl;
    }

    double areaImpl() {
        return width * height;
    }
};

void crtpExample() {
    cout << "\n=== CRTP PATTERN ===" << endl;

    Circle circle(5.0);
    circle.draw();
    cout << "Circle area: " << circle.area() << endl;

    Rectangle rect(4.0, 6.0);
    rect.draw();
    cout << "Rectangle area: " << rect.area() << endl;
}

// =========================
// SINGLETON PATTERN
// =========================

// Thread-safe singleton (C++11)
class Singleton {
private:
    Singleton() {
        cout << "Singleton instance created" << endl;
    }

    // Delete copy and move
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
    Singleton(Singleton&&) = delete;
    Singleton& operator=(Singleton&&) = delete;

public:
    static Singleton& getInstance() {
        static Singleton instance; // Thread-safe in C++11
        return instance;
    }

    void doSomething() {
        cout << "Singleton doing something" << endl;
    }
};

void singletonExample() {
    cout << "\n=== SINGLETON PATTERN ===" << endl;

    Singleton& s1 = Singleton::getInstance();
    s1.doSomething();

    Singleton& s2 = Singleton::getInstance();
    s2.doSomething();

    cout << "Same instance? " << (&s1 == &s2) << endl;
}

// =========================
// FACTORY PATTERN
// =========================

// Abstract product
class Animal {
public:
    virtual ~Animal() = default;
    virtual void speak() = 0;
    virtual string getType() = 0;
};

// Concrete products
class Dog : public Animal {
public:
    void speak() override {
        cout << "Woof! Woof!" << endl;
    }

    string getType() override {
        return "Dog";
    }
};

class Cat : public Animal {
public:
    void speak() override {
        cout << "Meow! Meow!" << endl;
    }

    string getType() override {
        return "Cat";
    }
};

class Bird : public Animal {
public:
    void speak() override {
        cout << "Tweet! Tweet!" << endl;
    }

    string getType() override {
        return "Bird";
    }
};

// Factory
class AnimalFactory {
public:
    enum class AnimalType {
        DOG,
        CAT,
        BIRD
    };

    static unique_ptr<Animal> createAnimal(AnimalType type) {
        switch (type) {
            case AnimalType::DOG:
                return make_unique<Dog>();
            case AnimalType::CAT:
                return make_unique<Cat>();
            case AnimalType::BIRD:
                return make_unique<Bird>();
            default:
                return nullptr;
        }
    }
};

// Modern factory with registration
class ModernAnimalFactory {
    using Creator = function<unique_ptr<Animal>()>;
    map<string, Creator> registry;

public:
    void registerAnimal(const string& type, Creator creator) {
        registry[type] = creator;
    }

    unique_ptr<Animal> create(const string& type) {
        auto it = registry.find(type);
        if (it != registry.end()) {
            return it->second();
        }
        return nullptr;
    }
};

void factoryExample() {
    cout << "\n=== FACTORY PATTERN ===" << endl;

    // Traditional factory
    auto dog = AnimalFactory::createAnimal(AnimalFactory::AnimalType::DOG);
    cout << "Created: " << dog->getType() << " - ";
    dog->speak();

    auto cat = AnimalFactory::createAnimal(AnimalFactory::AnimalType::CAT);
    cout << "Created: " << cat->getType() << " - ";
    cat->speak();

    // Modern factory with registration
    ModernAnimalFactory factory;
    factory.registerAnimal("dog", []() { return make_unique<Dog>(); });
    factory.registerAnimal("cat", []() { return make_unique<Cat>(); });
    factory.registerAnimal("bird", []() { return make_unique<Bird>(); });

    auto animal = factory.create("bird");
    if (animal) {
        cout << "Modern factory created: " << animal->getType() << " - ";
        animal->speak();
    }
}

// =========================
// OBSERVER PATTERN
// =========================

class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const string& message) = 0;
};

class Subject {
    vector<shared_ptr<Observer>> observers;
    string state;

public:
    void attach(shared_ptr<Observer> observer) {
        observers.push_back(observer);
    }

    void detach(shared_ptr<Observer> observer) {
        observers.erase(
            remove(observers.begin(), observers.end(), observer),
            observers.end()
        );
    }

    void setState(const string& newState) {
        state = newState;
        notify();
    }

    string getState() const {
        return state;
    }

private:
    void notify() {
        for (auto& observer : observers) {
            observer->update(state);
        }
    }
};

class ConcreteObserver : public Observer {
    string name;

public:
    ConcreteObserver(const string& name) : name(name) {}

    void update(const string& message) override {
        cout << "Observer " << name << " received: " << message << endl;
    }
};

void observerExample() {
    cout << "\n=== OBSERVER PATTERN ===" << endl;

    Subject subject;

    auto observer1 = make_shared<ConcreteObserver>("A");
    auto observer2 = make_shared<ConcreteObserver>("B");
    auto observer3 = make_shared<ConcreteObserver>("C");

    subject.attach(observer1);
    subject.attach(observer2);
    subject.attach(observer3);

    subject.setState("State 1");

    subject.detach(observer2);

    subject.setState("State 2");
}

// =========================
// STRATEGY PATTERN
// =========================

// Strategy interface
class SortStrategy {
public:
    virtual ~SortStrategy() = default;
    virtual void sort(vector<int>& data) = 0;
    virtual string getName() = 0;
};

// Concrete strategies
class BubbleSort : public SortStrategy {
public:
    void sort(vector<int>& data) override {
        cout << "Sorting using Bubble Sort" << endl;
        // Simplified implementation
        for (size_t i = 0; i < data.size(); i++) {
            for (size_t j = 0; j < data.size() - 1; j++) {
                if (data[j] > data[j + 1]) {
                    swap(data[j], data[j + 1]);
                }
            }
        }
    }

    string getName() override {
        return "BubbleSort";
    }
};

class QuickSort : public SortStrategy {
public:
    void sort(vector<int>& data) override {
        cout << "Sorting using Quick Sort" << endl;
        // Use STL sort as a stand-in for quicksort
        std::sort(data.begin(), data.end());
    }

    string getName() override {
        return "QuickSort";
    }
};

// Context
class Sorter {
    unique_ptr<SortStrategy> strategy;

public:
    void setStrategy(unique_ptr<SortStrategy> newStrategy) {
        strategy = move(newStrategy);
    }

    void performSort(vector<int>& data) {
        if (strategy) {
            cout << "Using strategy: " << strategy->getName() << endl;
            strategy->sort(data);
        }
    }
};

void strategyExample() {
    cout << "\n=== STRATEGY PATTERN ===" << endl;

    vector<int> data1 = {5, 2, 8, 1, 9};
    vector<int> data2 = {7, 3, 6, 4, 0};

    Sorter sorter;

    sorter.setStrategy(make_unique<BubbleSort>());
    sorter.performSort(data1);
    cout << "Result: ";
    for (int n : data1) cout << n << " ";
    cout << endl;

    sorter.setStrategy(make_unique<QuickSort>());
    sorter.performSort(data2);
    cout << "Result: ";
    for (int n : data2) cout << n << " ";
    cout << endl;
}

// =========================
// PIMPL IDIOM (Pointer to Implementation)
// =========================

// Forward declaration
class WidgetImpl;

class Widget {
    unique_ptr<WidgetImpl> pImpl;

public:
    Widget();
    ~Widget();

    void draw();
    void resize(int width, int height);
};

// Implementation class (hidden from header)
class WidgetImpl {
    int width, height;
    string name;

public:
    WidgetImpl() : width(100), height(100), name("Widget") {}

    void draw() {
        cout << "Drawing " << name << " (" << width << "x" << height << ")" << endl;
    }

    void resize(int w, int h) {
        width = w;
        height = h;
        cout << "Resized to " << width << "x" << height << endl;
    }
};

Widget::Widget() : pImpl(make_unique<WidgetImpl>()) {}
Widget::~Widget() = default;

void Widget::draw() {
    pImpl->draw();
}

void Widget::resize(int width, int height) {
    pImpl->resize(width, height);
}

void pimplExample() {
    cout << "\n=== PIMPL IDIOM ===" << endl;

    Widget widget;
    widget.draw();
    widget.resize(200, 150);
    widget.draw();
}

// =========================
// BUILDER PATTERN
// =========================

class Pizza {
    string dough;
    string sauce;
    string topping;

public:
    void setDough(const string& d) { dough = d; }
    void setSauce(const string& s) { sauce = s; }
    void setTopping(const string& t) { topping = t; }

    void show() const {
        cout << "Pizza with " << dough << " dough, "
             << sauce << " sauce, and " << topping << " topping" << endl;
    }
};

class PizzaBuilder {
protected:
    unique_ptr<Pizza> pizza;

public:
    PizzaBuilder() : pizza(make_unique<Pizza>()) {}

    virtual ~PizzaBuilder() = default;

    virtual void buildDough() = 0;
    virtual void buildSauce() = 0;
    virtual void buildTopping() = 0;

    unique_ptr<Pizza> getPizza() {
        return move(pizza);
    }
};

class HawaiianPizzaBuilder : public PizzaBuilder {
public:
    void buildDough() override {
        pizza->setDough("cross");
    }

    void buildSauce() override {
        pizza->setSauce("mild");
    }

    void buildTopping() override {
        pizza->setTopping("ham and pineapple");
    }
};

class SpicyPizzaBuilder : public PizzaBuilder {
public:
    void buildDough() override {
        pizza->setDough("pan baked");
    }

    void buildSauce() override {
        pizza->setSauce("hot");
    }

    void buildTopping() override {
        pizza->setTopping("pepperoni and jalapeño");
    }
};

class Cook {
public:
    unique_ptr<Pizza> makePizza(PizzaBuilder& builder) {
        builder.buildDough();
        builder.buildSauce();
        builder.buildTopping();
        return builder.getPizza();
    }
};

void builderExample() {
    cout << "\n=== BUILDER PATTERN ===" << endl;

    Cook cook;

    HawaiianPizzaBuilder hawaiianBuilder;
    auto hawaiianPizza = cook.makePizza(hawaiianBuilder);
    hawaiianPizza->show();

    SpicyPizzaBuilder spicyBuilder;
    auto spicyPizza = cook.makePizza(spicyBuilder);
    spicyPizza->show();
}

// =========================
// ADAPTER PATTERN
// =========================

// Existing interface
class LegacyPrinter {
public:
    void printLegacy(const string& text) {
        cout << "[Legacy] " << text << endl;
    }
};

// Target interface
class ModernPrinter {
public:
    virtual ~ModernPrinter() = default;
    virtual void print(const string& text) = 0;
};

// Adapter
class PrinterAdapter : public ModernPrinter {
    LegacyPrinter legacyPrinter;

public:
    void print(const string& text) override {
        legacyPrinter.printLegacy(text);
    }
};

void adapterExample() {
    cout << "\n=== ADAPTER PATTERN ===" << endl;

    unique_ptr<ModernPrinter> printer = make_unique<PrinterAdapter>();
    printer->print("Hello from modern interface!");
}

// =========================
// MAIN FUNCTION
// =========================

void designPatterns() {
    crtpExample();
    singletonExample();
    factoryExample();
    observerExample();
    strategyExample();
    pimplExample();
    builderExample();
    adapterExample();

    cout << "\n=== ALL DESIGN PATTERN EXAMPLES COMPLETED ===" << endl;
}
