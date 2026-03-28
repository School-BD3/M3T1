#include <iostream>
using namespace std;

template <typename T>
class CircularList {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* head;
    int size;

public:
    CircularList() : head(nullptr), size(0) {}

    ~CircularList() {
        while (size > 0) remove();
    }

    void add(const T& value) {
        Node* newNode = new Node(value);
        if (!head) {
            head = newNode;
            head->next = head;
        }
        else {
            Node* temp = head;
            while (temp->next != head) temp = temp->next;
            temp->next = newNode;
            newNode->next = head;
        }
        size++;
    }

    void remove() {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        if (size == 1) {
            delete head;
            head = nullptr;
        }
        else {
            Node* temp = head;
            Node* last = head;
            while (last->next != head) last = last->next;
            head = head->next;
            last->next = head;
            delete temp;
        }
        size--;
    }

    void display() const {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        Node* temp = head;
        do {
            cout << temp->data << " ";
            temp = temp->next;
        } while (temp != head);
        cout << endl;
    }

    int getSize() const {
        return size;
    }
};

int main() {
    CircularList<int> list;
    int choice;

    while (true) {
        cout << "\n1. Add element\n2. Remove element\n3. Display list\n4. Size\n5. Exit\nChoice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 1) {
            int value;
            cout << "Enter an integer to add: ";
            if (!(cin >> value)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input. Only integers are allowed.\n";
                continue;
            }
            list.add(value);
        }
        else if (choice == 2) {
            list.remove();
        }
        else if (choice == 3) {
            cout << "List elements: ";
            list.display();
        }
        else if (choice == 4) {
            cout << "List size: " << list.getSize() << endl;
        }
        else if (choice == 5) {
            break;
        }
        else {
            cout << "Invalid choice. Enter a number from 1 to 5.\n";
        }
    }

    return 0;
}