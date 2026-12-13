# Chapter 8 — STACK : Study Kit

Built from **`Chapter08-Stack.pdf`**&nbsp;

## What is inside

| Folder | File | What it gives you |
| :---- | :---- | :---- |
| `slides/` | **`Chapter08_Stack_Slides.pptx`** | 39-slide teaching/revision deck: concept, LIFO, ADT, array implementation, linked-list implementation, all three applications, traces, common mistakes, summary |
| `notes/` | `chapter08_stack_study_notes.md` | Condensed notes with every algorithm, every trace table and a one-page revision sheet |
| `code/` | `01_array_stack.cpp` | Array implementation (`createStack`, `push`, `pop`, `isEmpty`, `isFull`, `stackTop`) with a full step-by-step trace |
| `code/` | `02_linked_stack.cpp` | Linked-list implementation (nodes created on push, freed on pop, destructor included) |
| `code/` | `03_balanced_parentheses.cpp` | Bracket checker with push/pop trace and a summary table |
| `code/` | `04_infix_to_postfix.cpp` | Infix → postfix (with `#` sentinel, full trace) **and** infix → prefix |
| `code/` | `05_postfix_evaluation.cpp` | Postfix evaluator with an `Opn1 / Opn2 / Result / Stack` table |
| `code/` | `06_mini_calculator.cpp` | Capstone: infix string → postfix → value (accepts your own expression on the command line) |
| `code/` | `07_extensions.cpp` | Reverse a string, undo operation, stack of objects, decimal → binary |
| `code/exercises/` | `ex1…ex4` starter files | 4 coding exercises with `// TODO` blocks and expected output |
| `code/exercises/solutions/` | `ex1…ex4_solution.cpp` | Reference solutions, all compiled and tested |
| `exam/` | **`exam_questions_15_marks.md`** | 2 structured questions, **15 marks each**, with a full marking scheme, mark-distribution table and Bloom/CLO mapping |

Build and run the code

```sh
g++ -std=c++17 -Wall -o demo 01_array_stack.cpp
./demo
```

Every `.cpp` file in `code/` compiles cleanly with `g++ -std=c++17 -Wall -Wextra`.

## Suggested study sequence (about 3 hours)

1. **20 min** — read `notes/chapter08_stack_study_notes.md` sections 1–3 (concept \+ array stack).  
2. **20 min** — run `01_array_stack` and `02_linked_stack`; predict the output before you run it.  
3. **30 min** — attempt **ex1** and **ex2** (array \+ linked stack) without looking at the solutions.  
4. **25 min** — read notes sections 5–7 (applications), then run `03`, `04`, `05`, `06`.  
5. **30 min** — attempt **ex3** and **ex4**.  
6. **45 min** — attempt the two 15-mark exam questions under timed conditions, then self-mark with the scheme.

## The five things that earn marks

1. **LIFO** — the last item pushed is the first popped.  
2. Array stack: `top` is an index; empty \= `-1`; full \= `size-1`; `isFull()` is required.  
3. Linked stack: `top` is a pointer; empty \= `NULL`; never full; `pop` \= keep node → re-link → `delete`.  
4. Balanced parentheses: push on `(`, pop on `)`; fail on pop-empty **or** stack not empty at the end.  
5. Postfix evaluation: `result = opr2 operator opr1` — the **first pop is the right operand**.  
- &nbsp;
