# Chapter 8: Stack — Structured Exam-Based Questions (2 × 15 marks)

**Course:** Data Structures and Algorithms **Total:** 30 marks **Suggested time:** 45 minutes **Instructions:** Answer ALL questions. Marks for each part are shown in brackets. Show all workings for trace questions.

---

# QUESTION 1 — Stack Implementation and Operations (15 marks)

A stack can be implemented using either an array or a linked list.

**(a)** Define a **stack** and explain why it is described as a **LIFO** data structure. Give **one** real-world example and **one** computing example. **\[3 marks\]**

**(b)** The following table shows a sequence of operations performed on an initially **empty** stack `S`:

| Step | Operation |
| :---- | :---- |
| 1 | `push(S, 10)` |
| 2 | `push(S, 20)` |
| 3 | `push(S, 30)` |
| 4 | `pop(S)` |
| 5 | `push(S, 40)` |
| 6 | `push(S, 50)` |
| 7 | `pop(S)` |
| 8 | `pop(S)` |

Draw the **contents of the stack** after each step, clearly indicating the position of `top`. State the value returned by each `pop` operation. **\[5 marks\]**

**(c)** Write the **complete C++ class declaration and member function definitions** for a stack of integers implemented using an **array** of size `MAX = 5`. Your implementation must include: `createStack()`, `push()`, `pop()`, `isEmpty()`, `isFull()` and `stackTop()`. **\[5 marks\]**

**(d)** Explain **why the array-based implementation needs the `isFull()` operation while the linked-list implementation does not.** Hence state **one advantage and one disadvantage** of each implementation. **\[2 marks\]**

---

## MARKING SCHEME — QUESTION 1 (15 marks)

### (a) Definition and LIFO — 3 marks

| Point | Marks |
| :---- | :---- |
| Stack is a collection of items organised sequentially / an abstract data type in which **all insertions and deletions are restricted to one end only, called the top** | 1 |
| LIFO \= Last In First Out: the item most recently pushed is the first one popped; the last item added is the first item removed | 1 |
| Correct example of EITHER kind — real world: stack of plates / books, narrow driveway (Benz leaves first), undo history; computing: browser page-visited history, undo in an editor, bracket balancing in a compiler, reversing a string | 1 |

*Accept any valid example. Award maximum 3 marks.*

### (b) Trace table — 5 marks

| Step | Operation | Stack contents (bottom → top) | `top` (index) | Value returned |
| :---- | :---- | :---- | :---- | :---- |
| 1 | push 10 | 10 | 0 | – |
| 2 | push 20 | 10, 20 | 1 | – |
| 3 | push 30 | 10, 20, 30 | 2 | – |
| 4 | pop | 10, 20 | 1 | **30** |
| 5 | push 40 | 10, 20, 40 | 2 | – |
| 6 | push 50 | 10, 20, 40, 50 | 3 | – |
| 7 | pop | 10, 20, 40 | 2 | **50** |
| 8 | pop | 10, 20 | 1 | **40** |

**Marking:** ½ mark for each correctly drawn stack state (8 states → 4 marks) \+ 1 mark for all three popped values correct (30, 50, 40\) \= **5 marks**. *Penalty:* −1 if the stack is drawn growing from the top downwards and `top` is placed at the wrong end; −1 if a popped value is quoted as 10/20 (FIFO confusion).

### (c) Array implementation — 5 marks

```c
const int MAX = 5;

class Stack
{
private:
    int top;            // index of the top item, -1 when empty
    int data[MAX];      // array that stores the stack

public:
    Stack();            // constructor
    void createStack();
    bool isEmpty();
    bool isFull();
    void push(int newItem);
    int  pop();
    int  stackTop();
};

Stack::Stack()              { createStack(); }
void Stack::createStack()   { top = -1; }
bool Stack::isEmpty()       { return (top == -1); }
bool Stack::isFull()        { return (top == MAX - 1); }

void Stack::push(int newItem)
{
    if (isFull())
        cout << "Sorry, cannot push. Stack is full!\n";
    else
    {
        top = top + 1;          // increase top FIRST
        data[top] = newItem;    // then store the item
    }
}

int Stack::pop()
{
    if (isEmpty())
    {
        cout << "Sorry, cannot pop. Stack is empty!\n";
        return -1;
    }
    int item = data[top];       // remember the value
    top = top - 1;              // decrease top (item deleted)
    return item;
}

int Stack::stackTop()
{
    if (isEmpty()) { cout << "Stack is empty!\n"; return -1; }
    return data[top];           // peek only, top unchanged
}
```

&nbsp;

| Component | Marks |
| :---- | :---- |
| Correct data members (`top` as `int`, array, correct types) \+ `createStack()` sets `top = -1` | 1 |
| Correct `isEmpty()` and `isFull()` (`top == -1`, `top == MAX-1`) | 1 |
| `push()` with the full check **and** correct statement order (`top++` before assign) | 1 |
| `pop()` with the empty check, correct value returned and `top--` | 1 |
| `stackTop()` returns `data[top]` **without** modifying `top`, with empty check | 1 |

*Deduct ½ per structural error (wrong return type, missing `public:`, using `top` without initialising, off-by-one in `isFull`).*

### (d) isFull, advantages and disadvantages — 2 marks

- An array has a **fixed size declared at compile time**, so it can overflow → `isFull()` must be tested before `push()`. A linked list allocates nodes **dynamically** with `new` at run time and releases them with `delete`, so it only "overflows" when the heap is exhausted → `isFull()` is not needed. **(1)**  
- Advantages/disadvantages **(1)** — any correct pair, e.g.:  
  - *Array:* \+ simple, direct O(1) access, no pointer overhead; − fixed size (overflow / wasted space).  
  - *Linked list:* \+ flexible size, memory used only as needed; − extra memory for pointers, node allocation overhead, more complex code.

**Total for Question 1 \= 3 \+ 5 \+ 5 \+ 2 \= 15 marks**

---

# QUESTION 2 — Stack Applications: Bracket Balancing and Expression Evaluation (15 marks)

**(a)** A compiler uses a stack to check whether parentheses in an expression are balanced. State the general rule (algorithm) used, and state the **two** conditions under which an expression is **not** balanced. **\[3 marks\]**

**(b)** Using the algorithm in (a), trace the checking of the expression `a ( b ( c ) ) ) f` by completing a table with the columns: *Character read*, *Stack contents*, *Action taken*. Hence state whether the expression is balanced and give a reason. **\[4 marks\]**

**(c)** Convert the following **infix** expression to **postfix** using a stack. Show the **stack contents and the postfix output after each character** is processed.

> **A \* B – ( C \+ D ) \+ E**

Hence state the final postfix expression. **\[5 marks\]**

**(d)** Evaluate the postfix expression `2 4 6 + *` using a stack. Show, in a table, the character read, the two operands popped, the result, and the contents of the stack after each step. **\[3 marks\]**

**Total for Question 2 \= 15 marks**

---

## MARKING SCHEME — QUESTION 2 (15 marks)

### (a) Rule and failure conditions — 3 marks

| Point | Marks |
| :---- | :---- |
| Every `(` read is **pushed** onto the stack; every `)` read **pops** one `(` from the stack (if the stack is not empty) | 1 |
| Not balanced when a `)` is encountered while the stack is **empty** (an extra closing bracket) | 1 |
| Not balanced when the end of the string is reached and the stack **still contains** `(` (an unclosed opening bracket) | 1 |

### (b) Trace for `a ( b ( c ) ) ) f` — 4 marks

| Char read | Stack contents (bottom → top) | Action |
| :---- | :---- | :---- |
| a | (empty) | operand, ignored |
| ( | ( | push `(` |
| b | ( | operand, ignored |
| ( | ( ( | push `(` |
| c | ( ( | operand, ignored |
| ) | ( | pop |
| ) | (empty) | pop |
| ) | (empty) | **pop attempted on an EMPTY stack → fails** |
| f | – | checking stops (continue \= false) |

**Result: NOT BALANCED.** The third `)` has no matching `(`; the stack is already empty when it is read. **(4 marks: 3 for the table/states, 1 for the correct conclusion \+ reason. Award 2/4 max if the conclusion is right but the trace shows only 2 `(` pushed.)**

### (c) Infix → postfix trace for `A * B - ( C + D ) + E` — 5 marks

Stack shown bottom → top. `#` is the sentinel (or simply start with an empty stack).

| Char | Stack | Postfix |
| :---- | :---- | :---- |
| A | \# | A |
| \* | \# \* | A |
| B | \# \* | A B |
| – | \# – | A B \* |
| ( | \# – ( | A B \* |
| C | \# – ( | A B \* C |
| \+ | \# – ( \+ | A B \* C |
| D | \# – ( \+ | A B \* C D |
| ) | \# – | A B \* C D \+ |
| \+ | \# \+ | A B \* C D \+ – |
| E | \# \+ | A B \* C D \+ – E |
| end | \# | A B \* C D \+ – E \+ |

**Final postfix: `A B * C D + - E +`** (accept without spaces: `AB*CD+-E+`)

**Marking:**

- 1 mark for correctly pushing operands straight to the output in order (A B … E).  
- 2 marks for the correct handling of `*` and `-` (i.e. `A B *` then the `–` is held on the stack).  
- 1 mark for correctly unwinding the parenthesis on `)` giving `C D +`.  
- 1 mark for the final flush producing `… – E +`. *−1 if the answer reverses the operands or leaves `(` in the output.*

### (d) Evaluation of `2 4 6 + *` — 3 marks

| Char | opr1 (first pop) | opr2 (second pop) | Result | Stack after |
| :---- | :---- | :---- | :---- | :---- |
| 2 | – | – | – | 2 |
| 4 | – | – | – | 2 4 |
| 6 | – | – | – | 2 4 6 |
| \+ | 6 | 4 | 10 | 2 10 |
| \* | 10 | 2 | **20** | 20 |

**Final answer: 20** (equivalent to 2 × (4 \+ 6))

**Marking:** 1 mark for pushing the three operands; 1 mark for `4 + 6 = 10` and pushing it; 1 mark for the final `2 * 10 = 20`. Award 0 for the final step if `opr2 operator opr1` is applied in the wrong order for a non-commutative operator elsewhere in the paper.

**Total for Question 2 \= 3 \+ 4 \+ 5 \+ 3 \= 15 marks**

---

&nbsp;