#include <bits/stdc++.h>
using namespace std;

void main1() {
    set<int> st;

    st.insert(4); 
    st.insert(4);

    for (int item : st) {
        cout << item << " ";
    }
    cout << endl;

    st.erase(4);

    if (st.empty()) {
        cout << "True" << endl;
    }

    return; 
}

int main () {
    main1(); 
    return 0; 
}