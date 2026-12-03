# 8.11 Break and continue

A loop condition describes the ordinary way a loop continues and ends, but a discovery inside the body can make the rest of that plan unnecessary. One value may prove that no later pass is useful; another may make only the remainder of the current pass irrelevant. `break` and `continue` draw those two exceptional edges explicitly.

## Two extra edges

**Break** terminates the innermost enclosing loop and continues with the statement after it. **Continue** ends only the current pass, sending control to the loop's next-cycle point.

This path adds both edges to the `for` cycle from lesson 8.10.

```mermaid
flowchart TD
    accTitle: Break leaves a loop while continue starts its next cycle
    accDescr: After the loop body begins, break goes directly after the loop. Continue goes to the for loop step. Ordinary work also reaches the step, which returns to the test.
    test{More passes?} -->|yes| body[Begin body]
    test -->|no| after[After loop]
    body --> stop{Stop all?}
    stop -->|yes: break| after
    stop -->|no| skip{Skip rest?}
    skip -->|yes: continue| step[Run step]
    skip -->|no| rest[Finish body]
    rest --> step
    step --> test
```

Notice that both statements abandon part of the normal path, but only the break edge crosses the loop boundary. In this `for` loop, continue still reaches the step before the next condition test.

Each statement is one line:

```cpp
break;
```

```cpp
continue;
```

They are useful only inside a control structure that gives the jump a destination. `break` may leave a loop or a `switch`; `continue` belongs to a loop because it requests another cycle.

## Break when later passes cannot help

The parcel program stops loading as soon as parcel 4 is blocked. There is no reason to inspect parcel 5, so `break` leaves the loop and the dispatch message runs next.

```cpp title="break.cpp"
{{#include ../../examples/ch08/11-break.cpp}}
```

```text title="Output"
{{#include ../../examples/ch08/11-break.out}}
```

The message after the loop proves that `break` does not end the function. A `return` there would leave `main` entirely, while `break` selects the local meeting point labeled After loop in the diagram.

The same keyword ended `switch` routes in [lesson 8.5](05-switch-statement-basics.md). Its rule is consistent: terminate the innermost enclosing loop or switch. In nested loops, one `break` leaves only the inner loop; the outer loop can begin its next pass.

“Innermost” is determined by the code's nesting, not by which condition appears most important. Draw a box around the nearest enclosing loop or switch: that box supplies the destination after `break`. If the intended destination is outside several boxes, one unlabelled break cannot express it.

When a result must leave several nested loops, consider moving the search into a small function and returning the result. Some low-level code uses a forward `goto` to one cleanup point for this shape, but the structured function boundary usually keeps the exit and its meaning closer together.

## Continue when only this pass is unsuitable

The next program uses every odd pass and skips the remaining work on every even pass. It prints a route before each `continue`, allowing the output to record both kinds of pass.

```cpp title="continue-trace.cpp"
{{#include ../../examples/ch08/11-continue-trace.cpp}}
```

This checked table shows where all six passes went.

{{#table ../../examples/ch08/11-continue-trace.out header="Pass | Route"}}

The skipped rows still belong to real iterations. Their `continue` edge reaches the `for` step, which increments `pass`, then the condition decides whether another body begins.

Continue is clearest when it removes a short exceptional case near the top of a body. Without it, the normal work may need another level of `if` nesting. If several continues point to different hidden updates, the path can become harder to trace than that nesting, so use the statement selectively.

Statements after `continue` in the same pass are not executed, so do not place required bookkeeping there. Work that belongs only to accepted items can remain below the transfer. Work required for every pass belongs before it or in a `for` step that continue reaches by rule.

## The while-loop update trap

A `while` loop has no separate step slot. Its `continue` edge returns to the condition, so an update written near the bottom of the body can be bypassed.

This path shows a broken arrangement in which the skipped route never changes `count`.

```mermaid
flowchart TD
    accTitle: Continue can bypass a while loop update
    accDescr: The loop tests count, chooses whether to skip, and a continue returns directly to the test with count unchanged. Only the ordinary route reaches the increment.
    test{count < 5?} -->|yes| choice{Skip pass?}
    choice -->|yes: continue| test
    choice -->|no| work[Do work]
    work --> step[Increment count]
    step --> test
    test -->|no| after[After loop]
```

If Skip pass remains true for that value, the same test and choice repeat forever. The path does not reach Increment count.

Move the update before any possible continue when every pass must make that progress. This checked loop increments first, skips even values, and prints the odd ones:

```cpp title="while-continue.cpp"
{{#include ../../examples/ch08/11-while-continue.cpp}}
```

```text title="Output"
{{#include ../../examples/ch08/11-while-continue.out}}
```

The update now occurs on every admitted pass. In a `for` loop the language routes continue through the header's step expression, which is one reason counted updates fit that form well.

## Choose the narrowest transfer

Use `continue` when the current item should be ignored but later items remain useful. Use `break` when the loop's purpose is complete or further passes cannot change the answer. Use `return` when the entire function has its result or cannot continue.

These statements should make a path shorter to understand, not hide its normal work. A loop with many early transfers may be asking for a helper function whose name explains the decision.

> [!BEST-PRACTICE]
> Keep the ordinary route visible. Before adding `break` or `continue`, identify its exact destination in the loop diagram and verify every required update still occurs.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the first diagram when Stop all is false and Skip rest is true. Which nodes run before the next condition test?

<details>
<summary>Answer</summary>

The continue edge goes to Run step, and the step then returns to More passes. Finish body is not visited.

</details>

**Question 2.** Why does `break` in the parcel program still allow `Dispatching load` to print?

<details>
<summary>Answer</summary>

Break terminates the loop, not `main`. Control continues with the statement immediately after the loop.

</details>

**Question 3.** In the second diagram, what must change to prevent one skipped count from repeating forever?

<details>
<summary>Answer</summary>

The required update must occur before the continue edge, or the loop should use a `for` header whose step is reached by continue.

</details>

</details>

## Summary

- `break` terminates the innermost enclosing loop or switch.
- `continue` ends the current loop pass and proceeds toward the next condition test.
- A `for` continue runs the step expression before retesting.
- A `while` continue can bypass an update written later in the body.
- `break` resumes after the loop, whereas `return` leaves the function.
- Use either transfer only when it makes the ordinary path clearer.

## Further reading

- [The `break` statement in the C++ working draft](https://eel.is/c++draft/stmt.break)
- [The `continue` statement in the C++ working draft](https://eel.is/c++draft/stmt.cont)
- [The `for` statement's continue behavior](https://eel.is/c++draft/stmt.for)
