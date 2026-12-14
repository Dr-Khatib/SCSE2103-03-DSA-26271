/* =====================================================================
   CODING EXERCISE 3  --  REFERENCE SOLUTION  (bracket validator)
   Build : g++ -std=c++17 -Wall -o ex3_sol ex3_brackets_solution.cpp
   ===================================================================== */

#include <iostream>
#include <string>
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
    void push(char c) { if (top < MAXSIZE - 1) data[++top] = c; }
    char pop()        { return isEmpty() ? '\0' : data[top--]; }
    char stackTop()   { return isEmpty() ? '\0' : data[top]; }
};

/* SOLUTION 1 */
bool matches(char opener, char closer)
{
    return (opener == '(' && closer == ')') ||
           (opener == '[' && closer == ']') ||
           (opener == '{' && closer == '}');
}

/* ------------------ the validator ---------------------------------- */
bool isBalanced(const string& expr, int* errorPos = NULL, string* reason = NULL)
{
    CharStack s;

    for (size_t i = 0; i < expr.size(); i++)
    {
        char ch = expr[i];

        /* SOLUTION 2 : opening bracket -> push */
        if (ch == '(' || ch == '[' || ch == '{')
        {
            s.push(ch);
        }
        /* SOLUTION 3 : closing bracket */
        else if (ch == ')' || ch == ']' || ch == '}')
        {
            if (s.isEmpty())
            {
                if (errorPos) *errorPos = (int)i + 1;
                if (reason)   *reason = "closing bracket with no opener";
                return false;
            }
            if (!matches(s.stackTop(), ch))
            {
                if (errorPos) *errorPos = (int)i + 1;
                if (reason)
                {
                    string r = "does not match the opening bracket ";
                    r += s.stackTop();
                    *reason = r;
                }
                return false;
            }
            s.pop();
        }
    }

    /* SOLUTION 4 : stack must be empty at the end */
    if (!s.isEmpty())
    {
        if (errorPos) *errorPos = (int)expr.size();
        if (reason)   *reason = "opening bracket never closed";
        return false;
    }
    return true;
}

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
    test("([)]",      false);
    test("(((",       false);
    test(")))",       false);
    test("a[b(c]d)",  false);
    test("{[(a+b)*c]-d}", true);

    /* ---------- BONUS : report the position of the first error ------ */
    cout << "\n=== bonus : error positions ===\n";
    string cases[] = {"([)]", "(((", ")))", "a[b(c]d)"};
    for (int i = 0; i < 4; i++)
    {
        int pos = 0; string why;
        bool ok = isBalanced(cases[i], &pos, &why);
        if (!ok)
            cout << "  \"" << cases[i] << "\"  -> error at position " << pos
                 << " : " << why << "\n";
        else
            cout << "  \"" << cases[i] << "\"  -> balanced\n";
    }
    return 0;
}
