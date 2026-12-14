/* =====================================================================
   Chapter 8 : STACK APPLICATION 2
   CONVERTING INFIX EXPRESSION TO POSTFIX  (and to PREFIX)
   ---------------------------------------------------------------------
   Uses the exact algorithm given in the notes:
        create(s) ; push(s, '#') ;                <-- '#' = sentinel
        while (not end of infix)
        {  ch = getch ;
           if (ch is an OPERAND)  add ch to postfix ;
           if (ch == '(')         push(s, ch) ;
           if (ch == ')') { ch = pop(s) ;
                            while (ch != '(') { add ch to postfix ; ch = pop(s) ; } }
           if (ch is an OPERATOR) {
                 while (!isEmpty(s) && precedence(stackTop()) >= precedence(ch))
                 {  chpop = pop(s) ; add chpop to postfix ;  }
                 push(s, ch) ;
           }
        }
        while (stackTop() != '#') { ch = pop(s) ; add ch to postfix ; }

   Worked example from the notes :  A * B - ( C + D ) + E
        INFIX              STACK            POSTFIX
        A * B - ( C + D ) + E   #              -
        ...
        result :  A B * C D + - E +

   Build : g++ -std=c++17 -Wall -o 04_infix_to_postfix 04_infix_to_postfix.cpp
   ===================================================================== */

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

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
    char pop()        { if (isEmpty()) return '\0'; return data[top--]; }
    char stackTop()   { return isEmpty() ? '\0' : data[top]; }
};

/* precedence : '#' lowest, '(' handled separately, + - low, * / high */
int precedence(char op)
{
    switch (op)
    {
        case '#': return 0;
        case '(': return 1;
        case '+':
        case '-': return 2;
        case '*':
        case '/': return 3;
        case '^': return 4;
        default : return -1;
    }
}

bool isOperator(char c)
{
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}

/* ---------------------- infix  ->  postfix ------------------------ */
string infixToPostfix(const string& infix, bool trace = false)
{
    CharStack s;
    string postfix = "";

    s.push('#');                     // sentinel at the bottom of the stack

    if (trace)
        cout << "  remaining   STACK   POSTFIX\n";

    for (size_t i = 0; i < infix.size(); i++)
    {
        char ch = infix[i];

        if (ch == ' ') continue;                    // ignore blanks

        if (isalnum(ch))                            // OPERAND
        {
            postfix += ch;
        }
        else if (ch == '(')
        {
            s.push(ch);
        }
        else if (ch == ')')
        {
            char popped = s.pop();
            while (popped != '(' && popped != '\0')
            {
                postfix += popped;
                popped = s.pop();
            }
        }
        else if (isOperator(ch))                     // OPERATOR
        {
            while (!s.isEmpty() && precedence(s.stackTop()) >= precedence(ch))
                postfix += s.pop();
            s.push(ch);
        }

        if (trace)
        {
            // rebuild the stack content for printing
            CharStack copy = s;
            string stackStr = "";
            while (!copy.isEmpty()) stackStr = copy.pop() + stackStr;
            cout << "  " << infix.substr(i + 1)
                 << "   |" << stackStr << "|   " << postfix << "\n";
        }
    }

    while (s.stackTop() != '#')
        postfix += s.pop();

    return postfix;
}

/* ---------------------- infix  ->  prefix -------------------------
   Scan the infix from RIGHT to LEFT with an operator stack, then
   reverse the output.  Because we scan mirrored, an operator is popped
   only when its precedence is STRICTLY GREATER than the current one.
   (Simply reversing a postfix answer does NOT work - it breaks the
   left-to-right associativity of + - * /.)
   ------------------------------------------------------------------- */
string infixToPrefix(const string& infix)
{
    CharStack s;
    string out = "";

    for (int i = (int)infix.size() - 1; i >= 0; i--)
    {
        char ch = infix[i];
        if (ch == ' ') continue;

        if (isalnum(ch))                       // operand
        {
            out += ch;
        }
        else if (ch == ')')                    // closed bracket: just store it
        {
            s.push(ch);
        }
        else if (ch == '(')                    // open bracket: unwind to the ')'
        {
            while (!s.isEmpty() && s.stackTop() != ')') out += s.pop();
            if (!s.isEmpty()) s.pop();
        }
        else if (isOperator(ch))
        {
            while (!s.isEmpty() && s.stackTop() != ')' &&
                   precedence(s.stackTop()) > precedence(ch))
                out += s.pop();
            s.push(ch);
        }
    }
    while (!s.isEmpty()) out += s.pop();

    // reverse the collected string
    string pre = "";
    for (int i = (int)out.size() - 1; i >= 0; i--) pre += out[i];
    return pre;
}

/* ---------------------------- driver ------------------------------ */
void demo(const string& infix)
{
    cout << "\n---------------------------------------------------------\n";
    cout << "INFIX  : " << infix << "\n";
    cout << "POSTFIX: " << infixToPostfix(infix) << "\n";
    cout << "PREFIX : " << infixToPrefix(infix) << "\n";
    cout << "---------------------------------------------------------\n";
}

int main()
{
    cout << "=========================================================\n";
    cout << "  INFIX -> POSTFIX / PREFIX CONVERTER\n";
    cout << "=========================================================\n";

    /* ---- full trace of the lecture example ---- */
    string ex = "A*B-(C+D)+E";
    cout << "\nTRACE for " << ex << "   (sentinel '#' in the stack)\n";
    string result = infixToPostfix(ex, true);
    cout << "\n  RESULT POSTFIX = " << result << "\n";

    /* ---- other standard examples ---- */
    demo("A+B*C");
    demo("A*B-(C+D)+E");
    demo("(A+B)*(C-D)");
    demo("A+B*(C-D)/E");

    cout << "\nPrecedence used : ( ) < + - < * / < ^\n";
    cout << "Tip : operands keep their order, operators come out only when a\n";
    cout << "      lower-or-equal precedence operator arrives (or at the end).\n";
    return 0;
}
