// Name: SUN RUOYU
// Matric No: A25CS4023
// Section: 03
// Assignment 3 - Short exercises on doubly linked lists

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Node {
    int matric;
    string name;
    double mark;
    Node* next;
    Node* prev;
};

void printNode(Node* p) {
    cout << p->matric << " " << left << setw(8) << p->name
         << right << fixed << setprecision(1) << " " << p->mark << endl;
}

void displayForward(Node* head) {
    for (Node* c = head; c != nullptr; c = c->next) printNode(c);
}

void displayBackward(Node* tail) {
    for (Node* c = tail; c != nullptr; c = c->prev) printNode(c);
}

void deleteLast(Node*& head, Node*& tail) {
    if (tail == nullptr) return;
    Node* victim = tail;
    tail = tail->prev;
    if (tail == nullptr) head = nullptr;
    else tail->next = nullptr;
    delete victim;
}

void destroyList(Node*& head, Node*& tail) {
    while (head != nullptr) {
        Node* saved = head->next;
        delete head;
        head = saved;
    }
    tail = nullptr;
}

void insertBack(Node*& head, Node*& tail, int m, string n, double mk) {
    Node* node = new Node{m, n, mk, nullptr, tail};
    if (tail == nullptr) head = node;
    else tail->next = node;
    tail = node;
}

void buildSample(Node*& head, Node*& tail) {
    insertBack(head, tail, 1005, "Ali", 78.5);
    insertBack(head, tail, 1002, "Siti", 66.0);
    insertBack(head, tail, 1009, "Ahmad", 91.0);
    insertBack(head, tail, 1001, "Muthu", 55.5);
    insertBack(head, tail, 1007, "Wei", 83.0);
}

// Exercise 5: eight lines for the two functions.
int countNodes(Node* head) {
    int count = 0;
    for (Node* c = head; c != nullptr; c = c->next) count++;
    return count; }
double maxMark(Node* head) {
    double best = head == nullptr ? 0.0 : head->mark;
    for (Node* c = head; c != nullptr; c = c->next) if (c->mark > best) best = c->mark;
    return best; }

void printBackwardFromHead(Node* head) {
    if (head == nullptr) return;
    Node* c = head;
    while (c->next != nullptr) c = c->next;
    while (c != nullptr) {
        printNode(c);
        c = c->prev;
    }
}

// Exercise 6
void insertFront(Node*& head, Node*& tail, int m, string n, double mk) {
    Node* node = new Node{m, n, mk, nullptr, nullptr};
    node->next = head;
    if (head == nullptr) tail = node;
    else head->prev = node;
    head = node;
}

void deleteFirst(Node*& head, Node*& tail) {
    if (head == nullptr) return;
    if (head == tail) {
        delete head;
        head = nullptr;
        tail = nullptr;
        return;
    }
    Node* victim = head;
    head = head->next;
    head->prev = nullptr;
    delete victim;
}

// Exercise 7
bool deleteByMatric(Node*& head, Node*& tail, int target) {
    Node* c = head;
    while (c != nullptr && c->matric != target) c = c->next;
    if (c == nullptr) return false;

    if (head == tail) {
        head = nullptr;
        tail = nullptr;
    } else if (c == head) {
        head = c->next;
        head->prev = nullptr;
    } else if (c == tail) {
        tail = c->prev;
        tail->next = nullptr;
    } else {
        c->prev->next = c->next;
        c->next->prev = c->prev;
    }
    delete c;
    return true;
}

// Exercise 8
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

// Exercise 9
void reverse(Node*& head, Node*& tail) {
    Node* c = head;
    while (c != nullptr) {
        Node* saved = c->next;
        c->next = c->prev;
        c->prev = saved;
        c = saved;
    }
    Node* oldHead = head;
    head = tail;
    tail = oldHead;
}

// For odd lengths, the middle node belongs to the second half.
void reverseSecondHalf(Node*& head, Node*& tail) {
    int firstHalf = countNodes(head) / 2;
    if (firstHalf == 0) return;
    Node* before = head;
    for (int i = 1; i < firstHalf; i++) before = before->next;
    Node* second = before->next;
    if (second == nullptr) return;
    before->next = nullptr;
    second->prev = nullptr;
    reverse(second, tail);
    before->next = second;
    second->prev = before;
}

// Exercise 10
bool insertAfter(Node*& head, Node*& tail, int target,
                 int m, string n, double mk) {
    Node* c = head;
    while (c != nullptr && c->matric != target) c = c->next;
    if (c == nullptr) return false;

    Node* node = new Node{m, n, mk, c->next, c};
    if (c->next == nullptr) tail = node;
    else c->next->prev = node;
    c->next = node;
    return true;
}

// Exercise 11: keep the supplied loops and exchange whole student records.
void sortByMark(Node* head) {
    for (Node* i = head; i != nullptr; i = i->next)
        for (Node* j = i->next; j != nullptr; j = j->next)
            if (i->mark > j->mark) {
                int m = i->matric;
                string n = i->name;
                double mk = i->mark;
                i->matric = j->matric;
                i->name = j->name;
                i->mark = j->mark;
                j->matric = m;
                j->name = n;
                j->mark = mk;
            }
}

// Exercise 12
class DoublyLinkedList {
private:
    Node* head;
    Node* tail;
public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    ~DoublyLinkedList() {
        destroyList(head, tail);
    }

    void insertBack(int m, string n, double mk) {
        ::insertBack(head, tail, m, n, mk);
    }

    void insertFront(int m, string n, double mk) {
        ::insertFront(head, tail, m, n, mk);
    }

    void displayForward() { ::displayForward(head); }
    void displayBackward() { ::displayBackward(tail); }
    int size() { return countNodes(head); }

    bool deleteLast() {
        if (tail == nullptr) return false;
        ::deleteLast(head, tail);
        return true;
    }

    bool searchByMatric(int target) {
        for (Node* c = head; c != nullptr; c = c->next) {
            if (c->matric == target) {
                printNode(c);
                return true;
            }
        }
        cout << "record not found" << endl;
        return false;
    }
};

int main() {
    Node* head = nullptr;
    Node* tail = nullptr;
    buildSample(head, tail);

    cout << "Exercise 1\n";
    Node* c = head;
    c = c->next;
    c = c->next->prev;
    cout << c->matric << " ";
    c = c->next;
    cout << c->matric << " ";
    c = tail->prev->prev;
    cout << c->name << " ";
    while (c->next) c = c->next;
    cout << c->matric << "\n";

    cout << "\nExercise 3 - corrected traversals\n";
    displayForward(head);
    displayBackward(tail);

    cout << "\nExercise 5\nCount: " << countNodes(head)
         << "\nMaximum mark: " << maxMark(head) << "\n";
    printBackwardFromHead(head);

    cout << "\nExercise 6 - insert and remove Zara\n";
    insertFront(head, tail, 1000, "Zara", 70.0);
    displayForward(head);
    deleteFirst(head, tail);
    destroyList(head, tail);

    cout << "\nExercise 4 - delete from a two-node list\n";
    insertBack(head, tail, 1005, "Ali", 78.5);
    insertBack(head, tail, 1002, "Siti", 66.0);
    for (int i = 1; i <= 3; i++) {
        deleteLast(head, tail);
        cout << "After call " << i << ": " << countNodes(head) << " node(s)\n";
        displayForward(head);
    }

    cout << "\nExercise 7\n";
    buildSample(head, tail);
    int targets[] = {1005, 1009, 1007, 2020};
    for (int target : targets) {
        bool removed = deleteByMatric(head, tail, target);
        cout << "Delete " << target << ": " << (removed ? "true" : "false") << "\n";
        displayForward(head);
        cout << "Backward:\n";
        displayBackward(tail);
    }
    destroyList(head, tail);

    cout << "\nExercise 8\n";
    buildSample(head, tail);
    printRange(head, 1000, 1005);
    cout << "Range 1003 to 1006:\n";
    printRange(head, 1003, 1006);

    cout << "\nExercise 9 - full reverse\n";
    reverse(head, tail);
    displayForward(head);
    cout << "Backward:\n";
    displayBackward(tail);
    reverse(head, tail);
    cout << "Second half reversed:\n";
    reverseSecondHalf(head, tail);
    displayForward(head);
    destroyList(head, tail);

    cout << "\nExercise 10 - insert after 1007\n";
    buildSample(head, tail);
    insertAfter(head, tail, 1007, 1010, "Zara", 70.0);
    displayForward(head);
    cout << "Backward:\n";
    displayBackward(tail);
    destroyList(head, tail);

    cout << "\nExercise 11\n";
    buildSample(head, tail);
    sortByMark(head);
    displayForward(head);
    destroyList(head, tail);

    cout << "\nExercise 12 - class version\n";
    DoublyLinkedList students;
    students.insertBack(1005, "Ali", 78.5);
    students.insertBack(1002, "Siti", 66.0);
    students.insertBack(1009, "Ahmad", 91.0);
    students.insertBack(1001, "Muthu", 55.5);
    students.insertBack(1007, "Wei", 83.0);
    cout << "Size: " << students.size() << "\n";
    students.displayForward();
    students.displayBackward();
    students.deleteLast();
    students.deleteLast();
    cout << "After deleting the last two nodes:\n";
    students.displayForward();
    students.displayBackward();
    cout << "Search matric#: 1009:\n";
    students.searchByMatric(1009);
    cout << "Search matric#: 9999:\n";
    students.searchByMatric(2020);
    return 0;
}
