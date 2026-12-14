/* =====================================================================
   CODING EXERCISE 1  (STARTER FILE)  --  ARRAY STACK, COMPLETE IT
   ---------------------------------------------------------------------
   TASK
   ----
   The class below is missing three member functions. Fill in every
   block marked  // TODO  so that the program prints the expected output
   shown at the bottom of this file.

   Rules
   -----
   * top == -1 means the stack is EMPTY.
   * isFull() is true when top == SIZE - 1.
   * pop() must test isEmpty() FIRST, print a message and return '\0'
     when the stack is empty.
   * peekAt(index) returns the item at a given ARRAY index (0 = bottom)
     and must not change top.

   Build : g++ -std=c++17 -Wall -o ex1 ex1_array_stack.cpp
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

    /* ---------------- TODO 1 : implement pop() -------------------
       delete the item at the top and RETURN it.
       If the stack is empty print "stack empty, cannot pop" and
       return the character '?'
       ------------------------------------------------------------- */
    char pop()
    {

        return '?';          // <-- replace this
    }

    /* ---------------- TODO 2 : implement stackTop() --------------
       return the top value WITHOUT deleting it.
       If empty, print "stack empty, nothing at top" and return '?'
       ------------------------------------------------------------- */
    char stackTop()
    {

        return '?';          // <-- replace this
    }

    /* ---------------- TODO 3 : implement count() -----------------
       return the number of items currently in the stack.
       (hint: it is a one-line expression involving top)
       ------------------------------------------------------------- */
    int count()
    {

        return 0;            // <-- replace this
    }

    /* ---------------- TODO 4 : implement peekAt(int index) -------
       return data[index] if 0 <= index <= top,
       otherwise print "invalid index" and return '?'.
       ------------------------------------------------------------- */
    char peekAt(int index)
    {

        return '?';          // <-- replace this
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

    s.push('E');                       // must report "stack full"
    cout << "pop        = " << s.pop()  << "   (expected D)\n";
    cout << "pop        = " << s.pop()  << "   (expected C)\n";
    cout << "count      = " << s.count()<< "   (expected 2)\n";
    s.display();

    s.pop(); s.pop();
    cout << "isEmpty    : " << (s.isEmpty() ? "true" : "false") << "\n";
    cout << "pop on empty = " << s.pop() << "   (expected ? + message)\n";
    return 0;
}

/* --------------------- EXPECTED OUTPUT -------------------------------
isEmpty : true
| D |  <-- top
| C |
| B |
| A |
count      = 4   (expected 4)
stackTop   = D   (expected D)
count still= 4   (expected 4)
peekAt(0)  = A   (expected A)
peekAt(2)  = C   (expected C)
invalid index
peekAt(9)  = ?   (expected ? + message)
stack full, cannot push E
pop        = D   (expected D)
pop        = C   (expected C)
count      = 2   (expected 2)
| B |  <-- top
| A |
isEmpty    : true
stack empty, cannot pop
pop on empty = ?   (expected ? + message)
--------------------------------------------------------------------- */
