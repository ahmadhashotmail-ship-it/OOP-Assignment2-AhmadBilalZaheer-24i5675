#include <iostream>
#include <string>
using namespace std;


class Node {
public:
    int customerID;
    string customerName;
    int ticketsRequested;
    Node* next;

    Node(int id, string name, int tickets) {
        customerID = id;
        customerName = name;
        ticketsRequested = tickets;
        next = NULL;
    }
};


class TicketQueue {
private:
    Node* front;  // first customer in queue
    Node* rear;   // last customer in queue

public:
    TicketQueue() {
        front = NULL;
        rear = NULL;
    }

    
    void enqueue(int id, string name, int tickets) {
        Node* newNode = new Node(id, name, tickets);

        if (!rear) { // if queue is empty
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        cout << "Customer " << name << " added to the queue.\n";
    }


    void dequeue() {
        if (!front) {
            cout << "Queue is empty. No customer to serve.\n";
            return;
        }

        Node* temp = front;
        cout << "Serving customer: " << temp->customerName
             << " (Tickets: " << temp->ticketsRequested << ")\n";

        front = front->next;

        if (!front)  // if queue becomes empty
            rear = NULL;

        delete temp;
    }


    void displayQueue() {
        if (!front) {
            cout << "Queue is empty.\n";
            return;
        }

        cout << "\nCurrent Queue:\n";
        Node* temp = front;
        while (temp) {
            cout << "Customer ID: " << temp->customerID
                 << ", Name: " << temp->customerName
                 << ", Tickets: " << temp->ticketsRequested << endl;
            temp = temp->next;
        }
        cout << endl;
    }


    ~TicketQueue() {
        while (front) {
            Node* temp = front;
            front = front->next;
            delete temp;
        }
    }
};

int main() {
    TicketQueue q;

    q.enqueue(1, "ahmad zaheer", 2);
    q.enqueue(2, "moosa", 4);
    q.enqueue(3, "Hamza asad", 3);

    q.displayQueue();

    // Serve first customer
    q.dequeue();

    q.displayQueue();

    // Add another customer
    q.enqueue(4, "Aisha", 1);

    q.displayQueue();

    return 0;
}
