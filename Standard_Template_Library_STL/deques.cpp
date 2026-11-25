#include <bits/stdc++.h>
using namespace std;

void main1() {
    deque<int> dq = {1, 2, 3};

    // printing using iterator
    for (deque<int>::iterator it = dq.begin(); it != dq.end(); it++) {
        cout << *it << ' '; 
    }
    cout << endl; 

    // pushing and emplacing 
    dq.push_back(89);
    dq.push_front(78);
    dq.emplace_front(67);
    dq.emplace_back(90);

    // printing again
    for (int item : dq) {
        cout << item << ' '; 
    }
    cout << endl; 

    // deleting
    dq.pop_back();
    dq.pop_front();

    // printing again 
    for (deque<int>::iterator it = dq.begin(); it != dq.end(); it++) {
        cout << *it << ' '; 
    } 
    cout << endl; 

    // sorting 
    sort(dq.begin(), dq.end(), greater<int>());

    // print again 
    for (int item : dq) {
        cout << item << ' '; 
    }
    cout << endl; 

    // clear
    dq.clear();

    return; 
}

int main () {
    main1();
    return 0;
}
