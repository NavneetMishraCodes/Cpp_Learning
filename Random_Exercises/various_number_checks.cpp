#include <iostream>
using namespace std;

// number class for a number and related functions
class Number {
private:
    int n;
public:
    // constructor
    Number(int n) {
        this->n = n; 
    }

    /*Related Functions*/
    void pos_neg_zero () {
        if (this->n > 0) {
            cout << "Positive !!" << endl; 
        } else if (this->n < 0) {
            cout << "Negative !!" << endl; 
        } else {
            cout << "Zero fool !!" << endl;
        }
        return; 
    }

    void even_odd () {
        if (this->n % 2 == 0) {
            cout << "Even !!" << endl; 
        } else {
            cout << "Odd !!" << endl; 
        }
        return; 
    }

    void is_prime () {
        if (this->n <= 1) {
            cout << "You faggot !!" << endl; 
            return; 
        }
        bool isPrime = true; 
        for (int i = 2; i*i <= n; i++) {
            if (this->n % i == 0) {
                isPrime = false; 
                break; 
            }
        }
        cout << (isPrime ? "Primeee !!" : "Not Prime !!") << endl; 
        return; 
    }

    void check_palindrome () {
        int temp_n = this->n; 
        int reversed_n = 0; 
        while (temp_n > 0) {
            int curr_last_digit = temp_n % 10; 
            reversed_n = reversed_n * 10 + curr_last_digit; 
            temp_n /= 10; 
        }
        cout << (this->n == reversed_n ? "Palindromeee !!" : "Not palindrome !!") << endl; 
        return; 
    }
};

int main () {
    int n; 
    cin >> n;

    Number * a_number = new Number(n); 
    
    (*a_number).pos_neg_zero(); 
    (*a_number).even_odd(); 
    (*a_number).is_prime(); 
    (*a_number).check_palindrome(); 

    delete a_number; 

    return 0; 
}
