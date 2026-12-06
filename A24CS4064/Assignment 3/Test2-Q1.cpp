// Name      : Mohamed Arbab Mohamed
// Matric No : A24CS4064
// Section   : 3
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Node {
    int    matric;
    string name;
    double mark;

    Node* next = nullptr;
    Node* prev = nullptr;

};

void printNode(Node* p);
void displayForward(Node* head);
void displayBackward(Node* tail);
void deleteLast(Node*& head, Node*& tail);
void searchByMatric(Node* head, int targetMatric);
void destroyList(Node*& head, Node*& tail);

int main() {
    Node* s1 = new Node{1005, "Ali",   78.5};
    Node* s2 = new Node{1002, "Siti",  66.0};
    Node* s3 = new Node{1009, "Ahmad", 91.0};
    Node* s4 = new Node{1001, "Muthu", 55.5};
    Node* s5 = new Node{1007, "Wei",   83.0};

    Node* head = nullptr;
    Node* tail = nullptr;

    head = s1;
    tail = s5;

    s1->prev = nullptr;
    s1->next = s2;

    s2->prev = s1;
    s2->next = s3;

    s3->prev = s2;
    s3->next = s4;

    s4->prev = s3;
    s4->next = s5;

    s5->prev = s4;
    s5->next = nullptr;

    cout << "\n===============================\n";
    cout << "Task A & B: Node + Linking Verification\n";
    cout << "===============================\n";

    if (head == nullptr || tail == nullptr) {
        cout << "List is not constructed (head/tail is null).\n";
    } else {
        cout << "List is constructed\n";
        cout << "Head Node : ";
        printNode(head);

        cout << "Tail Node : ";
        printNode(tail);
    }

    cout << "\n===============================\n";
    cout << "Task C: Traversal Operations\n";
    cout << "===============================\n";

    cout << "\nDisplay Forward:\n";
    displayForward(head);

    cout << "\nDisplay Backward:\n";
    displayBackward(tail);

    cout << "\n===============================\n";
    cout << "Task D: Delete Last Two (2) Nodes\n";
    cout << "===============================\n";

    deleteLast(head, tail);
    deleteLast(head, tail);

    cout << "\nAfter Deletion - Display Forward:\n";
    displayForward(head);

    cout << "\nAfter Deletion - Display Backward:\n";
    displayBackward(tail);

    cout << "\n===============================\n";
    cout << "Task E: Search By Matric\n";
    cout << "===============================\n";

    cout << "\nSearch matric#: 1009:\n";
    searchByMatric(head, 1009);

    cout << "\nSearch matric#: 9999:\n";
    searchByMatric(head, 2020);

    cout << "\n===============================\n";
    cout << "Task F: Cleanup\n";
    cout << "===============================\n";

    destroyList(head, tail);

    return 0;
}

void printNode(Node* p) {
    cout << p->matric << " "
         << left << setw(8) << p->name
         << right << fixed << setprecision(1)
         << " " << p->mark << endl;
}

void displayForward(Node* head) {
    Node* current = head;
    while (current != nullptr) {
        printNode(current);
        current = current->next;
    }
}

void displayBackward(Node* tail) {
    Node* current = tail;
    while (current != nullptr) {
        printNode(current);
        current = current->prev;
    }
}

void deleteLast(Node*& head, Node*& tail) {
    if (head == nullptr) {
        return;
    }

    if (head == tail) {
        delete head;
        head = nullptr;
        tail = nullptr;
        return;
    }

    Node* victim = tail;
    tail = tail->prev;
    tail->next = nullptr;
    delete victim;
}

void searchByMatric(Node* head, int targetMatric) {
    Node* current = head;
    while (current != nullptr) {
        if (current->matric == targetMatric) {
            printNode(current);
            return;
        }
        current = current->next;
    }
    cout << "Record not found." << endl;
}

void destroyList(Node*& head, Node*& tail) {
    cout << "freeing all nodes..." << endl;

    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;
}
