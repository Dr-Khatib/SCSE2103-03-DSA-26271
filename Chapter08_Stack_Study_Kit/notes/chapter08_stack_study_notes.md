# Chapter 8 — STACK

### Study Notes / Revision Pack

*Companion to `Chapter08-Stack.pdf`&nbsp;*

---

## Learning objectives

At the end of this chapter you should be able to:

1. **Understand** the concept and structure of a stack.  
2. **Understand** the operations that can be performed on a stack.  
3. **Implement** a stack using an **array** and using a **linked list**.  
4. **Apply** a stack to solve problems: balanced parentheses, infix→postfix conversion, postfix evaluation.

---

## 1\. The concept

A **stack** is a collection of items organised in a **sequential** manner in which **all additions and deletions are restricted to one end only**, called the **top**.

- **LIFO — Last In, First Out**: the item pushed last is the item popped first.  
- A stack is **open at one end only**. You cannot insert or delete in the middle or at the bottom.  
- A stack is an **abstract data type (ADT)**: it is defined by its behaviour (push/pop/top), not by its memory layout. That is why the same ADT can be implemented with an array *or* a linked list, and why the items can be `int`, `double`, `string`, `Student`, `Employee`, …

### Everyday and computing examples

| Example | Why a stack? |
| :---- | :---- |
| Stack of plates / books | you can only take the top one |
| Long, narrow driveway (BMW first, Lexus, then Benz) | Benz entered last → Benz leaves first |
| Reversing a string (`TOP` → `POT`) | popping reverses the order |
| Brackets balancing in a compiler | the most recent `(` must be closed first |
| Page-visited history in a browser | Back returns to the most recent page |
| Undo in an editor (Excel: 100, 200, 300, 400\) | each undo takes back the *latest* edit |
| Checking nesting structure | inner structures close before outer ones |
| Backtracking (finding a way out of a maze) | you retrace the most recent decision |

> **Rule of thumb:** whenever the **last** thing stored is the **first** thing needed, use a stack.

---

## 2\. Operations (the stack ADT)

| Operation | Purpose | Notes |
| :---- | :---- | :---- |
| `createStack()` | create an empty stack | array: `top = -1`; linked: `top = NULL` |
| `push(item)` | insert an item on top | must check `isFull()` (array only) |
| `pop()` | delete the top item | must check `isEmpty()`; returns the deleted item |
| `isEmpty()` | is the stack empty? | array: `top == -1`; linked: `top == NULL` |
| `isFull()` | is the stack full? | **array only** — a list is never full |
| `stackTop()` | read the top item **without deleting** | a "peek" |

---

## 3\. Array implementation

### 3.1 Structure

```c
const int size = 100;
class stack
{
private:
    int  top;          // index of the top item
    char data[size];   // the storage
public:
    void createStack();
    void push(char);
    void pop();
    char stackTop();
    bool isFull();
    bool isEmpty();
};
```

Two data members are needed: **`data`** (stores the items) and **`top`** (an integer index that tracks the top). With `size = 100` the stack can hold 100 items, at indices 0…99.

Instance declaration: `stack aStack;`

### 3.2 The three things to remember

1. **Empty** ⇔ `top == -1`.  
2. **push** — two statements, in this order:

```c
top = top + 1;        // move top to the next free slot FIRST
data[top] = newItem;  // then store the item
```

   (`top` is increased *first* so the item already on top is not overwritten.)

3. **pop** — two statements:

```c
item = data[top];     // remember the value (needed if we want to use it)
top = top - 1;        // reduce top; the item is now logically deleted
```

### 3.3 Member functions

```c
void stack::createStack()  { top = -1; }
bool stack::isEmpty()      { return (top == -1); }
bool stack::isFull()       { return (top == size - 1); }

void stack::push(char newItem)
{
    if (isFull())
        cout << "Sorry, cannot push item. Stack is now full!" << endl;
    else
    {
        top = top + 1;
        data[top] = newItem;
    }
}

void stack::pop()
{
    if (isEmpty())
        cout << "Sorry, cannot pop item. Stack is empty!" << endl;
    else
    {
        cout << "Popped value : " << data[top];
        top = top - 1;
    }
}

char stack::stackTop()
{
    if (isEmpty()) { cout << "Sorry, stack is empty!" << endl; return '\0'; }
    else return data[top];
}
```

> ⚠️ **Exam traps**

> - Writing `data[top] = newItem; top++;` destroys the previous top item.  
> - Forgetting `isFull()` before `push()` → **overflow** / out-of-bounds write.  
> - Forgetting `isEmpty()` before `pop()` → **underflow** / reading garbage.  
> - `isFull()` uses `size - 1`, not `size`.  
> - `stackTop()` must **not** change `top`.

### 3.4 Complexity

| Operation | Time |
| :---- | :---- |
| push | O(1) |
| pop | O(1) |
| stackTop / isEmpty / isFull | O(1) |

**Pros:** simple, no pointer overhead, memory allocated once. **Cons:** fixed size decided at declaration → overflow or wasted space.

---

## 4\. Linked-list implementation

### 4.1 Structure

The number of elements is **not restricted**. Memory is assigned when a node is pushed and released when a node is popped (**dynamic memory**).

Each node has **two attributes**: `data` (the information) and `next` (address of the next node).

```c
class nodeStack
{
public:
    int data;
    nodeStack* next;
};

class stack
{
private:
    nodeStack* top;      // pointer to the top node (called head in the notes)
public:
    void createStack();          // top = NULL
    void push(int);
    void pop();
    int  stackTop();
    bool isEmpty();
};
```

Notice: **no `isFull()`**, because nodes are created on demand.

### 4.2 Create and isEmpty

```c
void stack::createStack() { top = NULL; }
bool stack::isEmpty()     { return (top == NULL); }
```

### 4.3 push — insert at the FRONT

Two conditions: push into an **empty** stack and push into a **non-empty** stack. Both use the *same* two steps:

```c
newnode->data = newitem;
newnode->next = top;      // STEP 1 : new node points to the old top
top = newnode;            // STEP 2 : top moves to the new node
```

&nbsp;

```c
void stack::push(int newitem)
{
    nodeStack* newnode = new (nodeStack);
    if (newnode == NULL)
        cout << "Cannot allocate memory..." << endl;
    else
    {
        newnode->data = newitem;
        newnode->next = top;
        top = newnode;
    }
}
```

### 4.4 pop — delete the FRONT node

An **external pointer** (`delnode`) is needed to point at the node being deleted:

```c
delnode = top;            // STEP 1 : hold the node
top = delnode->next;      // STEP 2 : top skips over it  (or top = top->next)
delete delnode;           // STEP 3 : release the memory
```

&nbsp;

```c
void stack::pop()
{
    nodeStack* delnode;
    if (isEmpty())
        cout << "Sorry, cannot pop item from stack. Stack is still empty!" << endl;
    else
    {
        delnode = top;
        cout << "Item to be popped from stack is : " << stackTop() << endl;
        top = delnode->next;
        delete delnode;
    }
}
```

### 4.5 stackTop

```c
int stack::stackTop()
{
    if (isEmpty()) { cout << "Sorry, stack is still empty!" << endl; return -1; }
    else return top->data;
}
```

### 4.6 Complexity and comparison

|  | Array | Linked list |
| :---- | :---- | :---- |
| `top` is a | integer index | pointer |
| Empty when | `top == -1` | `top == NULL` |
| Full when | `top == size-1` | never (until memory runs out) |
| `push` | O(1) | O(1) |
| `pop` | O(1) | O(1) |
| Size limit | fixed at declaration | flexible |
| Extra memory | none | one pointer per node |
| Best for | known, small maximum size | unknown or highly variable size |

> **Exam trap:** in the linked version, delete order matters — `delete delnode;` **before** `top = delnode->next;` is a *use-after-free* bug.

---

## 5\. Application 1 — Balanced parentheses

### 5.1 Algorithm

```
create(stack);
continue = true;
while (not end of input string) and continue
{
    ch = getch();
    if (ch == '(')
        push(stack, '(');
    else if (ch == ')')
        if (isEmpty(stack))
            continue = false;        // a ')' with no partner
        else
            pop(stack);
}
if (end of input and isEmpty(stack))
    print "Balanced..";
else
    print "Not Balanced..";
```

Idea: **every `(` is pushed; every `)` pops one.** An expression is balanced when each `)` matches a previously read `(`, and the stack is **empty at the end**.

### 5.2 Failure cases

1. A `)` is read while the stack is **already empty** (too many closing brackets).  
2. End of string reached while `(` **still remains** in the stack (too many opening brackets).

### 5.3 Worked traces

| Expression | Outcome |
| :---- | :---- |
| `(a+b)` | Balanced |
| `(a/b+c)` | Balanced |
| `a/((b-c)*d)` | Balanced — 2 pushes, 2 balanced pops, stack empty at end |
| `a(b(c))` | Balanced |
| `((a+b)*2` | **Not** balanced — 1 `(` still in the stack at the end |
| `m*(n+(k/2)))` | **Not** balanced — the third `)` arrives when the stack is empty |
| `a(b(c)))f` | **Not** balanced — push, push, pop, pop, then pop fails |

### 5.4 Extension

The same algorithm handles `[ ]` and `{ }`: push any opening bracket, and on a closing bracket check that the top matches its kind before popping.

---

## 6\. Application 2 — Algebraic expressions

### 6.1 Three notations

| Notation | Where the operator sits | Example (`A + B * C`) |
| :---- | :---- | :---- |
| **Infix** | between the operands | `A + B * C` |
| **Prefix** (Polish) | before its operands | `+ A * B C` |
| **Postfix** (Reverse Polish) | after its operands | `A B C * +` |

Infix needs **precedence rules**, **associativity rules (left to right)** and **parentheses**. Prefix and postfix need **none of these** — which is exactly why compilers convert to them. One of a compiler's jobs is to check that the right-hand side of an assignment (e.g. `y = x + z * ( w / x + z * ( 7 + 6 ))`) is a syntactically legal algebraic expression.

### 6.2 Infix → postfix algorithm (with sentinel `#`)

```
create(s);  push(s, '#');
while (not end of infix input)
{
    ch = getch();
    if (ch is an OPERAND)   add ch to postfix;
    if (ch == '(')          push(s, ch);
    if (ch == ')')
    {
        ch = pop(s);
        while (ch != '(') { add ch to postfix; ch = pop(s); }
    }
    if (ch is an OPERATOR)
    {
        while (!isEmpty(s) && precedence(stackTop()) >= precedence(ch))
        {
            chpop = pop(s);
            add chpop to postfix;
        }
        push(s, ch);
    }
}
while (stackTop() != '#') { ch = pop(s); add ch to postfix; }
```

**Precedence used:** `#` (0) \< `(` \< `+ -` \< `* /` \< `^`

### 6.3 Worked example — `A * B – ( C + D ) + E`

| INFIX remaining | STACK | POSTFIX |
| :---- | :---- | :---- |
| `A * B – ( C + D ) + E` | `#` | – |
| `* B – ( C + D ) + E` | `#` | `A` |
| `B – ( C + D ) + E` | `# *` | `A` |
| `– ( C + D ) + E` | `# *` | `A B` |
| `( C + D ) + E` | `# –` | `A B *` |
| `C + D ) + E` | `# – (` | `A B *` |
| `+ D ) + E` | `# – (` | `A B * C` |
| `D ) + E` | `# – ( +` | `A B * C` |
| `) + E` | `# – ( +` | `A B * C D` |
| `+ E` | `# –` | `A B * C D +` |
| `E` | `# +` | `A B * C D + –` |
| *(end)* | `# +` | `A B * C D + – E` |
| *(flush)* | `#` | `A B * C D + – E +` |

**Answer: `A B * C D + – E +`**

### 6.4 Infix → prefix

Either (a) fully parenthesise and move each operator in front of its bracket group, or (b) scan the infix **right to left** with an operator stack (popping only on *strictly greater* precedence) and reverse the output at the end.

`A + B * C` → prefix `+ A * B C` `(A+B)*(C-D)` → prefix `* + A B - C D`

---

## 7\. Application 3 — Evaluating a postfix expression

### 7.1 Steps

1. If the character is an **operand**, push it.  
2. If it is an **operator**, `pop(opr1)` then `pop(opr2)` and compute **`result = opr2 operator opr1`**.  
3. Push the result.  
4. Repeat until the end of the expression. Exactly **one value** is left in the stack — that value is the answer.

> ⚠️ The **first pop is the RIGHT operand**. For `-` and `/` this decides the sign/quotient. `10 4 -` means `10 - 4 = 6`, not `-6`.

### 7.2 Trace of `2 4 6 + *`

| Postfix char | opr1 | opr2 | result | resultStack |
| :---- | :---- | :---- | :---- | :---- |
| 2 | – | – | – | 2 |
| 4 | – | – | – | 2 4 |
| 6 | – | – | – | 2 4 6 |
| \+ | 6 | 4 | 10 | 2 10 |
| \* | 10 | 2 | **20** | 20 |

`2 4 6 + *` \= `2 * (4 + 6)` \= **20**

### 7.3 Trace of `2 7 * 18 - 6 +`

Push 2, push 7 → `*` \= 14 → push 18 → `-` means `14 - 18 = -4` → push 6 → `+` means `-4 + 6 = 2`. **Answer: 2** (it is `(2 × 7) − 18 + 6`).

### 7.4 Other quick checks

| Postfix | Value | Meaning |
| :---- | :---- | :---- |
| `4 5 + 3 *` | 27 | `(4+5) × 3` |
| `7 3 - 2 ^` | 16 | `(7−3)²` |
| `1 2 + 3 4 + *` | 21 | `(1+2) × (3+4)` |

---

## 8\. One-page revision sheet

**Concept**

- Stack \= sequential collection, one open end \= **top**, **LIFO**, an **ADT**.

**Array stack**

- `top` \= index. Empty ⇔ `top == -1`. Full ⇔ `top == size-1`.  
- push: `top++; data[top] = item;` · pop: `item = data[top]; top--;`  
- Needs `isFull()`. Fixed size. O(1) operations.

**Linked stack**

- `top` \= pointer. Empty ⇔ `top == NULL`. Never full.  
- push: `newnode->next = top; top = newnode;`  
- pop: `delnode = top; top = delnode->next; delete delnode;`  
- No `isFull()`. Flexible size. O(1) operations.

**Applications**

- Reverse a string, undo, browser history, nesting check.  
- Balanced parentheses: push on `(`, pop on `)`; fail if pop on empty or stack not empty at end.  
- Infix → postfix: operator stack; operands straight out; pop while `precedence(top) >= precedence(ch)`.  
- Postfix evaluation: operand stack; `result = opr2 operator opr1`; first pop \= right operand.

**Traps**

1. `top++` must happen **before** the assignment in an array push.  
2. `delete` must happen **after** re-linking in a linked pop.  
3. `isFull()` is array-only.  
4. `stackTop()` never changes `top`.  
5. Operand order in postfix evaluation is `opr2 op opr1`.  
6. `isFull` uses `size - 1`, not `size`.

---

## 9\. Where to go next in this study kit

| File | What it is |
| :---- | :---- |
| `slides/Chapter08_Stack_Slides.pptx` | 30+ teaching slides for revision |
| `code/01…07*.cpp` | Full runnable demonstrations of every algorithm |
| `code/exercises/ex1…ex4` | 4 coding exercises with starter files |
| `code/exercises/solutions/` | Reference solutions |
| `exam/exam_questions_15_marks.md` | 2 structured questions × 15 marks \+ full marking scheme |

&nbsp;