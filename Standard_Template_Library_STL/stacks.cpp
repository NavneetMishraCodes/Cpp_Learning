#include <bits/stdc++.h>
using namespace std;

void main1() {
    stack<int> stk;

    // pushing
    stk.push(1); 
    stk.push(2); 
    stk.push(3); 
    stk.emplace(4); 

    // lets peek
    cout << "Top: " << stk.top() << endl; 

    // popping
    stk.pop();
    stk.pop();

    cout << "Top: " << stk.top() << endl;


    return;
}

int main () {
    main1(); 
    return 0; 
}