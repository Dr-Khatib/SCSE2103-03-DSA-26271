/* =====================================================================
   Chapter 8 : STACK  --  EXTENSION DEMOS
   (1) REVERSING A STRING WITH A STACK   (example from the notes: TOP->POT)
   (2) UNDO OPERATION IN AN EDITOR       (example from the notes: 100,200,300,400)
   (3) STACK OF OBJECTS (struct)         (notes: item can be Employee, Student ...)
   (4) EXTRA: decimal -> binary converter using a stack

   Build : g++ -std=c++17 -Wall -o 07_extensions 07_extensions.cpp
   ===================================================================== */

#include <iostream>
#include <string>
using namespace std;

/* =============== a reusable stack of any type (linked nodes) ======= */
template <class T>
class Stack
{
private:
    struct Node
    {
        T     data;
        Node* next;
        Node(const T& d, Node* n) : data(d), next(n) {}
    };
    Node* top;

public:
    Stack() : top(NULL) {}

    Stack(const Stack&) = delete;             // no copying of raw pointer
    Stack& operator=(const Stack&) = delete;

    ~Stack()
    {
        while (top) { Node* p = top; top = top->next; delete p; }
    }

    bool isEmpty() const { return top == NULL; }

    void push(const T& item)
    {
        top = new Node(item, top);            // insert in front
    }

    T pop()
    {
        if (isEmpty()) return T();
        Node* del = top;
        T value  = del->data;
        top      = del->next;
        delete del;
        return value;
    }

    T stackTop() const
    {
        return isEmpty() ? T() : top->data;
    }

    void display(const string& label = "stack") const
    {
        cout << "   " << label << " (top first) : ";
        if (isEmpty()) { cout << "(empty)\n"; return; }
        for (Node* p = top; p; p = p->next) cout << p->data << " ";
        cout << "\n";
    }
};

/* ============ (1) reverse a string using a stack ================== */
string reverseString(const string& s)
{
    Stack<char> st;
    for (size_t i = 0; i < s.size(); i++) st.push(s[i]);   // push all
    string out = "";
    while (!st.isEmpty()) out += st.pop();                 // pop all
    return out;
}

/* ============ (3) stack of objects ================================ */
struct Student
{
    string name;
    double cgpa;
    friend ostream& operator<<(ostream& os, const Student& s)
    {
        return os << s.name << "(" << s.cgpa << ")";
    }
};

/* ============ (4) decimal to binary using a stack ================= */
string decimalToBinary(int n)
{
    if (n == 0) return "0";
    Stack<int> st;
    while (n > 0) { st.push(n % 2); n /= 2; }   // remainders pushed
    string bits = "";
    while (!st.isEmpty()) bits += char('0' + st.pop());  // reversed order
    return bits;
}

int main()
{
    cout << "=========================================================\n";
    cout << "  STACK APPLICATIONS -- EXTENSION DEMOS\n";
    cout << "=========================================================\n\n";

    /* ---------- (1) REVERSE A STRING ---------- */
    cout << "(1) REVERSE A STRING\n";
    string word = "TOP";
    cout << "   input  : " << word << "\n";
    cout << "   output : " << reverseString(word)
         << "      (notes example: TOP -> POT)\n";
    cout << "   output : " << reverseString("Nor Bahiah")
         << "      (a longer word)\n\n";

    /* ---------- (2) UNDO OPERATION ---------- */
    cout << "(2) UNDO OPERATION (like Excel / a text editor)\n";
    Stack<int> edits;
    int inputs[4] = {100, 200, 300, 400};
    for (int i = 0; i < 4; i++)
    {
        edits.push(inputs[i]);
        cout << "   typed " << inputs[i] << "  (total entries now on the stack: "
             << i + 1 << ")\n";
    }
    edits.display("history");
    cout << "   undo 1 : top entry " << edits.stackTop()
         << " is discarded -> visible cell is now "
         << (edits.pop(), edits.stackTop()) << "\n";
    cout << "   undo 2 : top entry discarded -> visible cell is now "
         << (edits.pop(), edits.stackTop()) << "\n";
    cout << "   each undo is ONE pop, so the most recent edit is always the\n";
    cout << "   first one taken back  ==>  LIFO.\n\n";

    /* ---------- (3) STACK OF OBJECTS ---------- */
    cout << "(3) STACK OF OBJECTS (any data type can be stacked)\n";
    Stack<Student> students;
    students.push(Student{"Ali",  3.75});
    students.push(Student{"Siti", 3.92});
    students.push(Student{"Muthu",3.48});
    students.display("students");
    cout << "   stackTop() = " << students.stackTop() << "\n";
    cout << "   pop()      = " << students.pop() << "\n";
    students.display("students");

    /* ---------- (4) DECIMAL TO BINARY ---------- */
    cout << "\n(4) DECIMAL -> BINARY (the stack reverses the remainders)\n";
    int nums[4] = {6, 10, 13, 25};
    for (int i = 0; i < 4; i++)
        cout << "   " << nums[i] << " -> " << decimalToBinary(nums[i]) << "\n";

    cout << "\nEvery one of these works because the LAST thing stored is the\n";
    cout << "FIRST thing needed  ==>  LIFO.\n";
    return 0;
}
