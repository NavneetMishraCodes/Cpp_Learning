#include <iostream>
#include <string>
using namespace std;

class Person {
private:
    int salary;
protected:
    string prof;
public:
    string name;
    int age;
    char sex;

    Person (string name, int age, char sex) {
        this->name = name; 
        this->age = age; 
        this->sex = sex;
    }

    // function to print all the basic details about the person
    void get_details () {
        cout << "Name: " << this->name << endl; 
        cout << "Age: " << this->age << endl; 
        cout << "Sex: " << this->sex << endl;
        return;  
    }  

    // setter for salary
    void set_salary (int salary) {
        this->salary = salary; 
        return; 
    }

    // getter for salary
    int get_salary () {
        return this->salary; 
    }

    // setter for prof
    void set_prof(string prof) {
        this->prof = prof; 
        return; 
    }

    // getter for prof
    string get_prof () {
        return this->prof; 
    }

}; 


int main () {
    // here we first create a pointer of type Person and then point it to the memory address of the newly created Person m
    Person * m = new Person("Navneet Mishra", 16, 'M'); 

    // using the functions of the class 
    (*m).get_details(); 
    (*m).set_salary(100000); 
    cout << "Salary: " << (*m).get_salary() << endl;

    return 0; 
}
