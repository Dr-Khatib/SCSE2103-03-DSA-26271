/* =====================================================================
   CODING EXERCISE 2  (STARTER FILE)  --  LINKED LIST STACK
   ---------------------------------------------------------------------
   TASK
   ----
   Complete the linked-list stack.  Remember, for a stack built on a
   list we ALWAYS insert and delete at the FRONT:

        push : newnode->next = top ;  top = newnode ;
        pop  : delnode = top ; top = delnode->next ; delete delnode ;

   Do every block marked  // TODO.

   Build : g++ -std=c++17 -Wall -o ex2 ex2_linked_stack.cpp
   ===================================================================== */

#include <iostream>
using namespace std;

class nodeStack
{
public:
    int        data;
    nodeStack* next;
    nodeStack(int v) : data(v), next(NULL) {}
};

class LinkedStack
{
private:
    nodeStack* top;              // NULL when the stack is empty

public:
    LinkedStack()  { top = NULL; }
    ~LinkedStack()
    {
        while (top != NULL) { nodeStack* p = top; top = top->next; delete p; }
    }

    bool isEmpty() { return top == NULL; }

    /* ------------------- TODO 1 : push --------------------------
       create a node with `new`, link it in front of the current top
       and move top to the new node.
       (no isFull() - the list can grow as long as memory allows)
       ------------------------------------------------------------- */
    void push(int newItem)
    {

    }

    /* ------------------- TODO 2 : pop ---------------------------
       remove the front node, free its memory and RETURN its data.
       If the stack is empty print "cannot pop, stack empty" and
       return -1.
       ------------------------------------------------------------- */
    int pop()
    {

        return -1;
    }

    /* ------------------- TODO 3 : stackTop ----------------------
       return the data of the front node without deleting it.
       ------------------------------------------------------------- */
    int stackTop()
    {

        return -1;
    }

    /* ------------------- TODO 4 : count -------------------------
       walk the list and return how many nodes there are.
       This is O(n).  (Bonus: keep an integer counter so that it
       becomes O(1) - remember to update it in push() and pop().)
       ------------------------------------------------------------- */
    int count()
    {

        return 0;
    }

    /* ------------------- TODO 5 : sum ---------------------------
       return the sum of all the data values in the stack.
       ------------------------------------------------------------- */
    int sum()
    {

        return 0;
    }

    void display()
    {
        cout << "top -> ";
        if (isEmpty()) { cout << "NULL\n"; return; }
        for (nodeStack* p = top; p != NULL; p = p->next)
            cout << p->data << " -> ";
        cout << "NULL\n";
    }
};

int main()
{
    LinkedStack s;

    cout << "empty   : " << (s.isEmpty() ? "true" : "false") << "\n";
    for (int i = 5; i <= 45; i += 10) s.push(i);       // 5 15 25 35 45
    s.display();
    cout << "count   = " << s.count()     << "  (expected 5)\n";
    cout << "sum     = " << s.sum()       << "  (expected 125)\n";
    cout << "stackTop= " << s.stackTop()  << "  (expected 45)\n";
    cout << "pop     = " << s.pop()       << "  (expected 45)\n";
    cout << "pop     = " << s.pop()       << "  (expected 35)\n";
    s.display();
    cout << "count   = " << s.count()     << "  (expected 3)\n";

    s.push(1000);                       // must go on top, not at the back
    s.display();
    cout << "stackTop= " << s.stackTop()  << "  (expected 1000)\n";

    while (!s.isEmpty()) s.pop();
    cout << "pop on empty = " << s.pop() << "  (expected -1 + message)\n";
    cout << "empty   : " << (s.isEmpty() ? "true" : "false") << "\n";
    return 0;
}
