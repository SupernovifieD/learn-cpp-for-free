# 8.9 Do while statements

A top-tested loop cannot put required first-pass work inside its body because the condition must be checked first. Some tasks reverse that dependency: prompt once, obtain a value, and only then decide whether the work should repeat. A `do while` loop puts the first body execution before its first test.

## Top check and bottom check

Both loop forms repeat according to a boolean condition. Their one decisive difference is which step the entry arrow reaches first.

This first path shows the top check that can reject every pass of a `while` loop.

```mermaid
flowchart TD
    accTitle: A while loop tests before entering its body
    accDescr: The while route enters its condition. True runs the body and returns to the condition, while false leaves without running the body.
    wstart([Start]) --> wtest{Condition?}
    wtest -->|yes| wbody[Body]
    wbody --> wtest
    wtest -->|no| wafter([After])
```

The false edge can reach After without visiting Body.

This second path moves the same decision below the body for `do while`.

```mermaid
flowchart TD
    accTitle: A do while loop enters its body before testing
    accDescr: The do while route enters its body, then tests its condition. True returns to the body, while false leaves the loop.
    dstart([Start]) --> dbody[Body]
    dbody --> dtest{Condition?}
    dtest -->|yes| dbody
    dtest -->|no| dafter([After])
```

The second route must visit Body before it can reach Condition. After that first pass, both forms use each test to decide between another pass and the exit.

The bottom-tested syntax is:

```cpp
do
{
    statement;
} while (condition);
```

The semicolon after the closing parenthesis is required. It ends the `do` statement after the trailing condition; it is not an accidental empty body.

## The guaranteed first pass

A checked program gives both loop forms the same false boundary. The `while` body runs zero times, but the `do while` body increments its counter before seeing that the condition is false.

```cpp title="first-test.cpp"
{{#include ../../examples/ch08/09-first-test.cpp}}
```

This output-derived table counts body executions for a limit of zero.

{{#table ../../examples/ch08/09-first-test.out header="Loop | Body runs"}}

The difference of one pass comes entirely from the entry path. It does not mean `do while` ignores its condition on later passes; every completed body is followed by a test.

> [!NOTE]
> “Runs at least once” is a promise as well as a risk. Choose `do while` only when the first body is valid without checking the repetition condition beforehand.

## Prompt, then decide whether to ask again

Input validation for a valid numeric read has a natural body-first shape: prompt, read, then decide whether the number lies in the accepted range. The variable must be declared before the loop so the trailing condition and the statement after the loop can both name it.

This checked session rejects 0 and 8 before accepting 3:

```cpp title="range.cpp"
{{#include ../../examples/ch08/09-range.cpp}}
```

```text title="Session"
{{#include ../../examples/ch08/09-range.session}}
```

The repetition condition describes values that require another pass: below 1 or above 5. When the condition becomes false, the value is in range and control continues to the acceptance message.

Only valid integer input is used here. If `std::cin` cannot read an integer, the stream needs recovery that has not yet been taught; Chapter 9 covers that separate problem.

The declaration cannot move inside the braces:

```cpp
do
{
    int number{};
} while (number < 1);
```

This fragment is rejected because `number` has block scope and its name is no longer visible in the trailing condition. Declaring it outside does not change when each input value is assigned; it changes which parts of the statement can name the one object.

Other locals that serve only one pass should remain inside the body. They leave scope before the trailing test, so use them for intermediate work that the repetition decision does not need. This keeps the longer-lived decision value distinct from temporary per-pass values.

## Choosing between the two forms

Use `while` when the condition must protect the body. A file-processing loop, for example, should not process a record before knowing one is available. Use `do while` when one valid execution must create the information that decides whether to repeat, as the prompt does here.

Many loops that appear to need a bottom test can be organized as a clear top-tested loop by performing setup before the loop. That form often keeps the exit condition near the entry arrow and makes zero passes possible. Prefer `while` unless the guaranteed first pass is part of the task's meaning.

Avoid using `do while` merely to save one written prompt. The control-flow promise matters more than removing a repeated line. If the first pass later becomes conditional, a `while` shape will adapt more directly.

When reviewing either form, start at its entry arrow and ask whether the body is valid there. If work requires a precondition, test first with `while`. If the body must establish the state that can be tested, a bottom check may describe the dependency accurately.

<details>
<summary>Check your understanding</summary>

**Question 1.** In the two path diagrams, which route reaches After without visiting Body?

<details>
<summary>Answer</summary>

The `while` route can do so when its first condition is false. The `do while` route always visits Body before its first condition.

</details>

**Question 2.** In the range session, which condition result follows input 3, and where does control go?

<details>
<summary>Answer</summary>

`number < 1 || number > 5` is false. Control leaves the loop and prints `Accepted: 3`.

</details>

**Question 3.** Why does the syntax end with a semicolon after `while (condition)`?

<details>
<summary>Answer</summary>

The trailing condition is the final part of the `do` statement, and the semicolon terminates that statement.

</details>

</details>

## Summary

- A `do while` loop executes its body before its first condition test.
- Its body therefore runs at least once, even when the first condition is false.
- Later passes occur only while the trailing condition remains true.
- The syntax requires a semicolon after the closing condition.
- A value used by the trailing condition must be declared in a scope that includes that condition.
- Prefer `while` unless a guaranteed first pass expresses the task more accurately.

## Further reading

- [The `do` statement in the C++ working draft](https://eel.is/c++draft/stmt.do)
- [Block scope of iteration substatements](https://eel.is/c++draft/stmt.iter)
