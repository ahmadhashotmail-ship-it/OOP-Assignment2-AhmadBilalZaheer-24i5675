#include <iostream>
#include <string>
#include <ctime>
using namespace std;


// 1. Linked List Based Stack

class Node {
public:
    char data;
    Node* next;
    Node(char val) : data(val), next(NULL) {}
};

class LinkedListStack {
private:
    Node* top;
public:
    LinkedListStack() : top(NULL) {}

    bool isEmpty() { return top == NULL; }

    void push(char val) {
        Node* newNode = new Node(val);
        newNode->next = top;
        top = newNode;
    }

    char pop() {
        if (isEmpty()) return '\0';
        Node* temp = top;
        char val = temp->data;
        top = top->next;
        delete temp;
        return val;
    }

    ~LinkedListStack() {
        while (!isEmpty()) pop();
    }
};


// 2. Array Based Stack (Dynamic Array)

class ArrayStack {
private:
    char* arr;
    int top;
    int capacity;
public:
    ArrayStack(int size) {
        capacity = size;
        arr = new char[capacity];
        top = -1;
    }

    bool isEmpty() { return top == -1; }
    bool isFull() { return top == capacity - 1; }

    void push(char val) {
        if (!isFull()) arr[++top] = val;
    }

    char pop() {
        if (isEmpty()) return '\0';
        return arr[top--];
    }

    ~ArrayStack() {
        delete[] arr;
    }
};


//question 1 iteration solutions

// Part (a): ChangeLocation using stack
void ChangeLocationIterative(char* array, int b1, int b2, bool useLinkedList) {
    clock_t start = clock(); //need to check time

    if (useLinkedList) {
        LinkedListStack stack;
        for (int i = b1; i <= b2; i++) stack.push(array[i]);
        for (int i = b1; i <= b2; i++) array[i] = stack.pop();
    } else {
        ArrayStack stack(b2 - b1 + 1);
        for (int i = b1; i <= b2; i++) stack.push(array[i]);
        for (int i = b1; i <= b2; i++) array[i] = stack.pop();
    }

    clock_t end = clock();
    double duration = double(end - start) / CLOCKS_PER_SEC * 1000000.0;

    cout << "\nAfter ChangeLocation (" << (useLinkedList ? "LinkedListStack" : "ArrayStack") << "): ";
    for (int i = 0; i < 8; i++) cout << array[i] << " ";
    cout << "\nExecution Time: " << duration << " microseconds\n";
}

// Part (b): PrintPatternIterative using stack
void PrintPatternIterative(int n, bool useLinkedList) {
    clock_t start = clock();

    if (useLinkedList) {
        LinkedListStack stack;
        for (int i = n; i >= 1; i--) {
            for (int j = 0; j < i; j++) stack.push('1');
            while (!stack.isEmpty()) {
                cout << stack.pop() << " ";
            }
            cout << endl;
        }
    } else {
        ArrayStack stack(100);
        for (int i = n; i >= 1; i--) {
            for (int j = 0; j < i; j++) stack.push('1');
            while (!stack.isEmpty()) {
                cout << stack.pop() << " ";
            }
            cout << endl;
        }
    }

    clock_t end = clock();
    double duration = double(end - start) / CLOCKS_PER_SEC * 1000000.0;

    cout << "Pattern Execution Time (" << (useLinkedList ? "LinkedListStack" : "ArrayStack") << "): "
         << duration << " microseconds\n";
}


int main() {
    char arr1[8] = {'C','O','M','P','U','T','E','R'};
    char arr2[8] = {'C','O','M','P','U','T','E','R'};

    cout << "===== ITERATIVE SOLUTIONS USING STACKS =====\n";

    // (a) ChangeLocation comparison
    ChangeLocationIterative(arr1, 2, 6, true);   // Linked list stack
    ChangeLocationIterative(arr2, 2, 6, false);  // Array stack

    // (b) Pattern comparison
    cout << "\n===== PRINT PATTERN (n=4) =====\n";
    PrintPatternIterative(4, true);   // Linked list stack
    PrintPatternIterative(4, false);  // Array stack

    return 0;
}

