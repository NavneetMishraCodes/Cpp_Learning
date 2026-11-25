#include <bits/stdc++.h>
using namespace std;

void main1() {
    pair<int, int> p1 = {1, 2};
    vector<pair<int, int>> vecp1 = {{1, 2}, {2, 3}, {3, 4}};

    cout << p1.first << " " << p1.second << endl;

    for (auto item : vecp1) {
        cout << item.first << ' ' << item.second;
    }
    cout << endl;

    return;
}

int main () {
    main1();

    return 0;
}
