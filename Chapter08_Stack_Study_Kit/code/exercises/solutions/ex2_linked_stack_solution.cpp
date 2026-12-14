/* =====================================================================
   CODING EXERCISE 2  --  REFERENCE SOLUTION  (linked list stack)
   Build : g++ -std=c++17 -Wall -o ex2_sol ex2_linked_stack_solution.cpp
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
    nodeStack* top;
    int        counter;          // BONUS: makes count() O(1)

public:
    LinkedStack() : top(NULL), counter(0) {}
    ~LinkedStack()
    {
        while (top != NULL) { nodeStack* p = top; top = top->next; delete p; }
    }

    bool isEmpty() { return top == NULL; }

    /* SOLUTION 1 */
    void push(int newItem)
    {
        nodeStack* newnode = new nodeStack(newItem);
        if (newnode == NULL) { cout << "cannot allocate memory\n"; return; }
        newnode->next = top;        // step 1
        top = newnode;              // step 2
        counter++;
    }

    /* SOLUTION 2 */
    int pop()
    {
        if (isEmpty())
        {
            cout << "cannot pop, stack empty\n";
            return -1;
        }
        nodeStack* delnode = top;   // step 1
        int value = delnode->data;
        top = delnode->next;        // step 2
        delete delnode;             // step 3
        counter--;
        return value;
    }

    /* SOLUTION 3 */
    int stackTop()
    {
        if (isEmpty()) { cout << "stack empty\n"; return -1; }
        return top->data;
    }

    /* SOLUTION 4 */
    int count()
    {
        return counter;             // O(1) version
        /* O(n) alternative:
           int n = 0;
           for (nodeStack* p = top; p != NULL; p = p->next) n++;
           return n;                                              */
    }

    /* SOLUTION 5 */
    int sum()
    {
        int total = 0;
        for (nodeStack* p = top; p != NULL; p = p->next) total += p->data;
        return total;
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
    for (int i = 5; i <= 45; i += 10) s.push(i);
    s.display();
    cout << "count   = " << s.count()     << "  (expected 5)\n";
    cout << "sum     = " << s.sum()       << "  (expected 125)\n";
    cout << "stackTop= " << s.stackTop()  << "  (expected 45)\n";
    cout << "pop     = " << s.pop()       << "  (expected 45)\n";
    cout << "pop     = " << s.pop()       << "  (expected 35)\n";
    s.display();
    cout << "count   = " << s.count()     << "  (expected 3)\n";

    s.push(1000);
    s.display();
    cout << "stackTop= " << s.stackTop()  << "  (expected 1000)\n";

    while (!s.isEmpty()) s.pop();
    cout << "pop on empty = " << s.pop() << "  (expected -1 + message)\n";
    cout << "empty   : " << (s.isEmpty() ? "true" : "false") << "\n";
    return 0;
}
