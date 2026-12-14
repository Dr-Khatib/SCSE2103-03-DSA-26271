/* =====================================================================
   CODING EXERCISE 4  (STARTER FILE)  --  POSTFIX EVALUATOR
   ---------------------------------------------------------------------
   TASK
   ----
   Write evalPostfix() so that it evaluates a postfix expression given
   as a string of single-digit operands and the operators + - * / .

   Algorithm (from the notes):
      for each character ch in the postfix string
         if ch is a DIGIT           -> push(ch - '0')
         else if ch is an OPERATOR  -> opr1 = pop()          // right
                                       opr2 = pop()          // left
                                       result = opr2 ch opr1
                                       push(result)
      answer = pop()      // exactly one value is left

   TOKENS ARE SEPARATED BY SPACES, so multi-digit numbers are possible:
       "2 4 6 + *"      -> 20        because 2 * (4 + 6)
       "2 7 * 18 - 6 +" -> 2         because 2*7 - 18 + 6
       "4 5 + 3 *"      -> 27
       "7 3 - 2 ^"      -> 16        (bonus: '^' means power)

   Complete every block marked  // TODO.

   Build : g++ -std=c++17 -Wall -o ex4 ex4_postfix.cpp
   ===================================================================== */

#include <iostream>
#include <string>
#include <cctype>
#include <cmath>
using namespace std;

const int MAXSIZE = 100;

class NumStack
{
private:
    int    top;
    double data[MAXSIZE];
public:
    NumStack() { top = -1; }
    bool isEmpty() { return top == -1; }
    bool isFull()  { return top == MAXSIZE - 1; }
    void push(double v) { if (!isFull()) data[++top] = v; }
    double pop()        { return isEmpty() ? 0 : data[top--]; }
};

double evalPostfix(const string& postfix)
{
    NumStack s;

    for (size_t i = 0; i < postfix.size(); i++)
    {
        char ch = postfix[i];
        if (ch == ' ') continue;

        /* TODO 1 : if ch is a digit, push its numeric value
              (single digit is enough to pass; multi-digit is the bonus) */
        if (isdigit(ch))
        {
            // your code
        }
        /* TODO 2 : if ch is one of + - * / (or ^ )
              pop TWO values, compute opr2 <op> opr1 and push the result.
              Careful: the FIRST pop is the RIGHT operand.
        */
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^')
        {
            // your code
        }
    }

    /* TODO 3 : return the single remaining value */
    return 0;
}

void check(const string& expr, double expected)
{
    double got = evalPostfix(expr);
    cout << (fabs(got - expected) < 1e-9 ? "  PASS  " : "  FAIL  ")
         << "\"" << expr << "\"  = " << got << "   (expected " << expected << ")\n";
}

int main()
{
    cout << "=== postfix evaluator ===\n";
    check("2 4 6 + *",  20);    // 2 * (4+6)
    check("4 5 + 3 *",  27);    // (4+5) * 3
    check("7 3 - 2 ^",  16);    // (7-3)^2
    check("1 2 + 3 4 + *", 21); // (1+2) * (3+4)
    check("9 2 /",     4.5);    // 9 / 2

    /* -------- BONUS -------------------------------------------------
       1. The loop above handles ONE digit per character.  Generalise it
          so that "2 7 * 18 - 6 +" gives 2: while the next characters are
          digits, keep building the number before pushing it.
       2. Detect too few operands (stack underflow) and too many
          operands (more than one value left at the end); print an
          error instead of returning garbage.
       ---------------------------------------------------------------- */
    return 0;
}

/* ------------------------ EXPECTED OUTPUT ---------------------------
=== postfix evaluator ===
  PASS  "2 4 6 + *"  = 20   (expected 20)
  PASS  "4 5 + 3 *"  = 27   (expected 27)
  PASS  "7 3 - 2 ^"  = 16   (expected 16)
  PASS  "1 2 + 3 4 + *"  = 21   (expected 21)
  PASS  "9 2 /"  = 4.5   (expected 4.5)
--------------------------------------------------------------------- */
