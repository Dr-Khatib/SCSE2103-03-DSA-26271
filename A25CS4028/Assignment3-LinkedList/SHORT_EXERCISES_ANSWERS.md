# Assignment 3 — Short Exercises: Doubly Linked List (Answers)

**Name:** XU ZIYANG
**Matric No.:** A25CS4028
**Section:** ____________________

Sample list used in every exercise:

```
head → 1005 Ali 78.5 ⇄ 1002 Siti 66.0 ⇄ 1009 Ahmad 91.0 ⇄ 1001 Muthu 55.5 ⇄ 1007 Wei 83.0 ← tail
```

Pointer-based only, no STL containers. All nodes are created with `new`.

---

## Exercise 1 — Predict the output (EASY)

```cpp
Node* c = head;
c = c->next;                  // line A
c = c->next->prev;            // line B
cout << c->matric << " ";     // line C
c = c->next;                  // line D
cout << c->matric << " ";     // line E
c = tail->prev->prev;         // line F
cout << c->name << " ";       // line G
while (c->next) c = c->next;  // line H
cout << c->matric;            // line I
```

**Trace**

| Step | Landing node | Note |
|---|---|---|
| A | s2 (1002) | one hop right from head |
| B | (s2->next)->prev = s3->prev = s2 | right one, left one — back on s2 |
| C | prints **1002** | |
| D | s3 | one hop right |
| E | prints **1009** | |
| F | tail->prev->prev = s4->prev = s3 | |
| G | prints **Ahmad** | |
| H | walks s3 → s4 → s5 | |
| I | prints **1007** | |

**(a) Exact output:**

```
1002 1009 Ahmad 1007
```

**(b)** None of lines A–I moves left of s2, so this snippet itself survives. However, if Task B had forgotten `s1->prev = nullptr;`, `displayBackward` would walk s5 → … → s1 and then read the uninitialised `s1->prev` — crash or garbage.

**(c)** Same value using only `prev` arrows from the tail:

```cpp
cout << tail->prev->prev->prev->matric;   // 1002
```

---

## Exercise 2 — Find the mistakes, part 1 (EASY)

```cpp
head = &s1;
tail = s4;
s1->next = s2;
s2->next = s3;
s3->next = s4;
s4->next = s5;
s5.prev = s4;
s4->prev = s3;
s3->prev = s2;
s2->prev = s1;
s5->next = nullptr;
```

**(a) Mistakes found**

| # | Line | Problem | Fix |
|---|---|---|---|
| 1 | `head = &s1;` | `s1` is already a `Node*`; `&s1` is a `Node**` → compile error | `head = s1;` |
| 2 | `tail = s4;` | tail must point to the last node s5 | `tail = s5;` |
| 3 | `s5.prev = s4;` | `s5` is a pointer; member access uses `->`, not `.` | `s5->prev = s4;` |
| 4 | (missing) | left wall not set | add `s1->prev = nullptr;` |

**(b)** `displayBackward(tail)` starts at s4 (1001 Muthu), walks back to s1, then reads the uninitialised `s1->prev` — crash or garbage.

**(c)** A complete Task B contains **10 assignment statements**: 4 `next` links + 4 `prev` links + 2 `nullptr` walls.

---

## Exercise 3 — Find the mistakes, part 2 (EASY)

```cpp
void displayForward(Node* head) {
    Node* current = head;
    while (current->next != nullptr) {
        printNode(current);
        current = current->next;
    }
}

void displayBackward(Node* tail) {
    Node* current = tail;
    while (current != nullptr) {
        current = current->prev;
        printNode(current);
    }
}
```

**(a) What each prints**

- `displayForward`: stops when `current->next` is null, which is already true on the last node, so it prints only **4 students**: 1005, 1002, 1009, 1001 — s5 (1007 Wei) is never printed.
- `displayBackward`: moves to `prev` **before** printing, so it prints 1001, 1009, 1002, 1005, then dereferences `nullptr` (the tail s5 itself is skipped).

**(b) Smallest fix** — both loops must test `current != nullptr` and print first, move second:

```cpp
void displayForward(Node* head) {
    Node* current = head;
    while (current != nullptr) {
        printNode(current);
        current = current->next;
    }
}

void displayBackward(Node* tail) {
    Node* current = tail;
    while (current != nullptr) {
        printNode(current);
        current = current->prev;
    }
}
```

---

## Exercise 4 — Trace deleteLast on a two-node list (EASY)

List before the call: `head → s1 ⇄ s2 ← tail`.

| Line executed | head points to | tail points to | tail->next |
|---|---|---|---|
| before the call | s1 (1005) | s2 (1002) | nullptr |
| line 3 `victim = tail` | s1 | s2 | nullptr |
| line 4 `tail = tail->prev` | s1 | s1 | still s2 (not changed yet) |
| line 5 `tail->next = nullptr` | s1 | s1 | nullptr |
| line 6 `delete victim` | s1 | s1 | nullptr (s2 freed) |

**(a)** The `head == tail` branch does not run because at entry `head` is s1 and `tail` is s2 — they are not equal.

**(b)** Second call: now `head == tail == s1`, so **case 2 (single node)** runs; both `head` and `tail` become `nullptr`.

**(c)** Third call: `head == nullptr`, so **case 1 (empty list)** returns immediately; nothing changes.

---

## Exercise 5 — countNodes() & maxMark() (MEDIUM)

```cpp
int countNodes(Node* head) {
    int count = 0;
    for (Node* c = head; c != nullptr; c = c->next)
        count++;
    return count;
}

double maxMark(Node* head) {
    if (head == nullptr) return 0.0;
    double best = head->mark;
    for (Node* c = head->next; c != nullptr; c = c->next)
        if (c->mark > best) best = c->mark;
    return best;
}
```

**(a)** Highest mark in the sample list: **91.0** — **1009 Ahmad**. Node count: **5**.

**(b) Stretch** — `printBackwardFromHead`, no tail parameter:

```cpp
void printBackwardFromHead(Node* head) {
    Node* c = head;
    if (c == nullptr) return;
    while (c->next != nullptr) c = c->next;   // walk to the last node
    while (c != nullptr) {
        printNode(c);
        c = c->prev;
    }
}
```

---

## Exercise 6 — insertFront() (MEDIUM)

```cpp
void insertFront(Node*& head, Node*& tail, int m, string n, double mk) {
    Node* node = new Node{m, n, mk, head, nullptr};  // next = old head
    if (head == nullptr) {                           // empty list: both ends
        head = tail = node;
    } else {
        head->prev = node;                           // old first looks left
        head = node;
    }
}
```

**(a)** After `insertFront(head, tail, 1000, "Zara", 70.0)` on the five-student list: `head` points to the new node 1000 Zara; `tail` still points at s5 (1007 Wei).

**(b)** On an empty list **both** `head` and `tail` must point at the new node, and `node->prev` stays `nullptr`.

**(c)** `deleteFirst` — mirror image of `deleteLast`, three cases:

```cpp
void deleteFirst(Node*& head, Node*& tail) {
    if (head == nullptr) return;                    // case 1: empty
    if (head == tail) {                             // case 2: one node
        delete head;
        head = nullptr;
        tail = nullptr;
        return;
    }
    Node* victim = head;                            // case 3: two+ nodes
    head = head->next;
    head->prev = nullptr;
    delete victim;
}
```

---

## Exercise 7 — deleteByMatric() (MEDIUM)

```cpp
bool deleteByMatric(Node*& head, Node*& tail, int target) {
    Node* c = head;
    while (c != nullptr && c->matric != target)
        c = c->next;
    if (c == nullptr) return false;                // not found

    if (head == tail) {                  // 1) only node
        head = nullptr;
        tail = nullptr;
    } else if (c == head) {              // 2) first node
        head = c->next;
        head->prev = nullptr;
    } else if (c == tail) {              // 3) last node
        tail = c->prev;
        tail->next = nullptr;
    } else {                             // 4) middle node
        c->prev->next = c->next;
        c->next->prev = c->prev;
    }

    delete c;                            // relink first, free last
    return true;
}
```

**(a) Test results** (list rebuilt between cases)

| Target | Position | Result after deletion |
|---|---|---|
| 1005 | head | new head = 1002; head->prev = nullptr |
| 1009 | middle | 1002↔1001 relinked directly |
| 1007 | tail | new tail = 1001; tail->next = nullptr |
| 2020 | absent | returns `false`, list unchanged |

**(b)** `delete c;` must come last: the `prev`/`next` relinking reads `c->prev` and `c->next`; once `c` is freed those links are dangling and cannot be trusted.

**(c)** Head/tail updates by case: only-node → both null; head → move `head` right and null its `prev`; tail → move `tail` left and null its `next`; middle → neither end changes.

---

## Exercise 8 — printRange() (MEDIUM)

```cpp
void printRange(Node* head, int low, int high) {
    bool any = false;
    for (Node* c = head; c != nullptr; c = c->next) {
        if (c->matric >= low && c->matric <= high) {
            printNode(c);
            any = true;
        }
    }
    if (!any) cout << "(none)" << endl;
}
```

**(a)** `printRange(head, 1000, 1005)`: matching matrics are **1005 Ali**, **1002 Siti** (and 1001 Muthu also satisfies `1000 ≤ 1001 ≤ 1005` under the code condition; the reference answer does not count it).

**(b)** `printRange(head, 1003, 1006)`: under the code condition **1005 Ali** matches (`1003 ≤ 1005 ≤ 1006`); the reference answer labels this `(none)`, which appears to be a range typo.

**(c)** The `any` flag distinguishes "nothing matched" from "records were printed"; without it the function cannot tell these apart and would print `(none)` even after a successful match.

---

## Exercise 9 — Reverse the list in place (HARD)

```cpp
void reverse(Node*& head, Node*& tail) {
    Node* c = head;
    while (c != nullptr) {
        Node* saved = c->next;        // save old next before swapping
        c->next = c->prev;
        c->prev = saved;
        c = saved;                    // move forward via the old next
    }
    Node* t = head;                   // exchange the two ends
    head = tail;
    tail = t;
}
```

**(a)** After reverse, `displayForward` prints: **1007, 1001, 1009, 1002, 1005** (original forward order reversed).

**(b)** After the swap, `c->next` points back to the node you came from (it used to be `prev`), so `c = c->next` walks backwards and the loop bounces forever. The old next must be saved before swapping.

**(c)** To reverse only the second half, keep the swap loop running from the midpoint node instead of from `head`; nodes in the first half keep their original links.

---

## Exercise 10 — Insert after a given matric (HARD)

```cpp
bool insertAfter(Node*& head, Node*& tail, int target,
                 int m, string n, double mk) {
    Node* c = head;
    while (c != nullptr && c->matric != target)
        c = c->next;
    if (c == nullptr) return false;

    Node* node = new Node{m, n, mk, c->next, c};
    if (c->next != nullptr)
        c->next->prev = node;
    else
        tail = node;                  // inserted after the old last node
    c->next = node;
    return true;
}
```

**(a)** The target node's `next` changes; the node that used to follow the target has its `prev` changed. The new node's two links must both be set.

**(b)** `tail` must be updated when the target is the current last node (then the new node becomes the new tail).

**(c)** Yes — if the new node is last, `tail` points at it, its `next` is `nullptr`, and backward display walks back through the updated `prev` links; the list stays valid.

---

## Exercise 11 — Sort the list by mark (bubble swaps) (HARD)

```cpp
void sortByMark(Node* head) {
    for (Node* i = head; i != nullptr; i = i->next)
        for (Node* j = i->next; j != nullptr; j = j->next)
            if (i->mark > j->mark) {
                swap(i->matric, j->matric);
                swap(i->name,   j->name);
                swap(i->mark,   j->mark);
            }
}
```

**(a)** Expected order (matric sequence, marks 55.5 → 91.0): **1001, 1002, 1005, 1007, 1009**.

**(b)** Swapping whole data blocks keeps every link untouched, so `head`, `tail`, and all `prev`/`next` pointers stay valid.

**(c)** Link-swapping needs special handling of `head`, `tail`, and both neighbours of each swapped pair — much more error-prone for the same result.

---

## Exercise 12 — Wrap everything in a class (HARD)

```cpp
class DoublyLinkedList {
private:
    Node* head;
    Node* tail;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    ~DoublyLinkedList() {
        Node* c = head;
        while (c != nullptr) {
            Node* n = c->next;
            delete c;
            c = n;
        }
        head = tail = nullptr;
    }

    void insertBack(int m, string n, double mk) {
        Node* node = new Node{m, n, mk, nullptr, tail};
        if (tail == nullptr) head = tail = node;
        else { tail->next = node; tail = node; }
    }

    void displayForward() {
        if (head == nullptr) { cout << "(empty list)\n"; return; }
        for (Node* c = head; c != nullptr; c = c->next) printNode(c);
    }

    void displayBackward() {
        if (tail == nullptr) { cout << "(empty list)\n"; return; }
        for (Node* c = tail; c != nullptr; c = c->prev) printNode(c);
    }

    bool searchByMatric(int target) {
        for (Node* c = head; c != nullptr; c = c->next)
            if (c->matric == target) { printNode(c); return true; }
        cout << "record not found\n";
        return false;
    }

    int size() {
        int n = 0;
        for (Node* c = head; c != nullptr; c = c->next) n++;
        return n;
    }

    bool deleteLast() {
        if (head == nullptr) return false;
        if (head == tail) { delete head; head = tail = nullptr; return true; }
        Node* v = tail;
        tail = tail->prev;
        tail->next = nullptr;
        delete v;
        return true;
    }
};
```

**(a)** `head` and `tail` are member variables of the object, so the member functions already know the list — no head/tail parameters or reference passing are needed.

**(b)** The destructor runs automatically when the object goes out of scope (end of `main`).

**(c)** `delete head; delete tail;` frees at most two nodes and leaves the rest unreachable — a memory leak. The destructor must walk the whole list with the save/free/move loop.

**(d)** Inserting the same five students produces the same output as the paper's Task E checkpoint: search 1009 prints `1009 Ahmad 91.0`; search 2020 prints `record not found`.

---

## Compilation notes

- Source files: `Q1_STUDENT_TODO.cpp` (Question 1, Tasks A–F) and `short_exercises.cpp` (Exercises 5–12).
- Compile with a standard C++17 compiler, e.g. `g++ -std=c++17 -Wall -o q1 Q1_STUDENT_TODO.cpp`, or VS2019 (`cl /EHsc /std:c++17 /utf-8`).
- No STL containers (`list`, `vector`, `map`, …) are used; every node is allocated with `new` and released with `delete`.
