// ============================================================================
//  //  Question 1 - Doubly Linked List (Pointer-Based)
//
//  Name      : _abdulrahman abdullah alkaf ___________________
//  Matric No : _A25CS0002___________________
//  Section   : __________03__________
// ============================================================================
//  RULES:  write code ONLY inside the  // TODO TASK x  sections.
//          pointer-based only - no STL containers (list, vector, ...).
//          every node is created with new - proper memory management needed.
// ============================================================================

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ============================================================================
// TASK A: NODE STRUCTURE
// ============================================================================
struct Node {
    int    matric;
    string name;
    double mark;

    // TODO TASK A (4 marks):
    // complete the code here
    Node* next;   // -> node on the RIGHT
    Node* prev;   // <- node on the LEFT
};

// ============================================================================
// FUNCTION PROTOTYPES
// ============================================================================
void printNode(Node* p);                                 // helper (DO NOT MODIFY)
void displayForward(Node* head);
void displayBackward(Node* tail);
void deleteLast(Node*& head, Node*& tail);
void searchByMatric(Node* head, int targetMatric);
void destroyList(Node*& head, Node*& tail);

// ============================================================================
// MAIN FUNCTION
// ============================================================================
int main() {
    // ----------------------------------------------------------------
    // GIVEN UNLINKED FIVE (5) STUDENT NODES (DO NOT MODIFY)
    // ----------------------------------------------------------------
    Node* s1 = new Node{1005, "Ali",   78.5};
    Node* s2 = new Node{1002, "Siti",  66.0};
    Node* s3 = new Node{1009, "Ahmad", 91.0};
    Node* s4 = new Node{1001, "Muthu", 55.5};
    Node* s5 = new Node{1007, "Wei",   83.0};

    Node* head = nullptr;
    Node* tail = nullptr;

    // ----------------------------------------------------------------
    // TASK B: MANUAL DOUBLY LINKED LIST CONSTRUCTION
    // ----------------------------------------------------------------
    // TODO TASK B (12 marks):
    // complete the code here

    // 1) the two ends
    head = s1;
    tail = s5;

    // 2) next chain (left -> right)
    s1->next = s2;
    s2->next = s3;
    s3->next = s4;
    s4->next = s5;

    // 3) prev chain (right -> left)
    s5->prev = s4;
    s4->prev = s3;
    s3->prev = s2;
    s2->prev = s1;

    // 4) the two walls (set last so nothing overwrites them)
    s1->prev = nullptr;
    s5->next = nullptr;

    // ----------------------------------------------------------------
    // OUTPUT CHECKPOINT: Task A & B Verification (DO NOT REMOVE)
    // ----------------------------------------------------------------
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

    // ----------------------------------------------------------------
    // OUTPUT CHECKPOINT C: TRAVERSAL OUTPUT
    // ----------------------------------------------------------------
    cout << "\n===============================\n";
    cout << "Task C: Traversal Operations\n";
    cout << "===============================\n";

    cout << "\nDisplay Forward:\n";
    displayForward(head);

    cout << "\nDisplay Backward:\n";
    displayBackward(tail);

    // ----------------------------------------------------------------
    // OUTPUT CHECKPOINT D: DELETE LAST 2 NODES
    // ----------------------------------------------------------------
    cout << "\n===============================\n";
    cout << "Task D: Delete Last Two (2) Nodes\n";
    cout << "===============================\n";

    deleteLast(head, tail);
    deleteLast(head, tail);

    cout << "\nAfter Deletion - Display Forward:\n";
    displayForward(head);

    cout << "\nAfter Deletion - Display Backward:\n";
    displayBackward(tail);

    // ----------------------------------------------------------------
    // OUTPUT CHECKPOINT E: SEARCH BY MATRIC
    // ----------------------------------------------------------------
    cout << "\n===============================\n";
    cout << "Task E: Search By Matric\n";
    cout << "===============================\n";

    cout << "\nSearch matric#: 1009:\n";
    searchByMatric(head, 1009);

    cout << "\nSearch matric#: 9999:\n";
    searchByMatric(head, 2020);

    // ----------------------------------------------------------------
    // OUTPUT CHECKPOINT F: CLEANUP - FREE ALL NODES
    // ----------------------------------------------------------------
    cout << "\n===============================\n";
    cout << "Task F: Cleanup\n";
    cout << "===============================\n";

    destroyList(head, tail);

    return 0;
}

// ============================================================================
// HELPER FUNCTION (DO NOT MODIFY)
// ============================================================================
void printNode(Node* p) {
    cout << p->matric << " "
         << left << setw(8) << p->name
         << right << fixed << setprecision(1)
         << " " << p->mark << endl;
}

// ============================================================================
// TASK C: DISPLAY FORWARD
// ============================================================================
void displayForward(Node* head) {
    // TODO TASK C (5 marks):
    // complete the code here
    Node* current = head;               // start at the head
    while (current != nullptr) {        // stop after the last node
        printNode(current);             // work
        current = current->next;        // move RIGHT
    }
}

// ============================================================================
// TASK C: DISPLAY BACKWARD
// ============================================================================
void displayBackward(Node* tail) {
    // TODO TASK C (5 marks):
    // complete the code here
    Node* current = tail;               // start at the tail
    while (current != nullptr) {        // stop after the first node
        printNode(current);             // work
        current = current->prev;        // move LEFT
    }
}

// ============================================================================
// TASK D: DELETE LAST NODE
// ============================================================================
void deleteLast(Node*& head, Node*& tail) {
    // TODO TASK D (10 marks):
    // complete the code here

    // CASE 1: empty list - nothing to delete
    if (head == nullptr) return;

    // CASE 2: exactly one node - list becomes empty
    if (head == tail) {
        delete head;
        head = nullptr;
        tail = nullptr;
        return;
    }

    // CASE 3: two or more nodes
    Node* victim = tail;        // 1) save the node to remove
    tail = tail->prev;          // 2) move tail one step LEFT
    tail->next = nullptr;       // 3) new last node points at nothing
    delete victim;              // 4) free the old last node
}

// ============================================================================
// TASK E: SEARCH STUDENT BY MATRIC
// ============================================================================
void searchByMatric(Node* head, int targetMatric) {
    // TODO TASK E (10 marks):
    // complete the code here

    Node* current = head;
    while (current != nullptr) {
        if (current->matric == targetMatric) {
            printNode(current);         // found: print and stop
            return;
        }
        current = current->next;
    }
    cout << "record not found" << endl; // only reached if never found
}

// ============================================================================
// TASK F: DESTROY LIST (FREE ALL NODES)
// ============================================================================
void destroyList(Node*& head, Node*& tail) {
    // TODO TASK F (4 marks):
    // complete the code here
    cout << "freeing all nodes...\n";

    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;     // SAVE the link first
        delete current;                     // FREE the node
        current = nextNode;                 // MOVE on
    }
    head = nullptr;
    tail = nullptr;
}