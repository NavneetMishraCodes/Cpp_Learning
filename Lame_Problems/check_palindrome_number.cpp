#include <iostream>
using namespace std;

bool isPalindromeNumber(int n) {
    int reversed = 0;
    int n_copy = n;
    while (n > 0) {
        int curr_last_digit = n % 10;
        reversed = reversed * 10 + curr_last_digit;
        n /= 10;
    }
    return (reversed == n_copy);
}

int main () {
    int this_is_a_number;
    cout << "Enter a number: ";
    cin >> this_is_a_number;
    cout << (isPalindromeNumber(this_is_a_number) ? "ts palin !!" : "tsnt palin !!") << endl;

    return 0;
}