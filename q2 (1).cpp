#include <iostream>
#include <string>
using namespace std;

//base class
class Feature {
protected:
    string Name;
public:
    Feature(string n) : Name(n) {}
    virtual void analyze() = 0; // pure virtual function
    virtual ~Feature() {}       // virtual destructor for safe deletion
};


class LandFeature : public Feature {
public:
    LandFeature(string n) : Feature(n) {}
    void analyze() override {
        cout << "Land Feature: " << Name << " detected (e.g., forest, desert, mountain)." << endl;
    }
};

//derived class
class WaterFeature : public Feature {
public:
    WaterFeature(string n) : Feature(n) {}
    void analyze() override {
        cout << "Water Feature: " << Name << " detected (e.g., ocean, river, lake)." << endl;
    }
};


struct Node {
    int FeatureID;
    Feature* feature; // polymorphic pointer
    Node* next;

    Node(int id, Feature* f) : FeatureID(id), feature(f), next(NULL) {}
    ~Node() {
        delete feature; 
    }
};


//singly linked list class
class SinglyLinkedList {
private:
    Node* head;

public:
    SinglyLinkedList() : head(NULL) {}
    ~SinglyLinkedList() {
        Node* temp;
        while (head) {
            temp = head;
            head = head->next;
            delete temp;
        }
    }

    // a) Insert at end
    void insertAtEnd(int featureID, Feature* f) {
        Node* newNode = new Node(featureID, f);
        if (!head) {
            head = newNode;
            return;
        }
        Node* current = head;
        while (current->next)
            current = current->next;
        current->next = newNode;
    }

    // b) Delete by ID
    void deleteByID(int featureID) {
        if (!head) {
            cout << "List is empty. Nothing to delete.\n";
            return;
        }

        if (head->FeatureID == featureID) {
            Node* temp = head;
            head = head->next;
            delete temp;
            cout << "Feature with ID " << featureID << " deleted.\n";
            return;
        }

        Node* current = head;
        while (current->next && current->next->FeatureID != featureID)
            current = current->next;

        if (!current->next) {
            cout << "Feature with ID " << featureID << " not found.\n";
            return;
        }

        Node* temp = current->next;
        current->next = temp->next;
        delete temp;
        cout << "Feature with ID " << featureID << " deleted.\n";
    }

    // c) Display all features
    void displayAll() const {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }

        Node* current = head;
        while (current) {
            cout << "Feature ID: " << current->FeatureID << " -> ";
            current->feature->analyze(); // polymorphic call
            current = current->next;
        }
        cout << endl;
    }

    // d) Reverse list iteratively
    void reverseList() {
        Node* prev = NULL;
        Node* current = head;
        Node* next = NULL;

        while (current) {
            next = current->next;
            current->next = prev;
            prev = current;
            current = next;
        }
        head = prev;
        cout << "List reversed successfully.\n";
    }
};


int main() {
    SinglyLinkedList featureList;

    // a) Add features (mix of LandFeature & WaterFeature)
    featureList.insertAtEnd(101, new LandFeature("Forest"));
    featureList.insertAtEnd(102, new WaterFeature("River"));
    featureList.insertAtEnd(103, new LandFeature("Mountain"));
    featureList.insertAtEnd(104, new WaterFeature("Lake"));

    // b) Display all features
    cout << "\n--- All Geospatial Features ---\n";
    featureList.displayAll();

    // c) Delete a feature by ID
    cout << "\n--- Deleting Feature ID 102 ---\n";
    featureList.deleteByID(102);

    cout << "\n--- Updated Feature List ---\n";
    featureList.displayAll();

    // d) Reverse the list
    cout << "\n--- Reversing the List ---\n";
    featureList.reverseList();

    cout << "\n--- Reversed Feature List ---\n";
    featureList.displayAll();

    return 0;
}
