/* =====================================================================
   Chapter 8 : STACK APPLICATION 3
   EVALUATING A POSTFIX EXPRESSION WITH A STACK
   ---------------------------------------------------------------------
   Steps (from the notes)
   1. If the char is an OPERAND : push it.
   2. If the char is an OPERATOR: pop(opr1) and pop(opr2) ;
                                 result = opr2  operator  opr1 ;
   3. Push the result.
   4. Repeat until the end of the postfix string.
      At the end exactly ONE value is left in the stack -> the answer.

   Note the order: the FIRST pop is the RIGHT operand, the SECOND pop is
   the LEFT operand.  (10 4 -  means 10 - 4 = 6, not -6.)

   Worked examples from the notes :
        2 4 6 + *      ==>  2 * (4 + 6) = 20
        2 7 * 18 - 6 + ==>  2*7 - 18 + 6 = 2

   Build : g++ -std=c++17 -Wall -o 05_postfix_eval 05_postfix_eval.cpp
   ===================================================================== */

#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
#include <cmath>
using namespace std;

/* ------------------------ numeric stack --------------------------- */
const int MAXSIZE = 100;

class NumStack
{
private:
    int top;
    double data[MAXSIZE];
public:
    NumStack() { top = -1; }
    bool isEmpty() { return top == -1; }
    bool isFull()  { return top == MAXSIZE - 1; }
    void push(double v) { if (!isFull()) data[++top] = v; }
    double pop()        { if (isEmpty()) return 0; return data[top--]; }
    double stackTop()   { return isEmpty() ? 0 : data[top]; }
    int    size()       { return top + 1; }
};

/* ---------------------- evaluate the postfix ---------------------- */
double evalPostfix(const string& postfix, bool trace = true)
{
    NumStack s;

    if (trace)
        cout << "  Ch   Opn1  Opn2  Result   STACK\n";

    size_t i = 0;
    while (i < postfix.size())
    {
        char ch = postfix[i];

        if (ch == ' ') { i++; continue; }

        if (isdigit(ch))                        // OPERAND (multi-digit safe)
        {
            double value = 0;
            while (i < postfix.size() && isdigit(postfix[i]))
            {
                value = value * 10 + (postfix[i] - '0');
                i++;
            }
            s.push(value);
            if (trace) cout << "  " << value << "                       " << value << "\n";
            continue;                           // i already advanced
        }

        if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^')
        {
            double opr1 = s.pop();      // FIRST pop  = RIGHT operand
            double opr2 = s.pop();      // SECOND pop = LEFT  operand
            double result = 0;

            switch (ch)
            {
                case '+': result = opr2 + opr1; break;
                case '-': result = opr2 - opr1; break;
                case '*': result = opr2 * opr1; break;
                case '/':
                    if (opr1 == 0) { cout << "  Division by zero!\n"; return 0; }
                    result = opr2 / opr1;       break;
                case '^': result = pow(opr2, opr1); break;
            }
            s.push(result);

            if (trace)
                cout << "  " << ch << "    " << opr1 << "     " << opr2
                     << "     " << result << "      " << s.stackTop() << "\n";
        }
        i++;
    }

    return s.pop();          // the single remaining value
}

/* ------------------------------ driver ---------------------------- */
void run(const string& expr, const string& meaning)
{
    cout << "\n---------------------------------------------------------\n";
    cout << "POSTFIX : " << expr << "\n";
    cout << "MEANING : " << meaning << "\n";
    cout << "---------------------------------------------------------\n";
    double ans = evalPostfix(expr);
    cout << "ANSWER  : " << ans << "\n";
}

int main()
{
    cout << "=========================================================\n";
    cout << "  POSTFIX EXPRESSION EVALUATOR (using a stack)\n";
    cout << "=========================================================\n";

    run("2 4 6 + *",      "2 * (4 + 6)          = 20");
    run("2 7 * 18 - 6 +", "2*7 - 18 + 6         = 2");
    run("4 5 + 3 *",      "(4 + 5) * 3          = 27");
    run("7 3 - 2 ^",      "(7 - 3)^2            = 16");
    run("15 3 /",         "15 / 3               = 5");
    run("1 2 + 3 4 + *",  "(1+2) * (3+4)        = 21");

    cout << "\nRule to remember :  result = opr2  operator  opr1 \n";
    cout << "                   the first pop is the RIGHT operand.\n";
    return 0;
}
