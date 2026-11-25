#include <iostream>
using namespace std;

int sum(int x, int y) {
    return x+y;
}

int product(int x, int y) {
    return x*y;
}

int difference(int x, int y) {
    return x-y;
}

int division(int x, int y) {
    return x/y;
}

int main () {
    int x, y;
    cout << "Enter the value of x: ";
    cin >> x;
    cout << "Enter the value of y: ";
    cin >> y;
    char operato;
    cout << "Which operation? (Out of +, *, -, /):  ";
    cin >> operato;
    switch (operato) {
        case '+':
            cout << "Sum: " << sum(x, y) << endl;
            break;
        case '-':
            cout << "Difference: " << difference(x, y) << endl;
            break;
        case '*':
            cout << "Product: " << product(x, y) << endl;
            break;
        case '/':
            cout << "Division result: " << division(x, y) << endl;
            break;
        default:
            cout << "UFO (Unidentified Fucking Operation !!)" << endl;

    }

    return 0;
}
