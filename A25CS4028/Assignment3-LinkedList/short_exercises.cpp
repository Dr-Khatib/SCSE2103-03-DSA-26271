// ============================================================================
// Assignment 3 - Short Exercises: Doubly Linked List (Pointer-Based)
//
//  Name      : XU ZIYANG
//  Matric No : A25CS4028
//  Section   : ____________________
// ============================================================================
//  Rules: pointer-based only (no STL containers); every node created with new;
//  head->prev == nullptr and tail->next == nullptr at every step.
// ============================================================================

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ----------------------------------------------------------------------------
// Node structure (same as Question 1, Task A)
// ----------------------------------------------------------------------------
struct Node {
    int    matric;
    string name;
    double mark;
    Node*  next;
    Node*  prev;
};

// Helper (DO NOT MODIFY)
void printNode(Node* p) {
    cout << p->matric << " "
         << left << setw(8) << p->name
         << right << fixed << setprecision(1)
         << " " << p->mark << endl;
}

void displayForward(Node* head) {
    for (Node* c = head; c != nullptr; c = c->next) printNode(c);
}

void displayBackward(Node* tail) {
    for (Node* c = tail; c != nullptr; c = c->prev) printNode(c);
}

// ============================================================================
// EXERCISE 5 - countNodes() & maxMark()  (+ stretch: printBackwardFromHead)
// ============================================================================
int countNodes(Node* head) {
    int count = 0;
    for (Node* c = head; c != nullptr; c = c->next) {
        count++;
    }
    return count;
}

double maxMark(Node* head) {
    if (head == nullptr) return 0.0;
    double best = head->mark;
    for (Node* c = head->next; c != nullptr; c = c->next) {
        if (c->mark > best) best = c->mark;
    }
    return best;
}

// Stretch: walk to the end first, then walk back to the head (no tail param).
void printBackwardFromHead(Node* head) {
    Node* c = head;
    if (c == nullptr) return;
    while (c->next != nullptr) c = c->next;   // reach the last node
    while (c != nullptr) {
        printNode(c);
        c = c->prev;
    }
}

// ============================================================================
// EXERCISE 6 - insertFront()  (+ bonus: deleteFirst)
// ============================================================================
void insertFront(Node*& head, Node*& tail, int m, string n, double mk) {
    Node* node = new Node{m, n, mk, head, nullptr}; // next = old head
    if (head == nullptr) {                          // empty list: node is both ends
        head = tail = node;
    } else {
        head->prev = node;                          // old first node looks left
        head = node;
    }
}

// Mirror image of deleteLast: three cases.
void deleteFirst(Node*& head, Node*& tail) {
    if (head == nullptr) return;                    // case 1: empty
    if (head == tail) {                             // case 2: only one node
        delete head;
        head = nullptr;
        tail = nullptr;
        return;
    }
    Node* victim = head;                            // case 3: two or more
    head = head->next;
    head->prev = nullptr;
    delete victim;
}

// ============================================================================
// EXERCISE 7 - deleteByMatric()  (four pointer situations)
// ============================================================================
bool deleteByMatric(Node*& head, Node*& tail, int target) {
    Node* c = head;
    while (c != nullptr && c->matric != target)
        c = c->next;

    if (c == nullptr) return false;                 // not found

    if (head == tail) {                             // 1) only node
        head = nullptr;
        tail = nullptr;
    } else if (c == head) {                        // 2) first node
        head = c->next;
        head->prev = nullptr;
    } else if (c == tail) {                         // 3) last node
        tail = c->prev;
        tail->next = nullptr;
    } else {                                        // 4) middle node
        c->prev->next = c->next;
        c->next->prev = c->prev;
    }

    delete c;                                       // relink first, free last
    return true;
}

// ============================================================================
// EXERCISE 8 - printRange()  (matric between low and high, inclusive)
// ============================================================================
void printRange(Node* head, int low, int high) {
    bool any = false;
    for (Node* c = head; c != nullptr; c = c->next) {
        if (c->matric >= low && c->matric <= high) {
            printNode(c);
            any = true;
        }
    }
    if (!any) cout << "(none)" << endl;
}

// ============================================================================
// EXERCISE 9 - reverse() in place  (swap next/prev, then swap head/tail)
// ============================================================================
void reverse(Node*& head, Node*& tail) {
    Node* c = head;
    while (c != nullptr) {
        Node* saved = c->next;       // save old next before swapping
        c->next = c->prev;
        c->prev = saved;
        c = saved;                  // move forward using the old next
    }
    Node* t = head;                 // exchange the two ends
    head = tail;
    tail = t;
}

// ============================================================================
// EXERCISE 10 - insertAfter()  (insert new node immediately after target)
// ============================================================================
bool insertAfter(Node*& head, Node*& tail, int target,
                 int m, string n, double mk) {
    Node* c = head;
    while (c != nullptr && c->matric != target)
        c = c->next;
    if (c == nullptr) return false;

    Node* node = new Node{m, n, mk, c->next, c};
    if (c->next != nullptr)
        c->next->prev = node;
    else
        tail = node;                // inserted after the old last node
    c->next = node;
    return true;
}

// ============================================================================
// EXERCISE 11 - sortByMark()  (bubble swap of data fields, links untouched)
// ============================================================================
void sortByMark(Node* head) {
    for (Node* i = head; i != nullptr; i = i->next) {
        for (Node* j = i->next; j != nullptr; j = j->next) {
            if (i->mark > j->mark) {
                swap(i->matric, j->matric);
                swap(i->name,   j->name);
                swap(i->mark,   j->mark);
            }
        }
    }
}

// ----------------------------------------------------------------------------
// Helper: free the whole list (Task F logic)
// ----------------------------------------------------------------------------
void destroyList(Node*& head, Node*& tail) {
    Node* c = head;
    while (c != nullptr) {
        Node* n = c->next;
        delete c;
        c = n;
    }
    head = nullptr;
    tail = nullptr;
}

// ----------------------------------------------------------------------------
// Build the standard five-student sample list used in every exercise.
// ----------------------------------------------------------------------------
void buildSample(Node*& head, Node*& tail) {
    Node* s1 = new Node{1005, "Ali",   78.5, nullptr, nullptr};
    Node* s2 = new Node{1002, "Siti",  66.0, nullptr, nullptr};
    Node* s3 = new Node{1009, "Ahmad", 91.0, nullptr, nullptr};
    Node* s4 = new Node{1001, "Muthu", 55.5, nullptr, nullptr};
    Node* s5 = new Node{1007, "Wei",   83.0, nullptr, nullptr};

    head = s1;
    tail = s5;
    s1->next = s2; s2->prev = s1;
    s2->next = s3; s3->prev = s2;
    s3->next = s4; s4->prev = s3;
    s4->next = s5; s5->prev = s4;
}

// ============================================================================
// EXERCISE 12 - Wrap everything in a class
// ============================================================================
class DoublyLinkedList {
private:
    Node* head;
    Node* tail;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    ~DoublyLinkedList() {
        Node* c = head;
        while (c != nullptr) {
            Node* n = c->next;
            delete c;
            c = n;
        }
        head = tail = nullptr;
    }

    void insertBack(int m, string n, double mk) {
        Node* node = new Node{m, n, mk, nullptr, tail};
        if (tail == nullptr) head = tail = node;
        else { tail->next = node; tail = node; }
    }

    void displayForward() {
        if (head == nullptr) { cout << "(empty list)\n"; return; }
        for (Node* c = head; c != nullptr; c = c->next) printNode(c);
    }

    void displayBackward() {
        if (tail == nullptr) { cout << "(empty list)\n"; return; }
        for (Node* c = tail; c != nullptr; c = c->prev) printNode(c);
    }

    bool searchByMatric(int target) {
        for (Node* c = head; c != nullptr; c = c->next) {
            if (c->matric == target) { printNode(c); return true; }
        }
        cout << "record not found" << endl;
        return false;
    }

    int size() {
        int n = 0;
        for (Node* c = head; c != nullptr; c = c->next) n++;
        return n;
    }

    bool deleteLast() {
        if (head == nullptr) return false;
        if (head == tail) { delete head; head = tail = nullptr; return true; }
        Node* v = tail;
        tail = tail->prev;
        tail->next = nullptr;
        delete v;
        return true;
    }
};

// ============================================================================
// TEST BENCH
// ============================================================================
int main() {
    Node* head;
    Node* tail;
    buildSample(head, tail);

    cout << "===== Exercise 5: count / max / backward-from-head =====\n";
    cout << "Node count : " << countNodes(head) << endl;
    cout << "Highest mark: " << maxMark(head) << endl;
    cout << "Backward from head:\n";
    printBackwardFromHead(head);

    cout << "\n===== Exercise 6: insertFront / deleteFirst =====\n";
    insertFront(head, tail, 1000, "Zara", 70.0);
    cout << "After insertFront(1000 Zara):\n";
    displayForward(head);
    deleteFirst(head, tail);
    cout << "After deleteFirst:\n";
    displayForward(head);

    cout << "\n===== Exercise 8: printRange =====\n";
    cout << "Range [1000, 1005]:\n";
    printRange(head, 1000, 1005);
    cout << "Range [1003, 1006]:\n";
    printRange(head, 1003, 1006);

    cout << "\n===== Exercise 7: deleteByMatric =====\n";
    cout << "Delete middle 1009:\n";
    deleteByMatric(head, tail, 1009);
    displayForward(head);
    cout << "Delete head 1005:\n";
    deleteByMatric(head, tail, 1005);
    displayForward(head);
    cout << "Delete tail 1007:\n";
    deleteByMatric(head, tail, 1007);
    displayForward(head);
    cout << "Delete absent 2020 (false expected): "
         << (deleteByMatric(head, tail, 2020) ? "true" : "false") << endl;

    destroyList(head, tail);

    // Rebuild a fresh list for Exercises 9, 10, 11.
    buildSample(head, tail);

    cout << "\n===== Exercise 9: reverse =====\n";
    reverse(head, tail);
    cout << "Forward after reverse:\n";
    displayForward(head);
    reverse(head, tail); // restore

    cout << "\n===== Exercise 10: insertAfter =====\n";
    insertAfter(head, tail, 1007, 1003, "Lily", 88.0);
    cout << "Forward after insertAfter(1007):\n";
    displayForward(head);
    cout << "Backward after insertAfter(1007):\n";
    displayBackward(tail);

    cout << "\n===== Exercise 11: sortByMark =====\n";
    sortByMark(head);
    displayForward(head);

    destroyList(head, tail);

    cout << "\n===== Exercise 12: DoublyLinkedList class =====\n";
    DoublyLinkedList list;
    list.insertBack(1005, "Ali",   78.5);
    list.insertBack(1002, "Siti",  66.0);
    list.insertBack(1009, "Ahmad", 91.0);
    list.insertBack(1001, "Muthu", 55.5);
    list.insertBack(1007, "Wei",   83.0);
    cout << "Size: " << list.size() << endl;
    cout << "Forward:\n";
    list.displayForward();
    cout << "Search 1009:\n";
    list.searchByMatric(1009);
    cout << "Search 2020:\n";
    list.searchByMatric(2020);
    list.deleteLast();
    cout << "After deleteLast:\n";
    list.displayForward();

    return 0;
}
