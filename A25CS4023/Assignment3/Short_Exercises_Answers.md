# Assignment 3 - Short Exercises

SUN RUOYU - A25CS4023 - Section 03


SUN RUOYU    A25CS4023    Section 03  
SCSE2103 - Data Structures and Algorithms

Written answers use the numbering in SHORT_EXERCISES. The completed functions and a runnable demonstration are in Short_Exercises.cpp. Tasks A-F are completed separately in Q1_STUDENT_TODO.cpp.

## Starting list

| Node | Matric | Name | Mark |
| --- | --- | --- | --- |
| s1 | 1005 | Ali | 78.5 |
| s2 | 1002 | Siti | 66.0 |
| s3 | 1009 | Ahmad | 91.0 |
| s4 | 1001 | Muthu | 55.5 |
| s5 | 1007 | Wei | 83.0 |

The forward order is s1, s2, s3, s4, s5. head points to s1 and tail points to s5. The two end links are nullptr.

## Exercise 1 - Predict the output

```cpp
1002 1009 Ahmad 1007
```

(a) A reaches s2. B goes from s2 to s3 and back to s2, so C prints 1002. D reaches s3 and E prints 1009. F reaches s3 again, G prints Ahmad, and H walks to s5 before I prints 1007.

(b) None of lines A-I reads s1->prev. A backward traversal needs this boundary to be nullptr. In the supplied aggregate initialisation, omitted pointer members are value-initialised to null anyway; setting the boundary explicitly in Task B makes the intended links clear.

(c) Using only prev links from tail:

```cpp
cout << tail->prev->prev->prev->matric << " ";
```

## Exercise 2 - Find the mistakes, part 1

(a) Three existing lines are wrong: head = &s1 must be head = s1; tail = s4 must be tail = s5; s5.prev = s4 must be s5->prev = s4. Also add s1->prev = nullptr.

(b) As written, the program does not compile. If only the syntax errors are fixed, the incorrect tail starts backward display at s4: 1001, 1009, 1002, 1005. It skips s5. An indeterminate s1->prev would then cause undefined behaviour; the supplied aggregate initialisers initialise that omitted pointer to null.

(c) There are 12 assignment statements: head and tail, four forward links, four backward links and two null boundaries. Counting just the node-link assignments gives 10.

## Exercise 3 - Find the mistakes, part 2

(a) The forward function prints 1005, 1002, 1009, 1001 and skips s5. It also dereferences null if called on an empty list. The backward function skips s5, prints 1001, 1009, 1002, 1005, and then calls printNode(nullptr), which is undefined behaviour.

(b) Use while (current != nullptr) in both functions. Print the current node first, then move with next for forward traversal or prev for backward traversal.

## Exercise 4 - Trace deleteLast on two nodes

| After line | head | tail | tail->next |
| --- | --- | --- | --- |
| Before call | s1 | s2 | nullptr |
| 3: victim = tail | s1 | s2 | nullptr |
| 4: tail = tail->prev | s1 | s1 | s2 |
| 5: tail->next = nullptr | s1 | s1 | nullptr |
| 6: delete victim | s1 | s1 | nullptr |

(a) At entry head and tail point to different nodes, so the single-node branch does not run. Line 6 frees s2 after the links have been updated.

(b) The second call enters the single-node branch, deletes s1 and sets both head and tail to nullptr. (c) The third call returns immediately because the list is empty.

## Exercise 5 - countNodes and maxMark

```cpp
int countNodes(Node* head) {
    int count = 0;
    for (Node* c = head; c != nullptr; c = c->next) count++;
    return count; }
double maxMark(Node* head) {
    double best = head == nullptr ? 0.0 : head->mark;
    for (Node* c = head; c != nullptr; c = c->next) if (c->mark > best) best = c->mark;
    return best; }
```

(a) The count is 5 and the highest mark is 91.0, belonging to Ahmad (1009). Initialising best from the first node also handles a list whose marks are all negative. An empty list returns 0 and 0.0.

(b) For printBackwardFromHead, return immediately if head is null. Otherwise follow next until c->next is null, then print and follow prev until c is null. The complete function is included in the source.

## Exercise 6 - insertFront and deleteFirst

```cpp
Node* node = new Node{m, n, mk, nullptr, nullptr};
node->next = head;
if (head == nullptr) tail = node;
else head->prev = node;
head = node;
```

(a) After inserting Zara (1000), head points to Zara and tail still points to Wei (1007). Zara->next points to Ali, Ali->prev points to Zara, and Zara->prev is null.

(b) On an empty list, both head and tail point to Zara and both of her links are null. (c) deleteFirst handles the same three cases as deleteLast:

```cpp
if (head == nullptr) return;
if (head == tail) {
    delete head;
    head = nullptr;
    tail = nullptr;
    return;
}
Node* victim = head;
head = head->next;
head->prev = nullptr;
delete victim;
```

## Exercise 7 - deleteByMatric

After finding c, return false if it is null. Otherwise update the relevant links before deleting c:

```cpp
if (head == tail) {
    head = nullptr;
    tail = nullptr;
} else if (c == head) {
    head = c->next;
    head->prev = nullptr;
} else if (c == tail) {
    tail = c->prev;
    tail->next = nullptr;
} else {
    c->prev->next = c->next;
    c->next->prev = c->prev;
}
delete c;
```

(a) Applying the four requested calls in order gives:

| Target | Result | Remaining forward order |
| --- | --- | --- |
| 1005 | true | 1002, 1009, 1001, 1007 |
| 1009 | true | 1002, 1001, 1007 |
| 1007 | true | 1002, 1001 |
| 2020 | false | 1002, 1001 |

(b) delete c must come after the link updates because those updates read c->next and c->prev. Reading them after deletion would access freed memory.

(c) For the only node, clear both ends. For the head, move head and clear its prev. For the tail, move tail and clear its next. For a middle node, head and tail stay the same and the two neighbours are linked together.

## Exercise 8 - printRange

```cpp
bool any = false;
for (Node* c = head; c != nullptr; c = c->next) {
    if (c->matric >= low && c->matric <= high) {
        printNode(c);
        any = true;
    }
}
if (!any) cout << "(none)" << endl;
```

(a) For the inclusive range 1000 to 1005, the forward output is:

```cpp
1005 Ali      78.5
1002 Siti     66.0
1001 Muthu    55.5
```

(b) For the inclusive range 1003 to 1006, the output is:

```cpp
1005 Ali      78.5
```

(c) any records whether a matching node was printed. This lets the function print (none) only when there are no matches. The supplied answer key leaves out 1001 in (a) and overlooks 1005 in (b); both satisfy the stated inclusive bounds.

## Exercise 9 - Reverse the list in place

```cpp
Node* c = head;
while (c != nullptr) {
    Node* saved = c->next;
    c->next = c->prev;
    c->prev = saved;
    c = saved;
}
Node* oldHead = head;
head = tail;
tail = oldHead;
```

(a) Forward after reversal: 1007, 1001, 1009, 1002, 1005. Backward after reversal: 1005, 1002, 1009, 1001, 1007. No nodes are allocated or deleted.

(b) After swapping the links, c->next is the old prev. Starting at the old head, c = c->next therefore becomes null immediately and leaves the rest of the list unreversed. In other starting configurations it may revisit nodes. The safe step is the saved old next, equivalently the new prev. An infinite loop is not guaranteed by the stated five-node example.

(c) For five nodes, keep s1 and s2 fixed and reverse s3, s4, s5. The result is 1005, 1002, 1007, 1001, 1009. Changing two lines in the full-list loop is insufficient because the suffix must be disconnected and then reattached. reverseSecondHalf in the source uses these boundary updates:

```cpp
// before is s2; second is s3.
Node* second = before->next;
before->next = nullptr;
second->prev = nullptr;
reverse(second, tail);
before->next = second;
second->prev = before;
```

The general version starts the second half at index floor(n/2), using zero-based indexing. For odd lengths, the middle node belongs to the second half.

## Exercise 10 - Insert after a given matric

Search for c first. Return false before allocating if the target is absent. Once it is found:

```cpp
Node* node = new Node{m, n, mk, c->next, c};
if (c->next == nullptr) tail = node;
else c->next->prev = node;
c->next = node;
return true;
```

(a) The target node gets a new next link. Its former successor, if any, gets a new prev link. The new node points back to the target and forward to the former successor.

(b) Update tail when c was the old tail. (c) Inserting 1010 Zara after 1007 gives forward order 1005, 1002, 1009, 1001, 1007, 1010. Backward order is 1010, 1007, 1001, 1009, 1002, 1005. The new tail->next is null, so both traversals remain valid.

## Exercise 11 - Sort by mark

Keep the supplied nested loops and swap all three data fields when i->mark is greater than j->mark. The node links stay in place:

```cpp
int m = i->matric;
string n = i->name;
double mk = i->mark;
i->matric = j->matric;
i->name = j->name;
i->mark = j->mark;
j->matric = m;
j->name = n;
j->mark = mk;
```

(a) The ascending order is:

```cpp
1001 Muthu    55.5
1002 Siti     66.0
1005 Ali      78.5
1007 Wei      83.0
1009 Ahmad    91.0
```

(b) Swapping complete records preserves the relationship between matric, name and mark. It also preserves every next and prev link, including the two boundaries. The supplied loops compare non-adjacent nodes, so they implement an exchange sort rather than adjacent bubble swaps; the required ascending result is the same.

(c) Swapping links would require updating each swapped node and its neighbours. If either swapped node was an end, head or tail must also change. Adjacent nodes need separate care to avoid self-links.

## Exercise 12 - Class version

DoublyLinkedList in Short_Exercises.cpp owns private head and tail pointers. Its constructor initialises both to nullptr. insertBack links a newly allocated node at the tail. The class includes forward and backward display, searchByMatric, size and deleteLast, plus insertFront for the slide-deck exercise.

(a) Member functions can access the object's own head and tail directly, so callers do not pass them as arguments.

(b) For the local students object in main, the destructor runs when main leaves its scope. It also runs during normal scope exit caused by an exception. A dynamically allocated object is destroyed when delete is applied to it.

(c) delete head; delete tail; does not traverse the chain. For several nodes it leaks the middle nodes, and for one node it deletes the same object twice. The destructor calls destroyList, which saves the next pointer before deleting each node. Copying is disabled to prevent two objects from owning the same chain.

(d) After inserting the five students, size returns 5 and the forward and backward sequences match Task C. Deleting the last two leaves 1005, 1002, 1009. The Task E searches produce:

```cpp
Search matric#: 1009:
1009 Ahmad    91.0

Search matric#: 9999:
record not found
```

The supplied main actually searches for 2020 below the 9999 caption. I kept this given code unchanged. Both numbers are absent, so the search result is the same.

## Slide-deck exercise coverage

Slide exercises 1-8 correspond to worksheet exercises 1, 2, 4, 5, 6, 7, 9 and 12. Worksheet exercises 3, 8, 10 and 11 are also completed. Reversing a singly linked list needs a separate previous pointer and a saved next pointer because each node has no prev link.
