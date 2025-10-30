#include <iostream>
#include <string>
using namespace std;


class Node {
public:
    int bookID;
    string title;
    string author;
    Node* prev;
    Node* next;

    Node(int id, string t, string a) {
        bookID = id;
        title = t;
        author = a;
        prev = NULL;
        next = NULL;
    }
};


class DoublyLinkedList {
private:
    Node* head;
    Node* tail;

public:
    DoublyLinkedList() {
        head = NULL;
        tail = NULL;
    }

    // Add book at the beginning
    void addAtBeginning(int id, string title, string author) {
        Node* newNode = new Node(id, title, author);
        if (!head) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        cout << "Book added at the beginning.\n";
    }

    // Add book at the end
    void addAtEnd(int id, string title, string author) {
        Node* newNode = new Node(id, title, author);
        if (!tail) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        cout << "Book added at the end.\n";
    }

    // Add book at a specific position (1-based index)
    void addAtPosition(int pos, int id, string title, string author) {
        if (pos <= 1 || !head) {
            addAtBeginning(id, title, author);
            return;
        }

        Node* temp = head;
        int count = 1;
        while (temp->next && count < pos - 1) {
            temp = temp->next;
            count++;
        }

        if (!temp->next) {
            addAtEnd(id, title, author);
            return;
        }

        Node* newNode = new Node(id, title, author);
        newNode->next = temp->next;
        newNode->prev = temp;
        temp->next->prev = newNode;
        temp->next = newNode;

        cout << "Book added at position " << pos << ".\n";
    }

    // Delete a book by ID
    void deleteByID(int id) {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }

        Node* temp = head;
        while (temp && temp->bookID != id) {
            temp = temp->next;
        }

        if (!temp) {
            cout << "Book with ID " << id << " not found.\n";
            return;
        }

        if (temp == head && temp == tail) {
            head = tail = NULL;
        } else if (temp == head) {
            head = head->next;
            head->prev = NULL;
        } else if (temp == tail) {
            tail = tail->prev;
            tail->next = NULL;
        } else {
            temp->prev->next = temp->next;
            temp->next->prev = temp->prev;
        }

        delete temp;
        cout << "Book with ID " << id << " deleted successfully.\n";
    }

    // Display books from start to end
    void displayForward() {
        if (!head) {
            cout << "Library is empty.\n";
            return;
        }

        cout << "\nBooks in Library (Forward Order):\n";
        Node* temp = head;
        while (temp) {
            cout << "Book ID: " << temp->bookID
                 << ", Title: " << temp->title
                 << ", Author: " << temp->author << endl;
            temp = temp->next;
        }
    }

    // Display books from end to start
    void displayBackward() {
        if (!tail) {
            cout << "Library is empty.\n";
            return;
        }

        cout << "\nBooks in Library (Reverse Order):\n";
        Node* temp = tail;
        while (temp) {
            cout << "Book ID: " << temp->bookID
                 << ", Title: " << temp->title
                 << ", Author: " << temp->author << endl;
            temp = temp->prev;
        }
    }

    // Destructor for memory cleanup
    ~DoublyLinkedList() {
        Node* current = head;
        while (current) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }
};


int main() {
    DoublyLinkedList library;

    // Add some books
    library.addAtBeginning(101, "Mah-e-noor aur wehshi darinda", "J R tolkien");
    library.addAtEnd(102, "Dune", "Frank Herbert");
    library.addAtEnd(103, "matilda", "Roald Dahl");
    library.addAtPosition(2, 104, "Foundation", "Isaac Asimov");

    library.displayForward();
    library.displayBackward();

    // Delete a book
    library.deleteByID(104);

    library.displayForward();
    library.displayBackward();

    return 0;
}
