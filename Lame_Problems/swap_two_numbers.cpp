#include <iostream>
using namespace std;

void swap_the_two(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
    return;
}

int main () {
    int number1, number2;
    cout << "Enter two numbers separated with a space: ";
    cin >> number1 >> number2;

    cout << "Printing before swapping: " << number1 << " " << number2 << endl;
    swap_the_two(&number1, &number2);
    cout << "Printing after swapping " << number1 << " " << number2 << endl;

    return 0;
}