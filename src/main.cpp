// Basic C++ Concepts
#include "BasicDataTypes.cpp"
#include "BasicControlFlows.cpp"
#include "BasicAbstractions.cpp"
#include "Threads.cpp"

// Advanced C++ Features
#include "SmartPointers.cpp"
#include "MoveSemantics.cpp"
#include "AdvancedTemplates.cpp"
#include "DesignPatterns.cpp"
#include "AdvancedConcurrency.cpp"
#include "ModernSTL.cpp"
#include "CompileTime.cpp"

// Practical Examples
#include "LRUCache.cpp"

#include <iostream>

using namespace std;

void printSeparator(const string& title) {
    cout << "\n\n";
    cout << "========================================" << endl;
    cout << "   " << title << endl;
    cout << "========================================" << endl;
}

int main() {
    cout << "========================================" << endl;
    cout << "   C++ Knowledge Repository" << endl;
    cout << "   Comprehensive C++ Patterns & Features" << endl;
    cout << "========================================" << endl;

    // Basic C++ Concepts
    printSeparator("BASIC DATA TYPES");
    basicDataTypes();

    printSeparator("BASIC CONTROL FLOWS");
    basicControlFlows();

    printSeparator("BASIC ABSTRACTIONS");
    basicAbstractions();

    printSeparator("BASIC THREADING");
    basicThreads();

    // Advanced C++ Features
    printSeparator("SMART POINTERS");
    smartPointers();

    printSeparator("MOVE SEMANTICS");
    moveSemantics();

    printSeparator("ADVANCED TEMPLATES");
    advancedTemplates();

    printSeparator("DESIGN PATTERNS");
    designPatterns();

    printSeparator("ADVANCED CONCURRENCY");
    advancedConcurrency();

    printSeparator("MODERN STL");
    modernSTL();

    printSeparator("COMPILE-TIME PROGRAMMING");
    compileTime();

    // Practical Examples
    printSeparator("LRU CACHE IMPLEMENTATION");
    lruDisplay();

    cout << "\n\n========================================" << endl;
    cout << "   All Examples Completed!" << endl;
    cout << "========================================\n" << endl;

    return 0;
}