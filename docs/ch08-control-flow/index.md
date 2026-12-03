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
