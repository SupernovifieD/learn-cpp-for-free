# 8.10 For statements

Counting loops usually need three pieces that must stay coordinated: an initial counter value, a boundary test, and a step after each pass. Spreading them across a `while` loop makes it possible to overlook one when reading or editing. A `for` statement gathers those three control decisions into one header while keeping the repeated work in a body.

## Four parts, one cycle

The header is compact, but its parts do not run at the same time. Initialization happens once; the test happens before every possible pass; and the step happens after every completed body.

This path shows the execution order for a counter beginning at zero.

```mermaid
flowchart TD
    accTitle: A for loop starts once, then cycles through test, body, and step
    accDescr: Count is initialized to zero once. The loop tests count less than five, runs the body on true, increments count, and returns to the test. A false test leaves the loop.
    start[count = 0 once] --> test{count < 5?}
    test -->|yes| body[Run body]
    body --> step[Increment count]
    step --> test
    test -->|no| after[After loop]
```

Notice that no arrow returns to initialization. The back edge reaches the test only after the step, so `count` is 0 for the first body and 5 for the first failing test.

The general form is:

```cpp
for (initialization; condition; step)
{
    statement;
}
```

The first semicolon ends the initialization statement. The second separates the continuation condition from the expression performed after each pass. The body remains one statement, and the book again uses a block to show its boundary.

You can read the loop as a compact `while` arrangement: perform initialization, test, run the body, perform the step, and return to the test. That reading is a reasoning tool rather than a request to rewrite the code. It exposes where each side effect occurs and makes clear that the step is skipped when the test is already false.

The condition is optional in the grammar, but when it is present its value is computed afresh before each pass. The step is also an expression rather than a special increment slot; `++count` is customary because one small, visible change makes the next boundary straightforward to predict.

A typical header defines its counter in the initialization:

```cpp
for (int count{0}; count < 5; ++count)
{
    doWork(count);
}
```

`count` is visible in the condition, step, and body, but its name leaves scope after the loop. That narrow scope prevents later statements from accidentally reusing a counter whose job is finished.

Defining the counter in the header also keeps its starting point next to the two rules that control it. If later code needs the final counter value, defining it before the loop is possible, but first ask whether that later dependency is part of the algorithm or an avoidable extension of the name's scope.

## Boundaries and off-by-one errors

The difference between `<` and `<=` is one complete pass. For a counter starting at zero, `count < 5` admits 0 through 4, whereas `count <= 5` also admits 5.

The checked program runs both boundaries and counts their body executions:

```cpp title="bounds.cpp"
{{#include ../../examples/ch08/10-bounds.cpp}}
```

This table is generated from the program's checked output.

{{#table ../../examples/ch08/10-bounds.out header="Upper test | Passes"}}

“Exclusive” names the `< 5` test and “inclusive” names the `<= 5` test. The table has five versus six passes because both loops begin at zero; changing the starting value would change both counts.

An **off-by-one error** chooses a neighboring boundary and therefore performs one pass too many or too few. Before writing the header, state the first admitted counter and the last admitted counter in words. Then verify the first failing value in a trace: it should sit immediately beyond the intended range.

Do not infer the pass count from the upper number alone. The starting value and step are equally important: starting at 1 changes the admitted sequence, and stepping by 2 visits only every other value. Reason from the sequence the header generates, then compare that sequence with the task's intended items.

## Build an integer power with repetition

Lesson 6.3 deferred an integer power function until loops were available. For a nonnegative exponent, start with 1 and multiply by the base once per exponent count.

<details>
<summary>The program behind this chart</summary>

```cpp title="powers.cpp"
{{#include ../../examples/ch08/10-powers.cpp}}
```

</details>

This chart uses the checked results for powers of two from exponent 0 through 8.

{{#chart bar ../../examples/ch08/10-powers.out x="Exponent" y="Power of two" caption="Integer powers produced by a for loop"}}

The exponent-zero bar is 1 because zero multiplications leave the initial result unchanged. Each later bar doubles the preceding result, matching one more pass through `integerPower`.

The function's contract in this example is deliberately small: `exponent` is nonnegative and the shown results fit in `int`. Larger powers eventually overflow, as [lesson 4.4](../ch04-fundamental-data-types/04-signed-integers.md) explains. A production interface would need to decide how to represent or reject values outside its supported range.

## More than one counter

The initialization may define two counters of the same type, separated as declarators. The step may then update both by using the comma operator from [lesson 6.5](../ch06-operators/05-the-comma-operator.md).

This checked loop moves `left` upward and `right` downward until they meet:

```cpp title="two-counters.cpp"
{{#include ../../examples/ch08/10-two-counters.cpp}}
```

Its checked output becomes a two-column trace.

{{#table ../../examples/ch08/10-two-counters.out header="Left | Right"}}

The first row comes from the initial values 0 and 4. After the second body, the two steps produce 2 and 2; the condition `left < right` then becomes false, so no equal pair is printed.

Keep multiple-counter headers rare. All control variables should describe one shared traversal and change in an obvious relationship. Independent jobs are clearer as independent loops.

## Nested for loops

When both dimensions are counted ranges, nested `for` loops put each dimension's control in its own header. The inner loop still completes once for every outer pass.

<details>
<summary>The program behind this table</summary>

```cpp title="grid.cpp"
{{#include ../../examples/ch08/10-grid.cpp}}
```

</details>

This checked table records the row and column visited by every inner pass.

{{#table ../../examples/ch08/10-grid.out header="Row | Column"}}

The column sequence restarts because `int column{1}` is executed whenever the outer body starts a new inner loop. Initialization is once per execution of that particular `for` statement, not once for the whole program.

Nested pass counts multiply because each outer pass runs the complete inner traversal. The checked grid has two outer rows and three inner columns, producing the six table rows shown above. This growth is useful for grids but can also make deeply nested work expensive as both boundaries increase.

## Optional header parts

The condition and step may be omitted when another part of the surrounding code performs their jobs. For example, an existing counter can be advanced in the body:

```cpp
for (; count < 5;)
{
    doWork();
    ++count;
}
```

This is valid but has the shape of a `while` loop, so writing `while (count < 5)` usually communicates it better. An omitted condition is treated as true, making `for (;;)` an endless loop unless its body transfers control elsewhere; the book shows that form only as a fragment.

Choose `for` when the start, test, and step describe one counted traversal. Choose `while` when repetition is driven by a changing state, a sentinel, or work whose update does not fit naturally in a compact header. The forms overlap in capability; the better choice makes the control idea visible.

Lesson 8.11 adds `continue`, which follows the step before a `for` loop retests. That detail preserves the cycle drawn in the first diagram even when a body ends early. Until then, every body here reaches its closing brace and then follows the step edge.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the first diagram after a body runs with `count` equal to 4. Which values and nodes occur before control reaches After loop?

<details>
<summary>Answer</summary>

The step increments `count` to 5, then the test `count < 5` is false, and its no edge reaches After loop. No body runs with 5.

</details>

**Question 2.** If the bounds program started both counters at 1, how many passes would the exclusive and inclusive loops perform?

<details>
<summary>Answer</summary>

The exclusive loop would admit 1 through 4 for four passes. The inclusive loop would admit 1 through 5 for five passes.

</details>

**Question 3.** The grid table returns to column 1 after `1 3`. What pair follows, and which part of the code produces that reset?

<details>
<summary>Answer</summary>

After `1 3`, the inner loop ends and the outer step changes row to 2. Entering the inner `for` again runs `int column{1}`, so the next pair is `2 1`.

</details>

</details>

## Summary

- A `for` header keeps a loop's initialization, continuation test, and step together.
- Initialization runs once; each admitted pass runs body then step before the next test.
- A counter defined in the header is scoped to the loop.
- Writing the first, last, and first rejected values helps prevent off-by-one errors.
- Nested loops restart the inner initialization for every outer pass.
- Prefer `for` for a counted traversal and `while` for condition-driven repetition.

## Further reading

- [The `for` statement in the C++ working draft](https://eel.is/c++draft/stmt.for)
- [Iteration-statement grammar and scope](https://eel.is/c++draft/stmt.iter)
