/* =====================================================================
   Chapter 8 : STACK APPLICATION 1
   CHECKING BALANCED PARENTHESES
   ---------------------------------------------------------------------
   Algorithm (from the notes)
   --------------------------
   create(stack) ; continue = true ;
   while (not end of input) AND continue
   {   ch = getch() ;
       if (ch == '(')               push(stack, '(') ;
       else if (ch == ')')
            if (isEmpty(stack))     continue = false ;   // ')' with no match
            else                    pop(stack) ;
   }
   if (end of input && isEmpty(stack))  "Balanced"
   else                                 "Not balanced"

   Balanced   : (a+b) , (a/b+c) , a/((b-c)*d)
   Not balance: ((a+b)*2 , m*(n+(k/2)))

   Build : g++ -std=c++17 -Wall -o 03_balanced 03_balanced.cpp
   ===================================================================== */

#include <iostream>
#include <string>
using namespace std;

/* A tiny char stack (push/pop/isEmpty only - that is all we need) */
const int MAXSIZE = 100;

class CharStack
{
private:
    int  top;
    char data[MAXSIZE];
public:
    CharStack() { top = -1; }
    bool isEmpty() { return top == -1; }
    bool isFull()  { return top == MAXSIZE - 1; }
    void push(char c) { if (!isFull()) data[++top] = c; }
    void pop()        { if (!isEmpty()) top--; }
    char stackTop()   { return isEmpty() ? '\0' : data[top]; }
    int  depth()      { return top + 1; }          // for the trace
};

/* ------------------------- the actual check ------------------------ */
bool isBalanced(const string& expr, bool verbose = false)
{
    CharStack s;
    bool stillOk = true;
    int  pos     = 0;

    while (pos < (int)expr.size() && stillOk)
    {
        char ch = expr[pos];

        if (ch == '(')
        {
            s.push('(');
            if (verbose)
                cout << "   read '(' -> push   depth = " << s.depth() << "\n";
        }
        else if (ch == ')')
        {
            if (s.isEmpty())                 // ')' but nothing to match
            {
                stillOk = false;
                if (verbose)
                    cout << "   read ')' -> stack already EMPTY  ==> FAIL at position "
                         << pos << "\n";
            }
            else
            {
                s.pop();
                if (verbose)
                    cout << "   read ')' -> pop    depth = " << s.depth() << "\n";
            }
        }
        pos++;
    }

    if (!stillOk)              return false;   // too many ')'
    if (s.isEmpty())           return true;    // every '(' matched
    // still '(' left inside the stack => too many '('
    if (verbose)
        cout << "   end of string but " << s.depth()
             << " '(' still in the stack ==> FAIL\n";
    return false;
}

/* ---------------------------- test driver -------------------------- */
void test(const string& expr)
{
    cout << "\nExpression : " << expr << "\n";
    bool ok = isBalanced(expr, true);
    cout << "Result     : " << (ok ? "BALANCED" : "NOT BALANCED") << "\n";
}

int main()
{
    cout << "=========================================================\n";
    cout << "  BALANCED PARENTHESES CHECKER\n";
    cout << "=========================================================\n";

    test("(a+b)");
    test("a/((b-c)*d)");
    test("((a+b)*2");           // too many '('
    test("m*(n+(k/2)))");      // too many ')'

    cout << "\n--- quick summary table ---\n";
    string cases[] = {"(a+b)", "(a/b+c)", "a/((b-c)*d)",
                      "((a+b)*2", "m*(n+(k/2)))", "()", ")(", ""};
    for (int i = 0; i < 8; i++)
        cout << (isBalanced(cases[i]) ? "  BALANCED     " : "  NOT BALANCED ")
             << "\"" << cases[i] << "\"\n";

    cout << "\nRule : EVERY '(' is pushed ; EVERY ')' pops one.\n";
    cout << "Balanced  <=>  never pop an empty stack AND stack empty at the end.\n";
    return 0;
}
