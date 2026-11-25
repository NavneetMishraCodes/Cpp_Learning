// ============================================================================
// C++ STL REFERENCE — C++17
// A practical, corrected reference covering the core STL topics in the notes.
// Compile: g++ -std=c++17 -Wall -Wextra -Wpedantic complete_stl_reference.cpp -o stl
// Run (PowerShell): .\stl.exe
// ============================================================================

#include <algorithm>
#include <array>
#include <bitset>
#include <cmath>
#include <deque>
#include <forward_list>
#include <functional>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

// ---------------------------------------------------------------------------
// 1. BASIC FUNCTIONS
// ---------------------------------------------------------------------------
void printMessage() {
    cout << "Hello, STL!\n";
}

int sum(int a, int b) {
    return a + b;
}

// ---------------------------------------------------------------------------
// 2. PAIRS AND TUPLES
// ---------------------------------------------------------------------------
void explainPairAndTuple() {
    pair<int, int> p{1, 3};
    cout << "Pair: " << p.first << ' ' << p.second << '\n';

    pair<int, pair<int, int>> nested{1, {3, 4}};
    cout << "Nested pair: " << nested.first << ' '
         << nested.second.first << ' ' << nested.second.second << '\n';

    pair<int, int> arr[] = {{1, 2}, {2, 5}, {5, 1}};
    cout << "Second pair's second value: " << arr[1].second << '\n';

    tuple<int, string, double> t{7, "Nave", 9.5};
    cout << "Tuple: " << get<0>(t) << ' ' << get<1>(t) << ' '
         << get<2>(t) << '\n';

    // C++17 structured bindings:
    auto [key, value] = p;
    cout << "Structured binding: " << key << ' ' << value << '\n';
}

// ---------------------------------------------------------------------------
// 3. VECTOR — dynamic array; contiguous storage; random-access iterators
// ---------------------------------------------------------------------------
void explainVector() {
    vector<int> v;
    v.push_back(10);       // Insert an existing value / temporary
    v.emplace_back(20);    // Construct an element at the end
    v.emplace_back(30);

    vector<pair<int, int>> pairs;
    pairs.push_back({1, 2});
    pairs.emplace_back(3, 4);

    vector<int> filled(5, 100); // {100, 100, 100, 100, 100}
    vector<int> zeros(5);       // Five value-initialized ints: all zero
    vector<int> copied(filled); // Copy construction
    (void)zeros;
    (void)copied;

    // Access
    cout << "v[0]: " << v[0] << ", front: " << v.front()
         << ", back: " << v.back() << '\n';
    cout << "size: " << v.size() << ", capacity: " << v.capacity() << '\n';

    // Iterators
    vector<int>::iterator it = v.begin();
    if (it != v.end()) {
        cout << "First through iterator: " << *it << '\n';
        ++it;
        if (it != v.end()) cout << "Second: " << *it << '\n';
    }

    for (auto iter = v.begin(); iter != v.end(); ++iter)
        cout << *iter << ' ';
    cout << '\n';

    for (const auto& x : v) cout << x << ' ';
    cout << '\n';

    // Insert at an iterator position. begin() + index works for vector.
    v.insert(v.begin() + 1, 15);
    v.insert(v.begin() + 1, 2, 12); // Insert two copies of 12
    vector<int> extra{7, 8};
    v.insert(v.begin(), extra.begin(), extra.end());

    // Erase one element / a half-open range [first, last).
    if (v.size() > 1) v.erase(v.begin() + 1);
    if (v.size() >= 3) v.erase(v.begin() + 1, v.begin() + 3);

    // Remove all occurrences of a value: erase-remove idiom (C++17).
    vector<int> values{1, 2, 3, 2, 4, 2};
    values.erase(remove(values.begin(), values.end(), 2), values.end());

    v.pop_back();                 // Requires non-empty vector
    v.reserve(100);               // Reserve capacity; does not change size
    v.resize(5);                  // Change size; new ints are zero-initialized
    v.resize(7, -1);              // New elements get -1
    cout << "size after resize: " << v.size()
         << ", capacity: " << v.capacity() << '\n';

    vector<int> a{1, 2}, b{3, 4};
    a.swap(b);
    a.clear();
    cout << "a empty? " << boolalpha << a.empty() << '\n';
}

// ---------------------------------------------------------------------------
// 4. LIST — doubly linked list; bidirectional iterators; no iterator + n
// ---------------------------------------------------------------------------
void explainList() {
    list<int> ls{2, 4};
    ls.push_front(5);
    ls.emplace_front(1);
    ls.push_back(6);

    // To reach the second element, advance an iterator.
    auto it = ls.begin();
    advance(it, 1);
    ls.insert(it, 99); // Insert before the second element

    // Erase the second element safely.
    auto eraseIt = next(ls.begin(), 1);
    ls.erase(eraseIt);

    ls.sort();       // list has its own sort; std::sort does not work on list
    ls.reverse();

    for (const auto& x : ls) cout << x << ' ';
    cout << '\n';

    // Other useful operations: front, back, pop_front, pop_back,
    // remove(value), unique(), merge(), splice(), size(), clear(), swap().
}

// ---------------------------------------------------------------------------
// 5. FORWARD_LIST — singly linked list
// ---------------------------------------------------------------------------
void explainForwardList() {
    forward_list<int> fl{2, 3};
    fl.push_front(1);
    fl.insert_after(fl.begin(), 10); // Insert after first element
    fl.remove(3);
    for (int x : fl) cout << x << ' ';
    cout << '\n';
}

// ---------------------------------------------------------------------------
// 6. DEQUE — double-ended queue; random-access iterators
// ---------------------------------------------------------------------------
void explainDeque() {
    deque<int> dq;
    dq.push_back(1);
    dq.emplace_back(2);
    dq.push_front(0);
    dq.emplace_front(-1);

    cout << "front: " << dq.front() << ", back: " << dq.back() << '\n';
    dq.pop_back();
    dq.pop_front();

    if (dq.size() > 1) dq.insert(dq.begin() + 1, 99);
    for (int x : dq) cout << x << ' ';
    cout << '\n';
}

// ---------------------------------------------------------------------------
// 7. STACK — LIFO; access only through top()
// ---------------------------------------------------------------------------
void explainStack() {
    stack<int> st;
    st.push(1);
    st.push(2);
    st.emplace(3);

    if (!st.empty()) {
        cout << "stack top: " << st.top() << '\n';
        st.pop(); // Removes top; returns void
    }
    cout << "stack size: " << st.size() << '\n';

    stack<int> other;
    st.swap(other);
    // Typical push, pop and top complexity: O(1).
}

// ---------------------------------------------------------------------------
// 8. QUEUE — FIFO; access through front() and back()
// ---------------------------------------------------------------------------
void explainQueue() {
    queue<int> q;
    q.push(1);
    q.push(2);
    q.push(4);

    q.back() += 5; // Last element becomes 9
    cout << "queue front: " << q.front()
         << ", back: " << q.back() << '\n';
    q.pop();
    cout << "new front: " << q.front() << '\n';
    // Typical push, pop, front and back complexity: O(1).
}

// ---------------------------------------------------------------------------
// 9. PRIORITY QUEUE — heap; max-heap by default
// ---------------------------------------------------------------------------
void explainPriorityQueue() {
    priority_queue<int> maxHeap;
    maxHeap.push(5);
    maxHeap.push(2);
    maxHeap.push(8);
    maxHeap.emplace(10);
    cout << "max-heap top: " << maxHeap.top() << '\n'; // 10
    maxHeap.pop();

    // Min-heap: greater<int> makes the smallest element the top.
    priority_queue<int, vector<int>, greater<int>> minHeap;
    minHeap.push(5);
    minHeap.push(2);
    minHeap.push(8);
    minHeap.emplace(10);
    cout << "min-heap top: " << minHeap.top() << '\n'; // 2

    // push: O(log N), top: O(1), pop: O(log N).
}

// ---------------------------------------------------------------------------
// 10. SET — unique keys, sorted ascending; typically a balanced tree
// ---------------------------------------------------------------------------
void explainSet() {
    set<int> st{1, 2, 2, 4, 3}; // Duplicate 2 is stored only once

    auto it = st.find(3);
    if (it != st.end()) cout << "Found: " << *it << '\n';

    cout << "contains 6? " << st.count(6) << '\n'; // 0 or 1
    st.erase(4); // Erase by key

    auto first = st.find(1);
    auto last = st.find(3);
    if (first != st.end() && last != st.end())
        st.erase(first, last); // Erases [first, last), not including last

    auto lb = st.lower_bound(3); // First element >= 3
    auto ub = st.upper_bound(3); // First element > 3
    (void)lb;
    (void)ub;

    for (int x : st) cout << x << ' ';
    cout << '\n';
    // find/insert/erase by key/lower_bound/upper_bound: O(log N).
}

// ---------------------------------------------------------------------------
// 11. MULTISET — sorted keys; duplicates allowed
// ---------------------------------------------------------------------------
void explainMultiset() {
    multiset<int> ms{1, 1, 1, 2, 3};
    cout << "number of ones: " << ms.count(1) << '\n';

    ms.erase(1); // Erases ALL occurrences of key 1
    auto it = ms.find(2);
    if (it != ms.end()) ms.erase(it); // Erases only this one occurrence

    for (int x : ms) cout << x << ' ';
    cout << '\n';
}

// ---------------------------------------------------------------------------
// 12. UNORDERED_SET — unique keys; hash table; no sorted order
// ---------------------------------------------------------------------------
void explainUnorderedSet() {
    unordered_set<int> us{4, 1, 2, 2, 3};
    us.insert(5);
    if (us.find(3) != us.end()) cout << "3 exists\n";
    cout << "size: " << us.size() << '\n';
    // Average search/insert/erase: O(1); worst case: O(N).
    // lower_bound() and upper_bound() are not provided.
}

// ---------------------------------------------------------------------------
// 13. MAP — unique keys, sorted by key; stores key-value pairs
// ---------------------------------------------------------------------------
void explainMap() {
    map<int, int> mp;
    mp[1] = 2;             // Key 1 -> value 2; [] inserts if absent
    mp.emplace(3, 1);
    mp.insert({2, 4});
    mp[4] = 0;

    map<int, pair<int, int>> mp2;
    mp2[1] = {10, 20};

    map<pair<int, int>, int> mp3;
    mp3[{2, 3}] = 10;

    cout << "map contents:\n";
    for (const auto& [key, value] : mp) // C++17 structured bindings
        cout << key << " -> " << value << '\n';

    auto it = mp.find(3);
    if (it != mp.end()) cout << "value at key 3: " << it->second << '\n';

    // at() throws out_of_range if key is absent; it does not insert.
    if (mp.find(5) != mp.end()) cout << mp.at(5) << '\n';

    cout << "lower_bound(3): " << mp.lower_bound(3)->first << '\n';
    // find/insert/erase by key/lower_bound/upper_bound: O(log N).
}

// ---------------------------------------------------------------------------
// 14. MULTIMAP — sorted keys; duplicate keys allowed
// ---------------------------------------------------------------------------
void explainMultimap() {
    multimap<int, string> mm;
    mm.emplace(1, "first");
    mm.emplace(1, "another value for key 1");
    mm.emplace(2, "key 2");

    auto range = mm.equal_range(1);
    for (auto it = range.first; it != range.second; ++it)
        cout << it->first << " -> " << it->second << '\n';
}

// ---------------------------------------------------------------------------
// 15. UNORDERED_MAP — unique keys; hash table; no sorted order
// ---------------------------------------------------------------------------
void explainUnorderedMap() {
    unordered_map<string, int> frequency;
    frequency["apple"]++;
    frequency["banana"] += 2;
    frequency.emplace("orange", 3);

    for (const auto& [key, value] : frequency)
        cout << key << " -> " << value << '\n';

    if (frequency.find("apple") != frequency.end())
        cout << "apple count: " << frequency.at("apple") << '\n';

    // Average find/insert/erase: O(1); worst case: O(N).
    // Iteration order is unspecified; it is not guaranteed to be random.
}

// ---------------------------------------------------------------------------
// 16. ARRAY, BITSET AND STRING
// ---------------------------------------------------------------------------
void explainArrayBitsetString() {
    array<int, 4> fixed{4, 3, 2, 1}; // Fixed size known at compile time
    sort(fixed.begin(), fixed.end());
    cout << "array: ";
    for (int x : fixed) cout << x << ' ';
    cout << '\n';

    bitset<8> bits(string("10110010"));
    cout << "bitset: " << bits << ", count of set bits: " << bits.count() << '\n';

    string s = "programming";
    cout << "substring: " << s.substr(0, 7) << '\n';
    cout << "find 'gram': " << s.find("gram") << '\n';
}

// ---------------------------------------------------------------------------
// 17. ITERATOR UTILITIES AND CATEGORIES
// ---------------------------------------------------------------------------
void explainIteratorUtilities() {
    vector<int> v{10, 20, 30, 40, 50};
    auto it = v.begin();

    advance(it, 2);              // Moves it forward by 2 positions
    cout << "advance: " << *it << '\n';
    cout << "next: " << *next(v.begin(), 3) << '\n';
    cout << "prev: " << *prev(v.end(), 2) << '\n';
    cout << "distance: " << distance(v.begin(), v.end()) << '\n';

    // Main iterator categories:
    // Input, Output, Forward, Bidirectional, Random Access, Contiguous (C++20).
    // vector/deque/array: random-access; list/map/set: bidirectional;
    // forward_list: forward. Iterator capabilities depend on the container.
}

// ---------------------------------------------------------------------------
// 18. STL ALGORITHMS
// Most algorithms work on iterator ranges [first, last).
// ---------------------------------------------------------------------------
void explainAlgorithms() {
    vector<int> v{5, 2, 8, 2, 1, 9};

    sort(v.begin(), v.end());
    cout << "ascending: ";
    for (int x : v) cout << x << ' ';
    cout << '\n';

    sort(v.begin(), v.end(), greater<int>()); // Descending comparator
    cout << "descending: ";
    for (int x : v) cout << x << ' ';
    cout << '\n';

    // Custom comparator: sort pairs by second value, then first value.
    vector<pair<int, int>> vp{{1, 5}, {2, 3}, {4, 3}};
    sort(vp.begin(), vp.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second < b.second;
        return a.first < b.first;
    });

    cout << "count of 2: " << count(v.begin(), v.end(), 2) << '\n';
    auto found = find(v.begin(), v.end(), 8);
    if (found != v.end()) cout << "found: " << *found << '\n';

    cout << "min: " << *min_element(v.begin(), v.end())
         << ", max: " << *max_element(v.begin(), v.end()) << '\n';
    cout << "sum: " << accumulate(v.begin(), v.end(), 0) << '\n';

    reverse(v.begin(), v.end());
    rotate(v.begin(), v.begin() + 2, v.end());

    // unique() removes consecutive duplicates logically; erase to shrink vector.
    vector<int> duplicates{1, 1, 2, 2, 2, 3, 1};
    sort(duplicates.begin(), duplicates.end());
    duplicates.erase(unique(duplicates.begin(), duplicates.end()), duplicates.end());

    // binary_search/lower_bound/upper_bound require a sorted range
    // (sorted according to the same ordering used by the search).
    vector<int> sorted{1, 2, 2, 4, 7, 9};
    cout << "binary search 4: " << binary_search(sorted.begin(), sorted.end(), 4) << '\n';
    cout << "lower bound index for 2: "
         << distance(sorted.begin(), lower_bound(sorted.begin(), sorted.end(), 2)) << '\n';
    cout << "upper bound index for 2: "
         << distance(sorted.begin(), upper_bound(sorted.begin(), sorted.end(), 2)) << '\n';

    // next_permutation: begin from sorted order to generate all permutations.
    string word = "123";
    do {
        cout << word << ' ';
    } while (next_permutation(word.begin(), word.end()));
    cout << '\n';

    // partition places elements satisfying the predicate before the others.
    vector<int> partitioned{1, 2, 3, 4, 5, 6};
    auto boundary = partition(partitioned.begin(), partitioned.end(),
                              [](int x) { return x % 2 == 0; });
    (void)boundary;

    // iota fills a range with consecutive values.
    vector<int> sequence(5);
    iota(sequence.begin(), sequence.end(), 10); // 10, 11, 12, 13, 14
}

// ---------------------------------------------------------------------------
// 19. NUMERIC UTILITIES (C++17)
// ---------------------------------------------------------------------------
void explainNumericUtilities() {
    cout << "gcd(12, 18): " << gcd(12, 18) << '\n';
    cout << "lcm(12, 18): " << lcm(12, 18) << '\n';
    cout << "abs(-9): " << abs(-9) << '\n';
}

// ---------------------------------------------------------------------------
// 20. COMPLEXITY CHEAT SHEET (typical guarantees)
//
// vector:        random access O(1); push_back amortized O(1); middle insert/
//                erase O(N); find by value O(N).
// list:          access/search O(N); insert/erase at known iterator O(1).
// deque:         random access O(1); push/pop at either end O(1) (typical).
// stack/queue:   top/front/back O(1); push/pop O(1).
// priority_queue: top O(1); push/pop O(log N).
// map/set:       find/insert/erase by key O(log N).
// unordered map/set: average find/insert/erase O(1), worst case O(N).
//
// Notes:
// - Complexity may depend on overload, allocator, and operation details.
// - std::sort requires random-access iterators: vector, deque, array.
// - list has member sort(); forward_list has member sort().
// - map/set iterators are bidirectional; do not use iterator + n.
// - vector insert/erase can invalidate iterators at/after the modified point.
// - unordered-container rehashing can invalidate iterators.
// ---------------------------------------------------------------------------

int main() {
    printMessage();
    cout << "sum(4, 5): " << sum(4, 5) << "\n\n";

    explainPairAndTuple();
    explainVector();
    explainList();
    explainForwardList();
    explainDeque();
    explainStack();
    explainQueue();
    explainPriorityQueue();
    explainSet();
    explainMultiset();
    explainUnorderedSet();
    explainMap();
    explainMultimap();
    explainUnorderedMap();
    explainArrayBitsetString();
    explainIteratorUtilities();
    explainAlgorithms();
    explainNumericUtilities();

    return 0;
}
