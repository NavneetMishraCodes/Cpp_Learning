#include <iostream>
using namespace std;

int reverse_n(int n) {
    if (n < 10) {
        return n;
    }
    int reversed = 0;
    while (n > 0) {
        int curr_last_digit = n % 10;
        reversed = reversed * 10 + curr_last_digit;
        n /= 10;
    }
    return reversed;
}

int main () {
    int n;
    cout << "Enter a number: ";
    cin >> n;
    cout << "Reversed n: " << reverse_n(n) << endl;

    return 0;
}
