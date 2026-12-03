# 8.8 Introduction to loops and while statements

Repeating a statement by copying it creates several places to update and works only when the number of repetitions is already known. A **loop** keeps one body of work and sends control back to it while a condition remains true. The condition makes repetition responsive to values that change while the program runs.

## A path with a return edge

A `while` loop is a top-tested loop: it asks permission before every pass through its body. Each pass must move the program toward a future false condition unless endless repetition is intentional.

This path follows the running-total example through its test, body, and step.

```mermaid
flowchart TD
    accTitle: A while loop tests before each pass and returns after its step
    accDescr: The loop tests whether count is at most four. A true result adds count to total and increments count before returning to the test. A false result leaves the loop.
    test{count <= 4?} -->|yes| add[Add to total]
    add --> step[Increment count]
    step --> test
    test -->|no| after[After loop]
```

Notice the back edge from the step to the same test. When the test is false at the beginning, control follows the exit edge without running the body at all.

The general form is:

```cpp
while (condition)
{
    statement;
}
```

As with an `if`, the condition is contextually converted to `bool` and the loop controls one statement. The book uses a block for that statement so the repeated region is visible and remains safe when another line is added.

One execution of the body is an **iteration**, also called a pass. A variable such as `count` that controls progress is a **loop variable**. Its initial value describes where repetition starts, the condition describes when it may continue, and the update changes the value before the next test.

The condition belongs to the edge entering the body, not to the edge leaving it. After a body finishes, control returns to the condition and computes it again using the current values. If the body changes several values used by the condition, all of those changes are visible to the next decision.

A loop's body implicitly has its own block scope even when the controlled statement is not written with braces. A local defined inside that body is created again for each pass and its name is unavailable after the loop. A value that must help form the next condition is therefore usually defined before the loop or updated through a loop variable already visible to the condition.

## Trace every pass

The checked program behind the first diagram adds the integers from 1 through 4. It prints the loop variable and total after the addition but before `count` is incremented.

```cpp title="while-trace.cpp"
{{#include ../../examples/ch08/08-while-trace.cpp}}
```

This table is generated from that program's checked output.

{{#table ../../examples/ch08/08-while-trace.out header="Pass | Count | Total"}}

Read one row as one completed body. The fourth body leaves `count` as 4 and `total` as 10; the step then changes `count` to 5, and the next test selects the exit edge.

The same changes can be plotted as a running quantity. A separate checked program emits the chart's two fields without hand-written data.

<details>
<summary>The program behind this chart</summary>

```cpp title="running-total.cpp"
{{#include ../../examples/ch08/08-running-total.cpp}}
```

</details>

This chart shows the accumulated total after each pass.

{{#chart bar ../../examples/ch08/08-running-total.out x="Pass" y="Running total" caption="Total after each while-loop pass"}}

The bars start at zero and grow by the current `count`, so their changes are 1, 2, 3, and 4 rather than a fixed amount.

The exact point where a program prints its trace matters. This program prints after adding but before incrementing, so each row pairs the old `count` with the new `total`. Moving the output below `++count` would describe the same computation with different row labels, which is why a trace should state where its snapshot is taken.

> [!TIP]
> When a loop behaves unexpectedly, make a trace table with one row per pass. Record values at one consistent point in the body so adjacent rows can be compared.

## Conditions that eventually change

The update is ordinary code, not a hidden part of `while`. Forgetting `++count` in the running-total program leaves `count` equal to 1, so `count <= 4` never becomes false. The program repeats until it is stopped from outside.

An intentional endless loop is commonly written as this fragment:

```cpp
while (true)
{
    doWork();
}
```

The fragment is not run by the book because it has no exit path. Real long-running programs still need a deliberate way to shut down, which later facilities can provide.

A countdown changes the variable in the other direction: start above zero, test `count > 0`, and decrement after each body. The direction of the update and the boundary in the condition must agree. Incrementing a value while testing whether it remains above zero would move away from the exit instead.

Changing the loop variable in more than one place makes that progress harder to prove. A branch that increments `count` while the bottom of the body increments it again can skip values; a branch that omits the only increment can repeat one value forever. Keep the normal update in one predictable location unless different routes intentionally make different progress.

Remainders can schedule periodic work. Inside a counting loop, `count % 3 == 0` selects every third count, using the repeating remainder pattern from [lesson 6.3](../ch06-operators/03-remainder-and-exponentiation.md). The loop provides repetition; the `if` chooses which passes perform the extra work.

## Loops inside loops

A loop body can contain another loop. The inner loop completes all its passes for each one pass of the outer loop, so both variables need their own starting value, condition, and update.

The following checked program visits two rows and three columns using nested `while` loops.

<details>
<summary>The program behind this table</summary>

```cpp title="nested-whiles.cpp"
{{#include ../../examples/ch08/08-nested-whiles.cpp}}
```

</details>

This table records the pair visited on every inner-loop pass.

{{#table ../../examples/ch08/08-nested-whiles.out header="Row | Column"}}

Column returns to 1 inside each outer pass. If its initialization were placed before the outer loop, the second row would begin with column already equal to 4 and its inner body would run zero times.

Nesting increases the number of paths to trace. Give each counter a descriptive name such as `row` or `column`, align the braces, and trace the inner loop separately before combining it with the outer loop.

## Repeat until a sentinel arrives

Not every loop counts toward a fixed boundary. A **sentinel value** is a value reserved to mean “stop”; the body can process ordinary values until that marker appears.

This session accepts valid integers, adds each nonzero value, and uses 0 as the sentinel:

```cpp title="until-zero.cpp"
{{#include ../../examples/ch08/08-until-zero.cpp}}
```

```text title="Session"
{{#include ../../examples/ch08/08-until-zero.session}}
```

The first read happens before the loop because `while` must have a value to test. Each successful pass reads the next value at the end, preparing the next test. The input file contains valid integers; recovering from failed input belongs to Chapter 9.

This repeated read appears in two places, which is a tradeoff of a top-tested sentinel loop. Lesson 8.9 introduces a bottom-tested form that can place a required first read inside the body.

Choose a sentinel that cannot also be ordinary data. Here zero means stop, so the program cannot add a genuine zero as a meaningful entry—but adding zero would not change the total anyway. In a different task, a separate count or an out-of-band command might preserve every numeric value as usable data.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the first diagram starting with `count` equal to 5. Which node runs first, and does the body add anything?

<details>
<summary>Answer</summary>

The condition node runs first. `count <= 4` is false, so control goes directly to After loop and nothing is added.

</details>

**Question 2.** Extend the trace table by changing the program's upper boundary to 5. What is the next row?

<details>
<summary>Answer</summary>

The next row is `5 | 5 | 15`: the fifth pass adds 5 to the previous total of 10.

</details>

**Question 3.** Why is `column` initialized inside the outer loop in the nested example?

<details>
<summary>Answer</summary>

Each row needs a fresh inner loop beginning at column 1. An initialization before the outer loop would happen only once.

</details>

</details>

## Summary

- A loop repeats one body instead of duplicating its statements.
- A `while` loop tests its condition before every pass, so it may run zero times.
- A loop variable needs a start, a continuation condition, and an update that approaches the exit.
- A trace table records values at one consistent point during each iteration.
- An inner loop completes for every pass of its enclosing loop.
- A sentinel value can end repetition when the pass count is not known in advance.

## Further reading

- [The `while` statement in the C++ working draft](https://eel.is/c++draft/stmt.while)
- [General iteration-statement rules in the C++ working draft](https://eel.is/c++draft/stmt.iter)
