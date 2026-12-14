/* =====================================================================
   CODING EXERCISE 3  (STARTER FILE)  --  BRACKET VALIDATOR
   ---------------------------------------------------------------------
   TASK
   ----
   Extend the balanced-parentheses algorithm so that it handles THREE
   kinds of brackets:  ( )   [ ]   { }

   A string is valid when
     * every closing bracket matches the most recent unmatched opening
       bracket of the same kind  (this is why a STACK is needed, not a
       counter)
     * the stack is empty at the end of the string

   Valid   : "(a[b]{c})"     "{[()]}"      "a+(b*c)"      ""
   Invalid : "([)]"   "(" ... ") )"  "((("   "a[b(c]d)"

   Complete every block marked  // TODO.

   Build : g++ -std=c++17 -Wall -o ex3 ex3_brackets.cpp
   ===================================================================== */

#include <iostream>
#include <string>
using namespace std;

const int MAXSIZE = 100;

class CharStack                       // already complete - just use it
{
private:
    int  top;
    char data[MAXSIZE];
public:
    CharStack() { top = -1; }
    bool isEmpty() { return top == -1; }
    void push(char c) { if (top < MAXSIZE - 1) data[++top] = c; }
    char pop()        { return isEmpty() ? '\0' : data[top--]; }
    char stackTop()   { return isEmpty() ? '\0' : data[top]; }
};

/* -------- helper : does opener match this closer? ------------------ */
bool matches(char opener, char closer)
{
    /* TODO 1 : return true for (), [], {} and false otherwise */
    return false;
}

/* ------------------ the validator ---------------------------------- */
bool isBalanced(const string& expr)
{
    CharStack s;

    for (size_t i = 0; i < expr.size(); i++)
    {
        char ch = expr[i];

        /* TODO 2 : if ch is an OPENING bracket push it and continue */
        if (ch == '(' || ch == '[' || ch == '{')
        {
            // your code
        }
        /* TODO 3 : if ch is a CLOSING bracket
              - if the stack is empty            -> return false
              - take the top with stackTop()
              - if it does not match this closer -> return false
              - otherwise pop it
        */
        else if (ch == ')' || ch == ']' || ch == '}')
        {
            // your code
        }
    }

    /* TODO 4 : at the end the stack must be empty */
    return false;
}

/* ------------------------- test driver ----------------------------- */
void test(const string& s, bool expected)
{
    bool got = isBalanced(s);
    cout << (got == expected ? "  PASS  " : "  FAIL  ")
         << "\"" << s << "\"   -> " << (got ? "balanced" : "not balanced")
         << "   (expected " << (expected ? "balanced" : "not balanced") << ")\n";
}

int main()
{
    cout << "=== bracket validator ===\n";
    test("(a[b]{c})", true);
    test("{[()]}",    true);
    test("a+(b*c)",   true);
    test("",          true);
    test("([)]",      false);     // right brackets, wrong order
    test("(((",       false);     // unclosed
    test(")))",       false);     // unopened
    test("a[b(c]d)",  false);
    test("{[(a+b)*c]-d}", true);

    /* -------- BONUS (do this after the rest passes) -----------------
       Report the 1-based POSITION of the first error, e.g.
            "([)]"  -> error at position 3 : ')' does not match '['
       ---------------------------------------------------------------- */
    return 0;
}

/* ------------------------ EXPECTED OUTPUT ---------------------------
=== bracket validator ===
  PASS  "(a[b]{c})"   -> balanced   (expected balanced)
  PASS  "{[()]}"   -> balanced   (expected balanced)
  PASS  "a+(b*c)"   -> balanced   (expected balanced)
  PASS  ""   -> balanced   (expected balanced)
  PASS  "([)]"   -> not balanced   (expected not balanced)
  PASS  "((("   -> not balanced   (expected not balanced)
  PASS  ")))"   -> not balanced   (expected not balanced)
  PASS  "a[b(c]d)"   -> not balanced   (expected not balanced)
  PASS  "{[(a+b)*c]-d}"   -> balanced   (expected balanced)
--------------------------------------------------------------------- */
