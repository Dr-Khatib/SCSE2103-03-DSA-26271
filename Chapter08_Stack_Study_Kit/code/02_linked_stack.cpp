/* =====================================================================
   Chapter 8 : STACK  --  LINKED LIST IMPLEMENTATION (complete demo)
   ---------------------------------------------------------------------
   * The size is NOT fixed: nodes are created with `new` on push and
     freed with `delete` on pop  ==> no isFull() operation is required.
   * top (called `head` in the notes) is a POINTER to the first node.
   * push = insert at the FRONT of the linked list
   * pop  = delete the FRONT node
   * top == NULL  ==>  stack empty

   Build :  g++ -std=c++17 -Wall -o 02_linked_stack 02_linked_stack.cpp
   Run   :  ./02_linked_stack
   ===================================================================== */

#include <iostream>
#include <string>
using namespace std;

/* ------------------------------ NODE ------------------------------- */
class nodeStack
{
public:
    int        data;     // the information kept in the stack
    nodeStack* next;     // address of the node below it in the stack

    nodeStack(int value) : data(value), next(NULL) {}
};

/* ------------------------------ STACK ------------------------------ */
class LinkedStack
{
private:
    nodeStack* top;      // pointer to the top node (NULL when empty)

public:
    LinkedStack();             // createStack()
    ~LinkedStack();            // destroyStack(): free every node
    void createStack();
    bool isEmpty();
    void push(int newItem);    // insert on top
    int  pop();                // remove top, return its data
    int  stackTop();           // peek at top
    int  count();              // how many nodes?
    void display();            // top -> bottom
};

LinkedStack::LinkedStack()  { createStack(); }

LinkedStack::~LinkedStack()               // prevent memory leak
{
    while (!isEmpty())
    {
        nodeStack* delnode = top;
        top = top->next;
        delete delnode;
    }
}

void LinkedStack::createStack()  { top = NULL; }

bool LinkedStack::isEmpty()      { return (top == NULL); }

/* ------------------------------- push ------------------------------
   newnode->next = top ;   // step 1 : new node points to old top
   top = newnode ;         // step 2 : top moves to the new node
   Works for the EMPTY stack too (top was NULL, so next becomes NULL).
   ------------------------------------------------------------------- */
void LinkedStack::push(int newItem)
{
    nodeStack* newnode = new nodeStack(newItem);   // dynamic allocation

    if (newnode == NULL)                           // allocation failed?
    {
        cout << "   Cannot allocate memory...\n";
        return;
    }
    newnode->next = top;      // STEP 1
    top = newnode;            // STEP 2
}

/* -------------------------------- pop ------------------------------
   delnode = top ;
   top     = delnode->next ;
   delete delnode ;
   ------------------------------------------------------------------- */
int LinkedStack::pop()
{
    if (isEmpty())
    {
        cout << "   Sorry, cannot pop item from stack. Stack is still empty!\n";
        return -1;
    }
    nodeStack* delnode = top;        // STEP 1 : keep the node to delete
    int value = delnode->data;       // remember its data
    top = delnode->next;             // STEP 2 : top skips over it
    delete delnode;                  // STEP 3 : release memory
    return value;
}

int LinkedStack::stackTop()
{
    if (isEmpty())
    {
        cout << "   Sorry, stack is still empty!\n";
        return -1;
    }
    return top->data;
}

int LinkedStack::count()
{
    int n = 0;
    for (nodeStack* p = top; p != NULL; p = p->next) n++;
    return n;
}

void LinkedStack::display()
{
    if (isEmpty()) { cout << "   (empty)\n"; return; }
    cout << "   top\n";
    cout << "    |\n";
    for (nodeStack* p = top; p != NULL; p = p->next)
    {
        cout << "   +------+\n";
        cout << "   | " << p->data << "\n";
        cout << "   +------+\n";
        cout << "      |\n";
        cout << "      v\n";
    }
    cout << "     NULL\n";
}

/* ============================ DEMO DRIVER =========================== */
int main()
{
    cout << "=========================================================\n";
    cout << "  STACK USING LINKED LIST  (size is NOT fixed)\n";
    cout << "=========================================================\n\n";

    LinkedStack s;
    cout << "STEP 1 : createStack() -> top = NULL\n";
    cout << "         isEmpty() ? " << (s.isEmpty() ? "true" : "false") << "\n\n";

    cout << "STEP 2 : push 10, 20, 30 (insert at FRONT each time)\n";
    s.push(10);
    s.push(20);
    s.push(30);
    s.push(40);
    cout << "   Stack after 4 pushes:\n";
    s.display();
    cout << "   count = " << s.count() << "   (no size limit!)\n\n";

    cout << "STEP 3 : stackTop() peek\n";
    cout << "   stackTop() = " << s.stackTop() << "   count is still " << s.count() << "\n\n";

    cout << "STEP 4 : pop twice (LIFO)\n";
    cout << "   popped : " << s.pop() << "\n";
    cout << "   popped : " << s.pop() << "\n";
    cout << "   Stack now:\n";
    s.display();

    cout << "\nSTEP 5 : push 99 -- still works, the stack can keep growing\n";
    s.push(99);
    s.display();

    cout << "\nSTEP 6 : drain the stack, then try to pop an empty stack\n";
    while (!s.isEmpty()) cout << "   popped : " << s.pop() << "\n";
    s.pop();
    cout << "   isEmpty() ? " << (s.isEmpty() ? "true" : "false") << "\n";

    cout << "\n   (destructor now frees any remaining nodes - no memory leak)\n";
    return 0;
}
