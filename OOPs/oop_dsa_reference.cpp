/*
===============================================================================
C++ OBJECT-ORIENTED PROGRAMMING (OOP) — DSA-FOCUSED REFERENCE
===============================================================================
Standard: C++17
Purpose : Learn the OOP concepts that are useful when implementing DSA,
          designing reusable data structures, and understanding C++ code.

Compile:
    g++ -std=c++17 -Wall -Wextra -Wpedantic oop_dsa_reference.cpp -o oop_demo

Run:
    ./oop_demo                 (Linux/macOS)
    .\oop_demo.exe             (Windows PowerShell)

IMPORTANT:
- Each section is a small, self-contained example.
- Read the comments, then modify the examples yourself.
- OOP is a tool for organising code; not every DSA problem needs classes.
===============================================================================
*/

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <algorithm>
#include <stdexcept>
using namespace std;

// -----------------------------------------------------------------------------
// 1. CLASS, OBJECT, DATA MEMBERS, MEMBER FUNCTIONS
// -----------------------------------------------------------------------------

class Student {
public:
    string name;       // data member / attribute
    int rollNumber;

    void introduce() const { // member function / method
        cout << name << " (roll " << rollNumber << ")\n";
    }
};

void section1_class_and_object() {
    Student s;              // s is an object (instance) of Student
    s.name = "Aarav";       // dot operator accesses public members
    s.rollNumber = 12;
    s.introduce();
}

// -----------------------------------------------------------------------------
// 2. ENCAPSULATION: KEEP DATA PRIVATE, CONTROL ACCESS THROUGH METHODS
// -----------------------------------------------------------------------------

class BankAccount {
private:
    double balance = 0.0;   // hidden implementation detail

public:
    void deposit(double amount) {
        if (amount <= 0) {
            throw invalid_argument("Deposit must be positive");
        }
        balance += amount;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) {
            return false;
        }
        balance -= amount;
        return true;
    }

    double getBalance() const {
        return balance;
    }
};

void section2_encapsulation() {
    BankAccount account;
    account.deposit(500);
    account.withdraw(120);
    cout << "Balance: " << account.getBalance() << '\n';

    // account.balance = 100000; // ERROR: balance is private
}

// -----------------------------------------------------------------------------
// 3. ACCESS SPECIFIERS
// -----------------------------------------------------------------------------

class AccessDemo {
public:
    int publicValue = 1;       // accessible wherever the object is visible

protected:
    int protectedValue = 2;   // accessible in this class and derived classes

private:
    int privateValue = 3;     // accessible only inside this class
};

// For class: default access is private.
// For struct: default access is public.
struct PublicByDefault {
    int value = 10;
};

// -----------------------------------------------------------------------------
// 4. CONSTRUCTORS: INITIALISE OBJECTS
// -----------------------------------------------------------------------------

class Point {
public:
    int x;
    int y;

    Point() : x(0), y(0) { }                 // default constructor
    Point(int xValue, int yValue)
        : x(xValue), y(yValue) { }           // parameterised constructor

    Point(const Point& other)                // copy constructor
        : x(other.x), y(other.y) { }

    void print() const {
        cout << '(' << x << ", " << y << ")\n";
    }
};

void section4_constructors() {
    Point origin;             // calls default constructor
    Point p(3, 4);            // calls parameterised constructor
    Point copy = p;           // calls copy constructor

    origin.print();
    p.print();
    copy.print();
}

// -----------------------------------------------------------------------------
// 5. CONSTRUCTOR OVERLOADING AND INITIALISER LISTS
// -----------------------------------------------------------------------------

class Box {
private:
    int width;
    int height;

public:
    Box() : Box(1, 1) { }                 // delegating constructor
    explicit Box(int side) : Box(side, side) { }
    Box(int w, int h) : width(w), height(h) { }

    int area() const {
        return width * height;
    }
};

void section5_constructor_overloading() {
    Box a;
    Box b(4);
    Box c(4, 5);
    cout << a.area() << ' ' << b.area() << ' ' << c.area() << '\n';
}

// -----------------------------------------------------------------------------
// 6. DESTRUCTOR AND OBJECT LIFETIME
// -----------------------------------------------------------------------------

class LifetimeDemo {
public:
    LifetimeDemo() {
        cout << "Object constructed\n";
    }

    ~LifetimeDemo() {
        cout << "Object destroyed\n";
    }
};

void section6_destructor() {
    LifetimeDemo local;
    cout << "Inside scope\n";
} // local's destructor runs automatically here

// -----------------------------------------------------------------------------
// 7. THIS POINTER
// -----------------------------------------------------------------------------

class Counter {
private:
    int value;

public:
    explicit Counter(int value) : value(value) { }

    Counter& increment() {
        this->value++;
        return *this; // current object; returning reference enables chaining
    }

    int get() const {
        return this->value;
    }
};

void section7_this_pointer() {
    Counter c(5);
    c.increment().increment();
    cout << c.get() << '\n'; // 7
}

// -----------------------------------------------------------------------------
// 8. STATIC DATA MEMBERS AND STATIC MEMBER FUNCTIONS
// -----------------------------------------------------------------------------

class NodeTracker {
private:
    inline static int created = 0; // C++17 inline static data member

public:
    NodeTracker() {
        ++created;
    }

    static int objectsCreated() {
        return created; // static function has no this pointer
    }
};

void section8_static_members() {
    NodeTracker a, b, c;
    cout << "Objects created: " << NodeTracker::objectsCreated() << '\n';
}

// -----------------------------------------------------------------------------
// 9. FRIEND FUNCTION (USE SPARINGLY)
// -----------------------------------------------------------------------------

class Coordinate {
private:
    int x;
    int y;

public:
    Coordinate(int xValue, int yValue) : x(xValue), y(yValue) { }

    friend void printCoordinate(const Coordinate& point);
};

void printCoordinate(const Coordinate& point) {
    // A friend function is not a member, but is allowed private access.
    cout << point.x << ", " << point.y << '\n';
}

void section9_friend() {
    Coordinate p(7, 9);
    printCoordinate(p);
}

// -----------------------------------------------------------------------------
// 10. INHERITANCE: REUSE AND EXTEND A BASE CLASS
// -----------------------------------------------------------------------------

class Person {
protected:
    string name;

public:
    explicit Person(string personName) : name(std::move(personName)) { }

    void sayName() const {
        cout << "Name: " << name << '\n';
    }
};

class Developer : public Person {
private:
    string language;

public:
    Developer(string personName, string programmingLanguage)
        : Person(std::move(personName)),
          language(std::move(programmingLanguage)) { }

    void work() const {
        cout << name << " writes " << language << '\n';
    }
};

void section10_inheritance() {
    Developer d("Nave", "C++");
    d.sayName();
    d.work();
}

// -----------------------------------------------------------------------------
// 11. TYPES OF INHERITANCE — SYNTAX OVERVIEW
// -----------------------------------------------------------------------------

class Base { public: void baseFunction() const { } };

class SingleDerived : public Base { };              // single inheritance
class AnotherBase { };
class MultipleDerived : public Base, public AnotherBase { }; // multiple
class Intermediate : public Base { };
class MultilevelDerived : public Intermediate { }; // multilevel

// Hierarchical: multiple derived classes inherit from the same base.
class DerivedA : public Base { };
class DerivedB : public Base { };

// -----------------------------------------------------------------------------
// 12. POLYMORPHISM: SAME INTERFACE, DIFFERENT BEHAVIOUR
//     A) COMPILE-TIME POLYMORPHISM: FUNCTION OVERLOADING
// -----------------------------------------------------------------------------

class Printer {
public:
    void print(int value) const {
        cout << "int: " << value << '\n';
    }

    void print(const string& value) const {
        cout << "string: " << value << '\n';
    }

    void print(double value) const {
        cout << "double: " << value << '\n';
    }
};

void section12a_overloading() {
    Printer p;
    p.print(10);
    p.print("hello");
    p.print(3.14);
}

// -----------------------------------------------------------------------------
// 13. OPERATOR OVERLOADING
// -----------------------------------------------------------------------------

class Vector2D {
public:
    int x, y;

    Vector2D(int xValue, int yValue) : x(xValue), y(yValue) { }

    Vector2D operator+(const Vector2D& other) const {
        return Vector2D(x + other.x, y + other.y);
    }
};

void section13_operator_overloading() {
    Vector2D a(2, 3), b(4, 5);
    Vector2D c = a + b;
    cout << c.x << ", " << c.y << '\n'; // 6, 8
}

// -----------------------------------------------------------------------------
// 14. RUN-TIME POLYMORPHISM: VIRTUAL FUNCTIONS AND OVERRIDING
// -----------------------------------------------------------------------------

class Shape {
public:
    virtual double area() const = 0; // pure virtual: makes Shape abstract

    virtual void describe() const {
        cout << "A shape\n";
    }

    virtual ~Shape() = default; // essential for safe deletion through base pointer
};

class Rectangle : public Shape {
private:
    double width;
    double height;

public:
    Rectangle(double w, double h) : width(w), height(h) { }

    double area() const override {
        return width * height;
    }

    void describe() const override {
        cout << "Rectangle\n";
    }
};

class Circle : public Shape {
private:
    double radius;

public:
    explicit Circle(double r) : radius(r) { }

    double area() const override {
        return 3.141592653589793 * radius * radius;
    }

    void describe() const override {
        cout << "Circle\n";
    }
};

void section14_runtime_polymorphism() {
    Rectangle rectangle(4, 5);
    Circle circle(2);

    Shape* shapes[] = { &rectangle, &circle };

    for (const Shape* shape : shapes) {
        shape->describe(); // selected using actual object type
        cout << "Area: " << shape->area() << '\n';
    }
}

// -----------------------------------------------------------------------------
// 15. ABSTRACTION
// -----------------------------------------------------------------------------

class DataStructure {
public:
    virtual void insert(int value) = 0;
    virtual bool contains(int value) const = 0;
    virtual ~DataStructure() = default;
};

// An abstract class describes an interface.
// A concrete derived class supplies the implementation.
class SimpleDataStore : public DataStructure {
private:
    vector<int> values;

public:
    void insert(int value) override {
        values.push_back(value);
    }

    bool contains(int value) const override {
        return find(values.begin(), values.end(), value) != values.end();
    }
};

void section15_abstraction() {
    SimpleDataStore store;
    store.insert(42);
    cout << boolalpha << store.contains(42) << '\n';
}

// -----------------------------------------------------------------------------
// 16. COMPOSITION: A CLASS CONTAINS OBJECTS OF OTHER CLASSES
//     Often preferable to inheritance when modelling "has-a" relationships.
// -----------------------------------------------------------------------------

class Engine {
public:
    void start() const {
        cout << "Engine started\n";
    }
};

class Car {
private:
    Engine engine; // Car has an Engine

public:
    void start() const {
        engine.start();
    }
};

void section16_composition() {
    Car car;
    car.start();
}

// -----------------------------------------------------------------------------
// 17. SHALLOW COPY VS DEEP COPY
//     Raw owning pointers require careful copy control.
// -----------------------------------------------------------------------------

class IntBuffer {
private:
    int* data;
    size_t length;

public:
    explicit IntBuffer(size_t n)
        : data(n ? new int[n]{} : nullptr), length(n) { }

    // Deep-copy constructor: allocate separate storage and copy elements.
    IntBuffer(const IntBuffer& other)
        : data(other.length ? new int[other.length] : nullptr),
          length(other.length) {
        copy(other.data, other.data + length, data);
    }

    // Deep-copy assignment: copy-and-swap style.
    IntBuffer& operator=(const IntBuffer& other) {
        if (this == &other) {
            return *this;
        }

        IntBuffer temp(other);
        swap(data, temp.data);
        swap(length, temp.length);
        return *this;
    }

    ~IntBuffer() {
        delete[] data;
    }

    int& operator[](size_t index) {
        if (index >= length) {
            throw out_of_range("IntBuffer index out of range");
        }
        return data[index];
    }

    const int& operator[](size_t index) const {
        if (index >= length) {
            throw out_of_range("IntBuffer index out of range");
        }
        return data[index];
    }

    size_t size() const {
        return length;
    }
};

void section17_deep_copy() {
    IntBuffer first(3);
    first[0] = 10;

    IntBuffer second = first; // separate allocation
    second[0] = 99;

    cout << first[0] << ' ' << second[0] << '\n'; // 10 99
}

// -----------------------------------------------------------------------------
// 18. RULE OF 3, RULE OF 5, RULE OF 0
// -----------------------------------------------------------------------------

/*
Rule of 3:
If a class manually manages a resource and needs one of:
    destructor, copy constructor, copy assignment
it commonly needs all three.

Rule of 5 (C++11 onwards):
Also consider:
    move constructor, move assignment

Rule of 0:
Prefer standard resource-managing types (vector, string, unique_ptr).
Then you often need to write none of these special functions.
*/

// A modern resource-owning class using vector follows Rule of 0.
class SafeBuffer {
private:
    vector<int> data;

public:
    explicit SafeBuffer(size_t n) : data(n, 0) { }

    int& operator[](size_t i) {
        return data.at(i);
    }

    size_t size() const {
        return data.size();
    }
};

void section18_rule_of_zero() {
    SafeBuffer a(3);
    a[0] = 42;

    SafeBuffer b = a; // vector handles correct copying
    b[0] = 99;

    cout << a[0] << ' ' << b[0] << '\n';
}

// -----------------------------------------------------------------------------
// 19. MOVE SEMANTICS: TRANSFER RESOURCES INSTEAD OF COPYING THEM
// -----------------------------------------------------------------------------

class MoveDemo {
private:
    vector<int> values;

public:
    explicit MoveDemo(vector<int> input) : values(std::move(input)) { }

    size_t size() const {
        return values.size();
    }
};

void section19_move_semantics() {
    vector<int> data = {1, 2, 3, 4};
    MoveDemo object(std::move(data));

    cout << "Object size: " << object.size() << '\n';
    // data remains valid, but its exact state after move is unspecified.
}

// -----------------------------------------------------------------------------
// 20. SMART POINTERS: OWNERSHIP AND AUTOMATIC RESOURCE MANAGEMENT
// -----------------------------------------------------------------------------

class Task {
public:
    explicit Task(string label) : label(std::move(label)) { }

    void run() const {
        cout << "Running " << label << '\n';
    }

private:
    string label;
};

void section20_smart_pointers() {
    // unique_ptr: one exclusive owner
    unique_ptr<Task> one = make_unique<Task>("unique task");
    one->run();

    // shared_ptr: shared ownership
    shared_ptr<Task> shared1 = make_shared<Task>("shared task");
    shared_ptr<Task> shared2 = shared1;

    cout << "Owners: " << shared1.use_count() << '\n';

    // weak_ptr: observes shared object without keeping it alive
    weak_ptr<Task> observer = shared1;
    if (auto locked = observer.lock()) {
        locked->run();
    }
}

// -----------------------------------------------------------------------------
// 21. CONST CORRECTNESS
// -----------------------------------------------------------------------------

class ReadOnlyArray {
private:
    vector<int> values;

public:
    explicit ReadOnlyArray(vector<int> v) : values(std::move(v)) { }

    int get(size_t index) const {
        return values.at(index);
    }

    size_t size() const {
        return values.size();
    }
};

void section21_const_correctness() {
    const ReadOnlyArray arr({10, 20, 30});
    cout << arr.get(1) << '\n'; // const objects can call const methods
}

// -----------------------------------------------------------------------------
// 22. TEMPLATES: GENERIC CLASSES AND FUNCTIONS
//     Extremely useful for reusable data structures.
// -----------------------------------------------------------------------------

template <typename T>
T getMaximum(const T& a, const T& b) {
    return (a < b) ? b : a;
}

template <typename T>
class Stack {
private:
    vector<T> data;

public:
    void push(const T& value) {
        data.push_back(value);
    }

    void push(T&& value) {
        data.push_back(std::move(value));
    }

    void pop() {
        if (data.empty()) {
            throw out_of_range("Cannot pop an empty stack");
        }
        data.pop_back();
    }

    T& top() {
        if (data.empty()) {
            throw out_of_range("Empty stack has no top");
        }
        return data.back();
    }

    const T& top() const {
        if (data.empty()) {
            throw out_of_range("Empty stack has no top");
        }
        return data.back();
    }

    bool empty() const {
        return data.empty();
    }

    size_t size() const {
        return data.size();
    }
};

void section22_templates() {
    cout << getMaximum(10, 20) << '\n';

    Stack<string> st;
    st.push("first");
    st.push("second");
    cout << st.top() << '\n';
}

// -----------------------------------------------------------------------------
// 23. NODE CLASSES: A DIRECT CONNECTION BETWEEN OOP AND DSA
// -----------------------------------------------------------------------------

struct ListNode {
    int value;
    ListNode* next;

    explicit ListNode(int x) : value(x), next(nullptr) { }
};

struct TreeNode {
    int value;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int x)
        : value(x), left(nullptr), right(nullptr) { }
};

void section23_nodes() {
    // A tiny linked list: 10 -> 20
    ListNode first(10);
    ListNode second(20);
    first.next = &second;

    for (ListNode* current = &first;
         current != nullptr;
         current = current->next) {
        cout << current->value << ' ';
    }
    cout << '\n';

    // A tiny binary tree:
    //       10
    //      left branch and right branch
    //     5     15
    TreeNode root(10);
    TreeNode left(5);
    TreeNode right(15);
    root.left = &left;
    root.right = &right;

    cout << root.value << ' '
         << root.left->value << ' '
         << root.right->value << '\n';

    // These nodes are stack objects. Their pointers are non-owning.
    // Do not delete them.
}

// -----------------------------------------------------------------------------
// 24. WHEN SHOULD YOU USE OOP IN DSA?
// -----------------------------------------------------------------------------

/*
Good examples:
- Linked list: Node / List classes
- Binary tree: TreeNode
- Graph: Graph class containing adjacency lists
- Trie: TrieNode / Trie
- Disjoint Set Union: DSU class with parent and size/rank arrays
- Segment tree: SegmentTree class
- LRU cache: a class combining a list and a hash map

But:
- A short array problem may need only vector<int>.
- A two-pointer problem rarely needs a custom class.
- Do not create classes just to make code look object-oriented.
*/

// Example: a small DSU (Disjoint Set Union / Union-Find) class.
class DSU {
private:
    vector<int> parent;
    vector<int> componentSize;

public:
    explicit DSU(int n) : parent(n), componentSize(n, 1) {
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // path compression
        }
        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) {
            return false;
        }

        if (componentSize[a] < componentSize[b]) {
            swap(a, b);
        }

        parent[b] = a;
        componentSize[a] += componentSize[b];
        return true;
    }

    bool connected(int a, int b) {
        return find(a) == find(b);
    }
};

void section24_dsa_class_example() {
    DSU dsu(5);
    dsu.unite(0, 1);
    dsu.unite(1, 2);

    cout << boolalpha << dsu.connected(0, 2) << '\n'; // true
    cout << dsu.connected(0, 4) << '\n';              // false
}

// -----------------------------------------------------------------------------
// 25. QUICK OOP VOCABULARY
// -----------------------------------------------------------------------------

/*
Class              : User-defined type / blueprint.
Object             : Instance of a class.
Encapsulation      : Bundle data and methods; control access.
Abstraction        : Expose essential interface, hide implementation details.
Inheritance        : Derive a new class from an existing class.
Polymorphism       : Same interface can have different behaviours.
Constructor        : Special member function that initialises an object.
Destructor         : Special member function called when object lifetime ends.
Overloading        : Same function/operator name with different signatures.
Overriding         : Derived class provides a new virtual-function implementation.
Virtual function   : Enables runtime dispatch through base pointer/reference.
Abstract class     : Class with at least one pure virtual function.
Interface          : Commonly represented by an abstract base class in C++.
Composition        : A class contains/owns objects of other classes.
Template           : Generic code parameterised by types/values.
RAII               : Resource lifetime is tied to object lifetime.
*/

// -----------------------------------------------------------------------------
// MAIN: RUN THE DEMONSTRATIONS
// -----------------------------------------------------------------------------

int main() {
    cout << "\n1. Class and object\n";
    section1_class_and_object();

    cout << "\n2. Encapsulation\n";
    section2_encapsulation();

    cout << "\n4. Constructors\n";
    section4_constructors();

    cout << "\n5. Constructor overloading\n";
    section5_constructor_overloading();

    cout << "\n6. Destructor and lifetime\n";
    section6_destructor();

    cout << "\n7. This pointer\n";
    section7_this_pointer();

    cout << "\n8. Static members\n";
    section8_static_members();

    cout << "\n9. Friend function\n";
    section9_friend();

    cout << "\n10. Inheritance\n";
    section10_inheritance();

    cout << "\n12. Function overloading\n";
    section12a_overloading();

    cout << "\n13. Operator overloading\n";
    section13_operator_overloading();

    cout << "\n14. Runtime polymorphism\n";
    section14_runtime_polymorphism();

    cout << "\n15. Abstraction\n";
    section15_abstraction();

    cout << "\n16. Composition\n";
    section16_composition();

    cout << "\n17. Deep copy\n";
    section17_deep_copy();

    cout << "\n18. Rule of Zero\n";
    section18_rule_of_zero();

    cout << "\n19. Move semantics\n";
    section19_move_semantics();

    cout << "\n20. Smart pointers\n";
    section20_smart_pointers();

    cout << "\n21. Const correctness\n";
    section21_const_correctness();

    cout << "\n22. Templates\n";
    section22_templates();

    cout << "\n23. Nodes in DSA\n";
    section23_nodes();

    cout << "\n24. DSU class example\n";
    section24_dsa_class_example();

    return 0;
}
