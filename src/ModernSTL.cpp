// Modern STL Features
// Algorithms, iterators, ranges, views, and containers
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <iterator>
#include <string>
#include <map>
#include <set>
#include <unordered_map>
#include <functional>
#include <optional>
#include <variant>
#include <any>

using namespace std;

// =========================
// STL ALGORITHMS
// =========================

void stlAlgorithms() {
    cout << "\n=== STL ALGORITHMS ===" << endl;

    vector<int> vec = {5, 2, 8, 1, 9, 3, 7, 4, 6};

    // Sort
    sort(vec.begin(), vec.end());
    cout << "Sorted: ";
    for (int n : vec) cout << n << " ";
    cout << endl;

    // Find
    auto it = find(vec.begin(), vec.end(), 7);
    if (it != vec.end()) {
        cout << "Found 7 at position: " << distance(vec.begin(), it) << endl;
    }

    // Binary search (requires sorted range)
    bool exists = binary_search(vec.begin(), vec.end(), 5);
    cout << "5 exists: " << exists << endl;

    // Transform
    vector<int> squared(vec.size());
    transform(vec.begin(), vec.end(), squared.begin(), [](int x) {
        return x * x;
    });
    cout << "Squared: ";
    for (int n : squared) cout << n << " ";
    cout << endl;

    // Accumulate
    int sum = accumulate(vec.begin(), vec.end(), 0);
    cout << "Sum: " << sum << endl;

    // Count if
    int evens = count_if(vec.begin(), vec.end(), [](int x) {
        return x % 2 == 0;
    });
    cout << "Even numbers: " << evens << endl;

    // Partition
    vector<int> vec2 = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    auto pivot = partition(vec2.begin(), vec2.end(), [](int x) {
        return x % 2 == 0;
    });
    cout << "Partitioned (evens first): ";
    for (int n : vec2) cout << n << " ";
    cout << endl;

    // Remove if (note: doesn't actually remove, returns new end)
    vector<int> vec3 = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    auto newEnd = remove_if(vec3.begin(), vec3.end(), [](int x) {
        return x % 2 == 0;
    });
    vec3.erase(newEnd, vec3.end());
    cout << "Removed evens: ";
    for (int n : vec3) cout << n << " ";
    cout << endl;

    // For each
    vector<int> vec4 = {1, 2, 3, 4, 5};
    for_each(vec4.begin(), vec4.end(), [](int& x) {
        x *= 2;
    });
    cout << "Doubled: ";
    for (int n : vec4) cout << n << " ";
    cout << endl;

    // Any of, all of, none of
    vector<int> vec5 = {2, 4, 6, 8};
    bool allEven = all_of(vec5.begin(), vec5.end(), [](int x) {
        return x % 2 == 0;
    });
    cout << "All even: " << allEven << endl;

    // Generate
    vector<int> vec6(5);
    int n = 0;
    generate(vec6.begin(), vec6.end(), [&n]() {
        return n++ * 10;
    });
    cout << "Generated: ";
    for (int x : vec6) cout << x << " ";
    cout << endl;
}

// =========================
// CUSTOM ITERATORS
// =========================

// Simple forward iterator
class RangeIterator {
    int current;

public:
    using iterator_category = forward_iterator_tag;
    using value_type = int;
    using difference_type = ptrdiff_t;
    using pointer = int*;
    using reference = int&;

    RangeIterator(int start) : current(start) {}

    int operator*() const { return current; }

    RangeIterator& operator++() {
        ++current;
        return *this;
    }

    RangeIterator operator++(int) {
        RangeIterator temp = *this;
        ++current;
        return temp;
    }

    bool operator==(const RangeIterator& other) const {
        return current == other.current;
    }

    bool operator!=(const RangeIterator& other) const {
        return !(*this == other);
    }
};

class Range {
    int start, end;

public:
    Range(int start, int end) : start(start), end(end) {}

    RangeIterator begin() const { return RangeIterator(start); }
    RangeIterator end() const { return RangeIterator(end); }
};

void customIterators() {
    cout << "\n=== CUSTOM ITERATORS ===" << endl;

    Range range(1, 11);
    cout << "Custom range: ";
    for (int n : range) {
        cout << n << " ";
    }
    cout << endl;
}

// =========================
// ITERATOR ADAPTORS
// =========================

void iteratorAdaptors() {
    cout << "\n=== ITERATOR ADAPTORS ===" << endl;

    vector<int> vec = {1, 2, 3, 4, 5};

    // Back inserter
    vector<int> dest;
    copy(vec.begin(), vec.end(), back_inserter(dest));
    cout << "Back inserted: ";
    for (int n : dest) cout << n << " ";
    cout << endl;

    // Reverse iterator
    cout << "Reversed: ";
    for (auto it = vec.rbegin(); it != vec.rend(); ++it) {
        cout << *it << " ";
    }
    cout << endl;

    // Move iterator
    vector<string> strings = {"hello", "world", "test"};
    vector<string> moved(make_move_iterator(strings.begin()),
                        make_move_iterator(strings.end()));
    cout << "Moved strings: ";
    for (const auto& s : moved) cout << s << " ";
    cout << endl;
}

// =========================
// CONTAINERS
// =========================

void modernContainers() {
    cout << "\n=== MODERN CONTAINERS ===" << endl;

    // unordered_map (hash map)
    unordered_map<string, int> scores;
    scores["Alice"] = 95;
    scores["Bob"] = 87;
    scores["Charlie"] = 92;

    cout << "Scores: ";
    for (const auto& [name, score] : scores) { // Structured binding
        cout << name << "=" << score << " ";
    }
    cout << endl;

    // multimap (allows duplicate keys)
    multimap<int, string> mm;
    mm.insert({1, "one"});
    mm.insert({1, "uno"});
    mm.insert({2, "two"});

    cout << "Multimap with key 1: ";
    auto range = mm.equal_range(1);
    for (auto it = range.first; it != range.second; ++it) {
        cout << it->second << " ";
    }
    cout << endl;

    // set operations
    set<int> set1 = {1, 2, 3, 4, 5};
    set<int> set2 = {4, 5, 6, 7, 8};

    vector<int> intersection;
    set_intersection(set1.begin(), set1.end(),
                     set2.begin(), set2.end(),
                     back_inserter(intersection));

    cout << "Intersection: ";
    for (int n : intersection) cout << n << " ";
    cout << endl;
}

// =========================
// OPTIONAL, VARIANT, ANY (C++17)
// =========================

optional<int> findValue(const vector<int>& vec, int target) {
    auto it = find(vec.begin(), vec.end(), target);
    if (it != vec.end()) {
        return *it;
    }
    return nullopt;
}

void optionalExample() {
    cout << "\n=== OPTIONAL (C++17) ===" << endl;

    vector<int> vec = {1, 2, 3, 4, 5};

    auto result1 = findValue(vec, 3);
    if (result1.has_value()) {
        cout << "Found: " << result1.value() << endl;
    }

    auto result2 = findValue(vec, 10);
    if (!result2) {
        cout << "Not found" << endl;
    }

    // Optional with value_or
    cout << "Value or default: " << result2.value_or(-1) << endl;
}

void variantExample() {
    cout << "\n=== VARIANT (C++17) ===" << endl;

    variant<int, double, string> var;

    var = 42;
    cout << "Holds int: " << holds_alternative<int>(var) << endl;
    cout << "Value: " << get<int>(var) << endl;

    var = 3.14;
    cout << "Holds double: " << holds_alternative<double>(var) << endl;
    cout << "Value: " << get<double>(var) << endl;

    var = "hello";
    cout << "Value: " << get<string>(var) << endl;

    // Visit variant
    visit([](auto&& arg) {
        cout << "Visited value: " << arg << endl;
    }, var);
}

void anyExample() {
    cout << "\n=== ANY (C++17) ===" << endl;

    any a = 42;
    cout << "Holds int: " << (a.type() == typeid(int)) << endl;
    cout << "Value: " << any_cast<int>(a) << endl;

    a = 3.14;
    cout << "Value: " << any_cast<double>(a) << endl;

    a = string("hello");
    cout << "Value: " << any_cast<string>(a) << endl;

    try {
        any_cast<int>(a); // Will throw
    } catch (const bad_any_cast& e) {
        cout << "Bad any_cast: " << e.what() << endl;
    }
}

// =========================
// FUNCTION OBJECTS AND BIND
// =========================

void functionObjects() {
    cout << "\n=== FUNCTION OBJECTS ===" << endl;

    // Lambda as function object
    auto add = [](int a, int b) { return a + b; };
    cout << "Lambda: " << add(5, 3) << endl;

    // std::function
    function<int(int, int)> func = add;
    cout << "std::function: " << func(10, 20) << endl;

    // Bind
    auto add10 = bind(add, placeholders::_1, 10);
    cout << "Bind result: " << add10(5) << endl;

    // Using with algorithms
    vector<int> vec = {1, 2, 3, 4, 5};
    transform(vec.begin(), vec.end(), vec.begin(),
              bind(multiplies<int>(), placeholders::_1, 2));
    cout << "Multiplied by 2: ";
    for (int n : vec) cout << n << " ";
    cout << endl;
}

// =========================
// NUMERIC ALGORITHMS
// =========================

void numericAlgorithms() {
    cout << "\n=== NUMERIC ALGORITHMS ===" << endl;

    vector<int> vec = {1, 2, 3, 4, 5};

    // Accumulate
    int sum = accumulate(vec.begin(), vec.end(), 0);
    cout << "Sum: " << sum << endl;

    // Inner product
    vector<int> vec2 = {5, 4, 3, 2, 1};
    int dotProduct = inner_product(vec.begin(), vec.end(), vec2.begin(), 0);
    cout << "Dot product: " << dotProduct << endl;

    // Partial sum
    vector<int> partialSums(vec.size());
    partial_sum(vec.begin(), vec.end(), partialSums.begin());
    cout << "Partial sums: ";
    for (int n : partialSums) cout << n << " ";
    cout << endl;

    // Adjacent difference
    vector<int> diffs(vec.size());
    adjacent_difference(vec.begin(), vec.end(), diffs.begin());
    cout << "Adjacent differences: ";
    for (int n : diffs) cout << n << " ";
    cout << endl;

    // Iota (fill with incrementing values)
    vector<int> iota_vec(10);
    iota(iota_vec.begin(), iota_vec.end(), 1);
    cout << "Iota: ";
    for (int n : iota_vec) cout << n << " ";
    cout << endl;
}

// =========================
// STRING ALGORITHMS
// =========================

void stringAlgorithms() {
    cout << "\n=== STRING ALGORITHMS ===" << endl;

    string str = "  hello world  ";

    // Trim left
    str.erase(str.begin(), find_if(str.begin(), str.end(), [](unsigned char ch) {
        return !isspace(ch);
    }));

    // Trim right
    str.erase(find_if(str.rbegin(), str.rend(), [](unsigned char ch) {
        return !isspace(ch);
    }).base(), str.end());

    cout << "Trimmed: '" << str << "'" << endl;

    // To uppercase
    string upper = str;
    transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
    cout << "Uppercase: " << upper << endl;

    // Count occurrences
    string text = "hello world, hello universe";
    auto count = 0;
    size_t pos = 0;
    while ((pos = text.find("hello", pos)) != string::npos) {
        count++;
        pos++;
    }
    cout << "Count of 'hello': " << count << endl;
}

// =========================
// RANGES (C++20 - shown as concept)
// =========================

void rangesExample() {
    cout << "\n=== RANGES CONCEPT (C++20) ===" << endl;

    // Note: Full ranges library might not be available
    // This demonstrates the concept

    vector<int> vec = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Traditional approach
    vector<int> evens;
    copy_if(vec.begin(), vec.end(), back_inserter(evens), [](int x) {
        return x % 2 == 0;
    });

    vector<int> doubled;
    transform(evens.begin(), evens.end(), back_inserter(doubled), [](int x) {
        return x * 2;
    });

    cout << "Evens doubled (traditional): ";
    for (int n : doubled) cout << n << " ";
    cout << endl;

    // With ranges (C++20), it would be:
    // auto result = vec | views::filter([](int x) { return x % 2 == 0; })
    //                   | views::transform([](int x) { return x * 2; });
}

// =========================
// MAIN FUNCTION
// =========================

void modernSTL() {
    stlAlgorithms();
    customIterators();
    iteratorAdaptors();
    modernContainers();
    optionalExample();
    variantExample();
    anyExample();
    functionObjects();
    numericAlgorithms();
    stringAlgorithms();
    rangesExample();

    cout << "\n=== ALL MODERN STL EXAMPLES COMPLETED ===" << endl;
}
