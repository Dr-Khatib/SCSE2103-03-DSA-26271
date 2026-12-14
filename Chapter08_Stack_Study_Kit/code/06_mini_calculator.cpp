/* =====================================================================
   Chapter 8 : STACK  --  CAPSTONE DEMONSTRATION
   A MINI CALCULATOR :  infix string -> postfix -> value
   ---------------------------------------------------------------------
   Chain of stack applications used by a compiler / calculator:
        (1) tokenise the infix expression
        (2) convert to postfix using an OPERATOR stack
        (3) evaluate the postfix using an OPERAND stack
   Parentheses are handled by the conversion, so the result is correct
   without any "precedence rules" being applied by hand.

   Build : g++ -std=c++17 -Wall -o 06_mini_calculator 06_mini_calculator.cpp
   Run   : ./06_mini_calculator
           ./06_mini_calculator "3+4*2/(1-5)^2"      (own expression)
   ===================================================================== */

#include <iostream>
#include <string>
#include <cctype>
#include <cmath>
#include <vector>
using namespace std;

const int MAXSIZE = 200;

/* ------------------------ generic char stack ---------------------- */
class CharStack
{
    int top; char data[MAXSIZE];
public:
    CharStack() { top = -1; }
    bool isEmpty() { return top == -1; }
    bool isFull()  { return top == MAXSIZE - 1; }
    void push(char c) { if (!isFull()) data[++top] = c; }
    char pop()        { return isEmpty() ? '\0' : data[top--]; }
    char stackTop()   { return isEmpty() ? '\0' : data[top]; }
};

/* ------------------------ numeric stack --------------------------- */
class NumStack
{
    int top; double data[MAXSIZE];
public:
    NumStack() { top = -1; }
    bool isEmpty() { return top == -1; }
    bool isFull()  { return top == MAXSIZE - 1; }
    void push(double v) { if (!isFull()) data[++top] = v; }
    double pop()        { return isEmpty() ? 0 : data[top--]; }
    int size()          { return top + 1; }
};

/* --------------------------- helpers ------------------------------ */
int precedence(char op)
{
    if (op == '(' || op == ')') return 1;
    if (op == '+' || op == '-') return 2;
    if (op == '*' || op == '/') return 3;
    if (op == '^')              return 4;
    return 0;
}
bool isOperator(char c)
{
    return c=='+' || c=='-' || c=='*' || c=='/' || c=='^';
}

/* --------------------- infix -> postfix ---------------------------
   Tokens are collected in a vector so the printed postfix expression
   is always separated neatly by single spaces.
   ------------------------------------------------------------------- */
string infixToPostfix(const string& infix)
{
    CharStack s;
    vector<string> out;               // postfix tokens

    size_t i = 0;
    while (i < infix.size())
    {
        char ch = infix[i];

        if (ch == ' ') { i++; continue; }

        if (isdigit(ch) || ch == '.')                 // whole number = one token
        {
            string num = "";
            while (i < infix.size() && (isdigit(infix[i]) || infix[i] == '.'))
                num += infix[i++];
            out.push_back(num);
            continue;
        }
        if (ch == '(') { s.push(ch); i++; continue; }
        if (ch == ')')
        {
            while (!s.isEmpty() && s.stackTop() != '(')
                out.push_back(string(1, s.pop()));
            if (!s.isEmpty()) s.pop();                // discard '('
            i++; continue;
        }
        if (isOperator(ch))
        {
            while (!s.isEmpty() && precedence(s.stackTop()) >= precedence(ch))
                out.push_back(string(1, s.pop()));
            s.push(ch);
            i++; continue;
        }
        i++;                                          // ignore anything else
    }
    while (!s.isEmpty()) out.push_back(string(1, s.pop()));

    string postfix = "";
    for (size_t k = 0; k < out.size(); k++)
    {
        postfix += out[k];
        if (k + 1 < out.size()) postfix += ' ';
    }
    return postfix;
}

/* --------------------- postfix -> value --------------------------- */
double evalPostfix(const string& postfix)
{
    NumStack s;
    size_t i = 0;

    while (i < postfix.size())
    {
        char ch = postfix[i];
        if (ch == ' ') { i++; continue; }

        if (isdigit(ch) || ch == '.')
        {
            double value = 0; double frac = 0, div = 1; bool afterDot = false;
            while (i < postfix.size() && (isdigit(postfix[i]) || postfix[i] == '.'))
            {
                if (postfix[i] == '.') afterDot = true;
                else if (!afterDot)    value = value * 10 + (postfix[i] - '0');
                else { div *= 10; frac += (postfix[i] - '0') / div; }
                i++;
            }
            s.push(value + frac);
            continue;
        }
        if (isOperator(ch))
        {
            double opr1 = s.pop();          // right operand
            double opr2 = s.pop();          // left operand
            double r;
            switch (ch)
            {
                case '+': r = opr2 + opr1; break;
                case '-': r = opr2 - opr1; break;
                case '*': r = opr2 * opr1; break;
                case '/': r = (opr1 == 0) ? 0 : opr2 / opr1; break;
                default : r = pow(opr2, opr1); break;
            }
            s.push(r);
        }
        i++;
    }
    return s.pop();
}

/* ---------------------------- driver ------------------------------ */
void calculate(const string& infix)
{
    string post = infixToPostfix(infix);
    double val  = evalPostfix(post);
    cout << "  infix   : " << infix  << "\n";
    cout << "  postfix : " << post   << "\n";
    cout << "  value   : " << val    << "\n";
    cout << "---------------------------------------------------------\n";
}

int main(int argc, char* argv[])
{
    cout << "=========================================================\n";
    cout << "  MINI CALCULATOR  (infix -> postfix -> evaluate)\n";
    cout << "=========================================================\n";

    if (argc > 1)                       // expression supplied on command line
    {
        calculate(string(argv[1]));
        return 0;
    }

    calculate("3+4*2");
    calculate("(3+4)*2");
    calculate("3+4*2/(1-5)");
    calculate("2^3+1");
    calculate("10*(2+3)-8/4");

    cout << "\nWhy stacks matter here:\n";
    cout << " * the operator stack remembers the PENDING operators, and the\n";
    cout << "   most recent '(' is closed first  ==> LIFO\n";
    cout << " * the operand stack remembers the PENDING values; the last two\n";
    cout << "   pushed are the ones an operator combines ==> LIFO\n";
    return 0;
}
