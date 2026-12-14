/* =====================================================================
   CODING EXERCISE 4  --  REFERENCE SOLUTION  (postfix evaluator)
   Includes the BONUS features: multi-digit numbers and error detection.
   Build : g++ -std=c++17 -Wall -o ex4_sol ex4_postfix_eval_solution.cpp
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
    int    size()       { return top + 1; }
};

/* Return value is passed back through `ok` so errors can be reported. */
double evalPostfix(const string& postfix, bool& ok)
{
    NumStack s;
    ok = true;

    size_t i = 0;
    while (i < postfix.size())
    {
        char ch = postfix[i];

        if (ch == ' ') { i++; continue; }

        /* SOLUTION 1 (+ BONUS : build multi-digit numbers) */
        if (isdigit(ch))
        {
            double value = 0;
            while (i < postfix.size() && isdigit(postfix[i]))
            {
                value = value * 10 + (postfix[i] - '0');
                i++;
            }
            s.push(value);
            continue;                      // i already points past the number
        }

        /* SOLUTION 2 */
        if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^')
        {
            if (s.size() < 2)              // BONUS: underflow
            {
                cout << "  ERROR: not enough operands for '" << ch << "'\n";
                ok = false;
                return 0;
            }
            double opr1 = s.pop();         // FIRST pop  = RIGHT operand
            double opr2 = s.pop();         // SECOND pop = LEFT  operand
            double r = 0;

            switch (ch)
            {
                case '+': r = opr2 + opr1; break;
                case '-': r = opr2 - opr1; break;
                case '*': r = opr2 * opr1; break;
                case '/':
                    if (opr1 == 0) { cout << "  ERROR: division by zero\n"; ok = false; return 0; }
                    r = opr2 / opr1;
                    break;
                case '^': r = pow(opr2, opr1); break;
            }
            s.push(r);
            i++;
            continue;
        }
        cout << "  ERROR: illegal character '" << ch << "'\n";
        ok = false;
        return 0;
    }

    /* SOLUTION 3 (+ BONUS: too many operands) */
    if (s.size() != 1)
    {
        cout << "  ERROR: " << s.size() << " values left in the stack\n";
        ok = false;
        return 0;
    }
    return s.pop();
}

void check(const string& expr, double expected)
{
    bool ok = true;
    double got = evalPostfix(expr, ok);
    if (!ok) { cout << "  FAIL  \"" << expr << "\"  -> evaluation error\n"; return; }
    cout << (fabs(got - expected) < 1e-9 ? "  PASS  " : "  FAIL  ")
         << "\"" << expr << "\"  = " << got << "   (expected " << expected << ")\n";
}

int main()
{
    cout << "=== postfix evaluator ===\n";
    check("2 4 6 + *",     20);
    check("4 5 + 3 *",     27);
    check("7 3 - 2 ^",     16);
    check("1 2 + 3 4 + *", 21);
    check("9 2 /",        4.5);

    cout << "\n=== bonus : multi-digit numbers ===\n";
    check("2 7 * 18 - 6 +",  2);      // 2*7 - 18 + 6
    check("15 3 /",          5);
    check("100 25 /",        4);

    cout << "\n=== bonus : error detection ===\n";
    bool ok = true;
    evalPostfix("2 +",     ok);        // underflow
    evalPostfix("2 3 4",   ok);        // too many operands
    evalPostfix("2 0 /",   ok);        // division by zero
    return 0;
}
