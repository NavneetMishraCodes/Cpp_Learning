#include <iostream>
using namespace std;

int sum_of_digits(int n) {
    int sum = 0;
    while (n > 0) {
        sum += n % 10;
        n /= 10;
    }
    return sum;
}

int main () {
    int the_number;
    cout << "Enter the number: ";
    cin >> the_number;
    cout << "Sum of the digits of the number: " << sum_of_digits(the_number) << endl;
    return 0;
}