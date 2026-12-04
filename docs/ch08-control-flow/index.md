# 8. Control Flow

A program normally advances to the next statement, but useful programs must choose, repeat, skip, and sometimes stop. **Control flow** is the route execution takes through those possibilities. This chapter turns that route into a picture before attaching C++ syntax to each kind of path.

This concept map follows the decisions that can redirect the next step.

```mermaid
flowchart TD
    accTitle: The main ways control flow changes the next statement
    accDescr: Straight-line execution can reach a branch, repeat work in a loop, jump to another point, or halt the program.
    next[Run next statement] --> branch[Choose a branch]
    branch --> loop[Repeat a path]
    loop --> jump[Jump elsewhere]
    jump --> halt[Stop the program]
```

The arrows give the chapter's reading order; a real program can combine these paths in many arrangements.

## What you will be able to do after this chapter

- Trace the exact path selected by an `if` statement or `switch`.
- Choose braces and early returns that keep branches unambiguous.
- Draw and reason about `while`, `do while`, and `for` loop passes.
- Use `break` and `continue` without losing track of the next step.
- Distinguish returning from `main`, normal early termination, and abnormal termination.
- Build and share a seeded standard random-number engine.

## Lessons in this chapter

- [8.1 Control flow introduction](01-control-flow-introduction.md): a map of straight-line execution, branches, loops, jumps, and halts.
- [8.2 If statements and blocks](02-if-statements-and-blocks.md): making the one controlled statement hold a clear block of work.
- [8.3 Common if statement problems](03-common-if-statement-problems.md): dangling `else`, empty bodies, mistaken assignment, and deep nesting.
- [8.4 Constexpr if statements](04-constexpr-if-statements.md): choosing a branch while the program is compiled.
- [8.5 Switch statement basics](05-switch-statement-basics.md): dispatching one integral value to an exact constant label.
- [8.6 Switch fallthrough and scoping](06-switch-fallthrough-and-scoping.md): stopping, sharing, or deliberately continuing a case route.
- [8.7 Goto statements](07-goto-statements.md): reading an unrestricted local jump and preferring structured paths.
- [8.8 Introduction to loops and while statements](08-introduction-to-loops-and-while-statements.md): following a tested return edge through counted, nested, and sentinel-driven repetition.
- [8.9 Do while statements](09-do-while-statements.md): moving the condition below a body that must run once.
- [8.10 For statements](10-for-statements.md): keeping a counted loop's start, test, and step together.
- [8.11 Break and continue](11-break-and-continue.md): leaving a loop or skipping the rest of one pass without losing the next destination.
- [8.12 Halts (exiting your program early)](12-halts-exiting-your-program-early.md): distinguishing normal cleanup and status reporting from an abnormal stop.
- [8.13 Introduction to random number generation](13-introduction-to-random-number-generation.md): treating a pseudo-random generator as a deterministic state machine selected by a seed.
- [8.14 Generating random numbers using Mersenne Twister](14-generating-random-numbers-using-mersenne-twister.md): separating seed material, a standard engine, and an integer distribution.
- [8.15 Global random numbers (Random.h)](15-global-random-numbers-random-h.md): sharing one continuing inline engine across a multi-file program.
- [8.x Chapter 8 summary and quiz](x-summary-and-quiz.md): tracing control paths and applying branches, loops, transfers, and random state in checked programs.
