#include <bits/stdc++.h>
using namespace std;

void main1() {
    vector<int> vec = {1, 2, 3, 3, 4, 1, 1, 6};
    map<int, int> mp;

    for (vector<int>::iterator it = vec.begin(); it != vec.end(); it++) {
        mp[*it]++;
    }

    for (const auto& [key, value] : mp) {
        cout << key << " : " << value << endl;
    }

    if (mp.find(6) != mp.end()) {
        cout << "Found !!" << endl; 
    } else {
        cout << "Not Found !!" << endl;
    }

    return;
}

int main () {
    main1(); 
    return 0; 
}