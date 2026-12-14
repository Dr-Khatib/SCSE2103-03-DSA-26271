/* =====================================================================
   CODING EXERCISE 1  --  REFERENCE SOLUTION  (array stack)
   Build : g++ -std=c++17 -Wall -o ex1_sol ex1_array_stack_solution.cpp
   ===================================================================== */

#include <iostream>
#include <string>
using namespace std;

const int SIZE = 4;

class CharStack
{
private:
    int  top;
    char data[SIZE];

public:
    CharStack() { top = -1; }

    bool isEmpty() { return top == -1; }
    bool isFull()  { return top == SIZE - 1; }

    void push(char newItem)
    {
        if (isFull()) { cout << "stack full, cannot push " << newItem << "\n"; return; }
        top = top + 1;
        data[top] = newItem;
    }

    /* SOLUTION 1 */
    char pop()
    {
        if (isEmpty())
        {
            cout << "stack empty, cannot pop\n";
            return '?';
        }
        char item = data[top];       // remember the value
        top = top - 1;               // shrink the stack
        return item;
    }

    /* SOLUTION 2 */
    char stackTop()
    {
        if (isEmpty())
        {
            cout << "stack empty, nothing at top\n";
            return '?';
        }
        return data[top];            // peek only
    }

    /* SOLUTION 3 */
    int count()
    {
        return top + 1;              // top is an INDEX, so add 1
    }

    /* SOLUTION 4 */
    char peekAt(int index)
    {
        if (index < 0 || index > top)
        {
            cout << "invalid index\n";
            return '?';
        }
        return data[index];
    }

    void display()
    {
        if (isEmpty()) { cout << "(empty)\n"; return; }
        for (int i = top; i >= 0; i--)
        {
            cout << "| " << data[i] << " |";
            if (i == top) cout << "  <-- top";
            cout << "\n";
        }
    }
};

int main()
{
    CharStack s;

    cout << "isEmpty : " << (s.isEmpty() ? "true" : "false") << "\n";
    s.push('A'); s.push('B'); s.push('C'); s.push('D');
    s.display();

    cout << "count      = " << s.count()   << "   (expected 4)\n";
    cout << "stackTop   = " << s.stackTop()<< "   (expected D)\n";
    cout << "count still= " << s.count()   << "   (expected 4)\n";
    cout << "peekAt(0)  = " << s.peekAt(0) << "   (expected A)\n";
    cout << "peekAt(2)  = " << s.peekAt(2) << "   (expected C)\n";
    cout << "peekAt(9)  = " << s.peekAt(9) << "   (expected ? + message)\n";

    s.push('E');
    cout << "pop        = " << s.pop()  << "   (expected D)\n";
    cout << "pop        = " << s.pop()  << "   (expected C)\n";
    cout << "count      = " << s.count()<< "   (expected 2)\n";
    s.display();

    s.pop(); s.pop();
    cout << "isEmpty    : " << (s.isEmpty() ? "true" : "false") << "\n";
    cout << "pop on empty = " << s.pop() << "   (expected ? + message)\n";
    return 0;
}
