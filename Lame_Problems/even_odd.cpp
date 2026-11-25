#include <iostream>
using namespace std;

bool is_even(int x) {
    return (x % 2 == 0) ? true : false;
}

int main () {
    int x;
    cout << "Enter the value of x: ";
    cin >> x;

    // using ternary operator
    cout << (is_even(x) ? "Even !!" : "Odd !!") << endl; 

    return 0;
}