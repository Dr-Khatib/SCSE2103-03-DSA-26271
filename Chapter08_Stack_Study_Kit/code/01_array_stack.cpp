/* =====================================================================
   Chapter 8 : STACK  --  ARRAY IMPLEMENTATION (complete demonstration)
   ---------------------------------------------------------------------
   Follows the lecture notes' class design:
        createStack()  push()  pop()  isEmpty()  isFull()  stackTop()

   Key ideas
   ---------
   * top  = index of the last item pushed.  top == -1  ==>  stack EMPTY
   * isFull() is needed ONLY for the array implementation, because the
     array size is fixed at declaration time.
   * push : top = top + 1 ;  data[top] = newItem ;
   * pop  : item = data[top] ;  top = top - 1 ;
   * All insertions / deletions happen at ONE end only (the top) => LIFO.

   Build :  g++ -std=c++17 -Wall -o 01_array_stack 01_array_stack.cpp
   Run   :  ./01_array_stack
   ===================================================================== */

#include <iostream>
#include <string>
using namespace std;

const int SIZE = 5;          // deliberately small so "full" is reachable

template <class T>           // template => stack of int, char, string, ...
class ArrayStack
{
private:
    int top;                 // index of top element, -1 means empty
    T   data[SIZE];          // the array that physically stores the items

public:
    ArrayStack();            // constructor calls createStack()
    void createStack();      // initialise top = -1
    bool isEmpty();          // true when top == -1
    bool isFull();           // true when top == SIZE - 1
    void push(T newItem);    // insert at top
    T    pop();              // delete from top, return the deleted value
    T    stackTop();         // peek: read top WITHOUT deleting
    void display();          // print the stack from bottom to top
    int  count();            // number of items currently stored
};

/* ---------------------------- createStack --------------------------- */
template <class T>
ArrayStack<T>::ArrayStack()
{
    createStack();
}

template <class T>
void ArrayStack<T>::createStack()
{
    top = -1;                // no item has been pushed yet
}

/* ----------------------------- isEmpty ----------------------------- */
template <class T>
bool ArrayStack<T>::isEmpty()
{
    return (top == -1);
}

/* ------------------------------ isFull ----------------------------- */
template <class T>
bool ArrayStack<T>::isFull()
{
    return (top == SIZE - 1);      // last legal index is SIZE-1
}

/* ------------------------------- push ------------------------------ */
template <class T>
void ArrayStack<T>::push(T newItem)
{
    if (isFull())                         // ALWAYS test before pushing
    {
        cout << "   [push " << newItem << "] Sorry, cannot push item. "
             << "Stack is now full!\n";
        return;
    }
    top = top + 1;          // STEP 1 : move top up first
    data[top] = newItem;    // STEP 2 : then store the item
}

/* -------------------------------- pop ------------------------------ */
template <class T>
T ArrayStack<T>::pop()
{
    if (isEmpty())                        // ALWAYS test before popping
    {
        cout << "   [pop] Sorry, cannot pop item. Stack is empty!\n";
        return T();                       // dummy value
    }
    T item = data[top];     // STEP 1 : remember the top value
    top = top - 1;          // STEP 2 : move top down (item is "deleted")
    return item;
}

/* ----------------------------- stackTop ---------------------------- */
template <class T>
T ArrayStack<T>::stackTop()
{
    if (isEmpty())
    {
        cout << "   [stackTop] Sorry, stack is empty!\n";
        return T();
    }
    return data[top];       // peek only - top does NOT change
}

/* ------------------------------ display ---------------------------- */
template <class T>
void ArrayStack<T>::display()
{
    if (isEmpty()) { cout << "   (empty)\n"; return; }

    for (int i = top; i >= 0; i--)        // top is printed first
    {
        cout << "   | " << data[i] << " |";
        if (i == top) cout << "  <-- top (index " << top << ")";
        cout << "\n";
    }
    cout << "   +-----+\n";
}

template <class T>
int ArrayStack<T>::count()
{
    return top + 1;
}

/* ============================ DEMO DRIVER =========================== */
int main()
{
    cout << "=========================================================\n";
    cout << "  STACK USING ARRAY  (SIZE = " << SIZE << ")\n";
    cout << "=========================================================\n\n";

    ArrayStack<string> history;     // a browser history stack

    cout << "STEP 1 : createStack()  -- constructor set top = -1\n";
    cout << "         isEmpty() ? " << (history.isEmpty() ? "true" : "false")
         << "   isFull() ? " << (history.isFull() ? "true" : "false") << "\n\n";

    cout << "STEP 2 : push pages (each new page goes ON TOP)\n";
    string pages[] = {"google.com", "youtube.com", "github.com", "stackoverflow.com"};
    for (int i = 0; i < 4; i++)
    {
        history.push(pages[i]);
        cout << "   pushed : " << pages[i]
             << "   -> top index = " << history.count() - 1 << "\n";
    }
    cout << "\n   Stack content (top first):\n";
    history.display();

    cout << "\nSTEP 3 : stackTop()  -- peek, does NOT delete\n";
    cout << "   stackTop() = " << history.stackTop() << "\n";
    cout << "   number of items is still " << history.count() << "\n\n";

    cout << "STEP 4 : push more until the stack is FULL\n";
    history.push("wikipedia.org");
    history.push("openai.com");          // this one overflows: top is already 4
    cout << "\n   Stack content:\n";
    history.display();
    cout << "   isEmpty() ? " << (history.isEmpty() ? "true" : "false")
         << "   isFull() ? " << (history.isFull() ? "true" : "false") << "\n\n";

    cout << "STEP 5 : pop everything -- note the LIFO order\n";
    while (!history.isEmpty())
    {
        cout << "   popped : " << history.pop()
             << "   (items left = " << history.count() << ")\n";
    }

    cout << "\nSTEP 6 : pop an EMPTY stack -- underflow is caught, no crash\n";
    history.pop();
    cout << "   isEmpty() ? " << (history.isEmpty() ? "true" : "false") << "\n";

    cout << "\n=========================================================\n";
    cout << "  Observation: items came out in the REVERSE of input order.\n";
    cout << "  That is exactly LAST IN FIRST OUT (LIFO).\n";
    cout << "=========================================================\n";
    return 0;
}
