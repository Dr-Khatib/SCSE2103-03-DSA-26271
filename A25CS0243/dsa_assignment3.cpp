// ============================================================================
//  Question 1 - Doubly Linked List (Pointer-Based)
//
//  Name      : KOH JIAN CHUN
//  Matric No : A25CS0243
//  Section   : SCSE2103-03-DSA-26271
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
    Node* next;  // pointer to the next node
    Node* prev; // pointer to the previous node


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
    head = s1; 
    tail = s5;

    s1 -> next = s2;
    s2 -> next = s3;
    s3 -> next = s4;
    s4 -> next = s5;
    s5 -> next = nullptr;

    s1 -> prev = nullptr;
    s2 -> prev = s1;
    s3 -> prev = s2;
    s4 -> prev = s3;
    s5 -> prev = s4;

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
    for (Node* current = head; current != nullptr; current = current -> next){
        printNode(current); 
    }
}

// ============================================================================
// TASK C: DISPLAY BACKWARD
// ============================================================================
void displayBackward(Node* tail) {
    // TODO TASK C (5 marks):
    for (Node* current = tail; current != nullptr; current = current -> prev){
        printNode(current);
    }
}

// ============================================================================
// TASK D: DELETE LAST NODE
// ============================================================================
void deleteLast(Node*& head, Node*& tail) {
    // TODO TASK D (10 marks):
    if (head == nullptr) return;
    
    if (head == tail) {
        delete head;
        head = nullptr;
        tail = nullptr;
        return;
    }

    Node* visitor = tail;
    tail = tail -> prev;
    tail -> next = nullptr;
    delete visitor;


}

// ============================================================================
// TASK E: SEARCH STUDENT BY MATRIC
// ============================================================================
void searchByMatric(Node* head, int targetMatric) {
    // TODO TASK E (10 marks):
    if (head == nullptr) {
        cout << "List is empty, No student found with matric#: " << targetMatric << endl;
        return;
    }

    for (Node* current = head; current != nullptr; current = current -> next) {
        if (current -> matric == targetMatric) {
            cout << "Student found with matric#: " << targetMatric << endl;
            printNode(current);
            return;
        }
    }

    cout << "No student found with matric#: " << targetMatric << endl;

}

// ============================================================================
// TASK F: DESTROY LIST (FREE ALL NODES)
// ============================================================================
void destroyList(Node*& head, Node*& tail) {
    // TODO TASK F (4 marks):
    while (head != nullptr) {
        Node* current = head;
        head = head -> next;
        delete current;
        
    }

    tail = nullptr;

}
