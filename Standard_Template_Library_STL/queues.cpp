#include <bits/stdc++.h>
using namespace std;

void main1() {
    queue<int> qu; // FIFO

    // pushing in elements
    qu.push(1); 
    qu.push(2); 
    qu.push(3); 
    qu.push(4); 

    // lets peek
    cout << "Front: " << qu.front() << endl;
    cout << "Back: " << qu.back() << endl; 

    // popping
    qu.pop(); 
    qu.pop();

    // lets peek
    cout << "Front: " << qu.front() << endl; 
    cout << "Back: " << qu.back() << endl; 

    return; 
}

int main () {
    main1(); 
    return 0; 
}