#include <bits/stdc++.h>
using namespace std;

void main1 () {
    vector<int> vec1 = {1, 2, 3, 4, 5};

    cout << "Size of vec1: " << vec1.size() << endl;

    // adding two elements in the back of vec1
    vec1.push_back(78);
    vec1.emplace_back(89);

    // printing the vector using its iterators
    vector<int>::iterator it = vec1.begin();
    while (it != vec1.end()) {
        cout << *it << " ";
        it++;
    }
    cout << endl;

    // popping the last element
    vec1.pop_back();

    // printing the vector using its indices
    for (int i = 0; i < vec1.size(); i++) {
        cout << vec1[i] << " ";
    }
    cout << endl;

    // sorting the vector 
    sort(vec1.begin(), vec1.end(), greater<int>());

    // printing the vector the modern way 
    for (int item : vec1) {
        cout << item << " ";
    }
    cout << endl;

    // erase all elements
    vec1.clear();

    // user integration 
    int n;
    cout << "Enter the number of elements: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        int input;
        cin >> input;
        vec1.push_back(input);
        vec1.emplace_back(input);
    }

    // printing the vec1
    for (vector<int>::iterator it = vec1.begin(); it != vec1.end(); it++) {
        cout << *it << " ";
    }
    cout << endl;

    // inserting
    vec1.insert(vec1.begin(), 78);
    vec1.insert(vec1.end(), 78);

    // printing vec1 after insertion at the begin
    for (vector<int>::iterator it = vec1.begin(); it != vec1.end(); it++) {
        cout << *it << " ";
    }
    cout << endl;

    // removing
    vec1.erase(vec1.begin());
    vec1.erase(vec1.end()-1);

    // printing the vector
    for (vector<int>::iterator it = vec1.begin(); it != vec1.end(); it++) {
        cout << *it << ' ';
    }
    cout << endl;

    return;
}

void main2() {
    list<int> lst = {1, 2, 3, 4, 5};

    lst.push_back(89);
    lst.push_front(89);

    for (list<int>::iterator it = lst.begin(); it != lst.end(); it++) {
        cout << *it << ' ';
    }
    cout << endl;

    lst.pop_back();
    lst.pop_front();

    for (list<int>::iterator it = lst.begin(); it != lst.end(); it++) {
        cout << *it << ' ';
    }
    cout << endl;

    lst.insert(next(lst.begin(),1), 78);
    
    for (int item : lst) {
        cout << item << ' ';
    }
    cout << endl;

    lst.erase(next(lst.begin(),1));

    for (int item : lst) {
        cout << item << ' ';
    }
    cout << endl;

    lst.clear();

}

int main () {
    main1();
    cout << "*****************************************" << endl;
    main2();
    return 0;
}