#include <bits/stdc++.h>
using namespace std;

void traverse_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
    return;
}

void traverse_vector(vector<int> vec) {
    for (int item: vec) {
        cout << item << " ";
    }
    cout << endl;
}

int main () {
    int arr[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 11};
    vector<int> vec = {90, 78, 34, 34, 456, 67, 88, 90, 11, 23};
    cout << "Traverse array: ";
    traverse_array(arr, 10);
    cout << "Traverse vector: ";
    traverse_vector(vec);
    return 0;
}