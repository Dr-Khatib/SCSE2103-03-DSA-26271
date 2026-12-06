// ============================================================================
//  //  Question 1 - Doubly Linked List (Pointer-Based)
//
//  Name      : DAI YANBING
//  Matric No : A25CS4004
//  Section   : 03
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
    Node* next;
    Node* prev;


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
    head = s1;
    tail = s5;
    
    s1->next = s2;
    s2->next = s3;
    s3->next = s4;
    s4->next = s5;
    s5->next = nullptr;
    
    s5->prev = s4;
    s4->prev = s3;
    s3->prev = s2;
    s2->prev = s1;
    s1->prev = nullptr;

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
    Node* current = head;
    while (current != nullptr) {
        printNode(current);
        current = current->next;
    }
}

// ============================================================================
// TASK C: DISPLAY BACKWARD
// ============================================================================
void displayBackward(Node* tail) {
    // TODO TASK C (5 marks):
    // complete the code here
    Node* current = tail;
    while (current != nullptr) {
        printNode(current);
        current = current->prev;
    }
}

// ============================================================================
// TASK D: DELETE LAST NODE
// ============================================================================
void deleteLast(Node*& head, Node*& tail) {
    // TODO TASK D (10 marks):
    // complete the code here
    // Case 1: empty list
    if (head == nullptr) {
        return;
    }

    // Case 2: only one node
    if (head == tail) {
        delete head;
        head = nullptr;
        tail = nullptr;
        return;
    }

    // Case 3: multiple nodes
    Node* victim = tail;
    tail = tail->prev;
    tail->next = nullptr;
    delete victim;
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
            printNode(current);
            return;
        }
        current = current->next;
    }
    cout << "record not found" << endl;
}

// ============================================================================
// TASK F: DESTROY LIST (FREE ALL NODES)
// ============================================================================
void destroyList(Node*& head, Node*& tail) {
    // TODO TASK F (4 marks):
    // complete the code here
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
