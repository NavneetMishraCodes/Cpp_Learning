#include <iostream>
using namespace std;

int largest_of_three (int x, int y, int z) {
    if (x > y && x > z) {
        return x;
    } else if (y > x && y > z) {
        return y;
    } else {
        return z;
    }
}

int main (void) {
    int a, b, c;
    cout << "Enter there numbers separated with a space: ";
    cin >> a >> b >> c;

    cout <<  "Largest of the three: " << largest_of_three(a,b,c) << endl;

    return 0;
}