#include <iostream>
using namespace std;

// linked list node class 
class Node {
public:
    int data;
    Node * next = nullptr;

    Node (int data) {
        this->data = data; 
    }
}; 

int main () {
    Node * head = new Node(10); 
    Node * next_data = new Node(11); 
    (*head).next = next_data;

    Node * temp = head;
    while (temp != nullptr) {
        cout << "Node's Value: " << (*temp).data << endl; 
        temp = (*temp).next; 
    }

    return 0;
}
