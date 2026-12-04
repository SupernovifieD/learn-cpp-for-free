# 8.x Chapter 8 summary and quiz

Control flow answers one concrete question after every statement: what runs next? Branches choose among forward paths, loops revisit a decision, transfers leave or skip work, halts stop the process, and random engines advance hidden state before delivering a value. This review reconnects those routes before asking you to trace and build them.

A reliable trace records both the chosen arrow and the values carried to the next decision. That habit exposes off-by-one errors, skipped steps, and accidental restarts without relying on indentation or intuition.

This concept map follows the chapter from choosing a path to repeating, leaving, stopping, and generating changing values.

```mermaid
flowchart TD
    accTitle: Chapter 8 connects branches, loops, transfers, halts, and random state
    accDescr: A condition chooses a branch, a loop repeats a path, break or continue transfers control, a halt stops the process, and a random engine advances persistent state.
    branch[Choose a branch] --> loop[Repeat a path]
    loop --> transfer[Leave or skip]
    transfer --> halt[Stop the process]
    halt --> random[Advance random state]
```

The arrows show the chapter's learning order rather than a required execution order; one program can combine several of these routes.

## Chapter summary

- [Lesson 8.1](01-control-flow-introduction.md) mapped branches, loops, jumps, and halts as changes to the next statement.
- [Lessons 8.2](02-if-statements-and-blocks.md) and [8.3](03-common-if-statement-problems.md) made an `if` statement's one controlled statement visible with braces, then repaired dangling `else`, empty bodies, mistaken assignment, and deep nesting.
- [Lesson 8.4](04-constexpr-if-statements.md) used `if constexpr` to discard one branch while compiling.
- [Lessons 8.5](05-switch-statement-basics.md) and [8.6](06-switch-fallthrough-and-scoping.md) dispatched integral values to case labels, stopped ordinary cases, marked deliberate fallthrough, and protected case-local initialization with blocks.
- [Lesson 8.7](07-goto-statements.md) exposed unrestricted local jumps and kept structured control as the normal choice.
- [Lessons 8.8](08-introduction-to-loops-and-while-statements.md), [8.9](09-do-while-statements.md), and [8.10](10-for-statements.md) compared top-tested, bottom-tested, and counted repetition while tracing every pass.
- [Lesson 8.11](11-break-and-continue.md) separated leaving a loop from skipping the rest of its current pass.
- [Lesson 8.12](12-halts-exiting-your-program-early.md) distinguished returning from `main`, normal early termination with cleanup, and abnormal termination without it.
- [Lesson 8.13](13-introduction-to-random-number-generation.md) modeled pseudo-random generation as deterministic state selected by a seed.
- [Lesson 8.14](14-generating-random-numbers-using-mersenne-twister.md) separated seed material, `std::mt19937`, and a distribution while keeping one engine alive.
- [Lesson 8.15](15-global-random-numbers-random-h.md) shared one inline engine through an original `Random.h` across multiple translation units.

## Quiz

Try each question before opening its answer. The first three ask you to read a visual; the remaining four are programming tasks with checked solutions.

### Question 1: follow a loop with a branch

A packing station repeats while a crate remains and chooses one of two treatments for each crate.

This path shows the test before each pass and the branch inside the body.

```mermaid
flowchart TD
    accTitle: A packing loop chooses padded or standard treatment for each crate
    accDescr: The station checks whether a crate remains. A remaining crate is tested for fragility, padded or packed normally, joins the next-crate path, and returns to the first test. No remaining crate ends the loop.
    remain{More crates?} -->|yes| fragile{Fragile?}
    fragile -->|yes| padded[Pad crate]
    fragile -->|no| standard[Pack crate]
    padded --> next[Next]
    standard --> next
    next --> remain
    remain -->|no| done[Finish]
```

Both packing routes meet at `Next` before returning to `More crates?`, so a final false test is still needed after the last crate. If the station receives a fragile crate, then a standard crate, then no crate, list the decision results and actions in order.

<details>
<summary>Answer</summary>

The route is: more crates—yes; fragile—yes; pad crate; next; more crates—yes; fragile—no; pack crate; next; more crates—no; finish. The loop condition is tested three times for two completed body passes.

Each packing action follows exactly one branch, but both branches share the same back edge. Returning to the condition does not promise another pass; it asks whether another pass may begin.

</details>

### Question 2: attach a dangling else

Without braces, an `else` belongs to the nearest unmatched `if`. Indentation cannot redirect that association.

This path shows the compiler's grouping for an outer badge test and an inner door test.

```mermaid
flowchart TD
    accTitle: The else branch belongs to the inner door test
    accDescr: A valid badge reaches the door-ready test. A ready door opens, an unready door prints wait, and an invalid badge bypasses both inner branches.
    badge{Badge valid?} -->|yes| door{Door ready?}
    door -->|yes| open[Open]
    door -->|no| wait[Wait]
    badge -->|no| after[Continue]
    open --> after
    wait --> after
```

The `Wait` arrow leaves the inner decision, while the outer false arrow bypasses it. What is printed when the badge is invalid, and which `if` owns the `else`?

<details>
<summary>Answer</summary>

Neither `Open` nor `Wait` is printed for an invalid badge. The `else` belongs to the inner `Door ready?` condition because that is the nearest unmatched `if`.

Adding braces around the outer body would make that ownership visible to a reader, and a separate outer `else` would need to follow the closing brace. Whitespace alone cannot create that structure.

</details>

### Question 3: extend a loop trace

The checked program behind this table adds the current count to a running total on every `while` pass.

<details>
<summary>The program behind this table</summary>

```cpp title="while-trace.cpp"
{{#include ../../examples/ch08/08-while-trace.cpp}}
```

</details>

This generated table records the state during the four checked passes.

{{#table ../../examples/ch08/08-while-trace.out header="Pass | Count | Total"}}

The total in each row includes that row's count. If the loop condition changed from `count <= 4` to `count <= 5`, what would the fifth row contain, and what value would make the next test fail?

<details>
<summary>Answer</summary>

The fifth row would be `5 | 5 | 15`. The body would then increment `count` to 6, and `6 <= 5` would be the first failing test.

The failing value never appears as a row because output happens inside the body. The condition rejects 6 before the next body can print, which is why a trace should include the final test even when the table includes only completed passes.

</details>

### Question 4: dispatch a lane signal

Write `printLaneAction` with a `switch` on a character signal. `G` prints `Open lane`, `H` prints `Hold vehicle`, and every other character prints `Request inspection`. Call it for `G`, `H`, and `X`, and prevent unmarked fallthrough.

<details>
<summary>Solution</summary>

```cpp title="switch.cpp"
{{#include ../../examples/ch08/x-q4-switch.cpp}}
```

```text title="Output"
{{#include ../../examples/ch08/x-q4-switch.out}}
```

Each case ends with `break`, so exactly one message is printed per call. The `default` label handles every signal not named by an earlier case.

The switch expression is evaluated once per call, then control jumps to the matching label. `X` has no matching case, so it takes the default route rather than falling through from one of the known signals.

</details>

### Question 5: build a growing marker

Use nested `for` loops to print three rows of `#` characters. Row 1 has one mark, row 2 has two, and row 3 has three. Keep both loop counters signed and give them descriptive names.

<details>
<summary>Solution</summary>

```cpp title="nested-loops.cpp"
{{#include ../../examples/ch08/x-q5-nested-loops.cpp}}
```

```text title="Output"
{{#include ../../examples/ch08/x-q5-nested-loops.out}}
```

The outer loop selects a row, and the inner loop prints until `mark` reaches that row number. The newline runs once after each complete inner traversal.

`mark` is initialized to zero again whenever the outer body reaches the inner `for` statement. That fresh initialization is why each row begins a new count instead of continuing the preceding row's marks.

</details>

### Question 6: skip and stop ticket processing

Visit ticket numbers 1 through 10 in a `for` loop. Skip numbers divisible by 3 with `continue`, stop before ticket 8 with `break`, and print every ticket that reaches the bottom of the body.

<details>
<summary>Solution</summary>

```cpp title="break-continue.cpp"
{{#include ../../examples/ch08/x-q6-break-continue.cpp}}
```

```text title="Output"
{{#include ../../examples/ch08/x-q6-break-continue.out}}
```

Tickets 3 and 6 take the continue edge, while ticket 8 takes the break edge before it can be printed. No ticket after 8 is visited because `break` leaves the loop entirely.

For every continued pass, the `for` statement still performs `++ticket` before testing again. A `while` version would need an explicit update before `continue` or it could repeat the same divisible ticket forever.

</details>

### Question 7: choose two inspection bays

Create one seeded `std::mt19937` and one `std::uniform_int_distribution` covering the inclusive bay numbers 10 through 12. Draw twice from the same engine, label the two results, and check the varying output with patterns specific to that range.

<details>
<summary>Solution</summary>

```cpp title="random-bays.cpp"
{{#include ../../examples/ch08/x-q7-random-bays.cpp}}
```

One checked run produced this console view:

```text title="Output (example)"
{{#include ../../examples/ch08/x-q7-random-bays.example}}
```

The `.match` companion requires exactly two lines and accepts only 10, 11, or 12 after each label. The engine is seeded once, so the second request continues its state instead of recreating the first draw.

The two captured values happen to match, which is valid for independent draws from the same inclusive distribution. The example view records one real run; it is the range-specific patterns, not those two particular numbers, that define a future run's accepted output.

</details>

## What comes next

These chapters assumed that console input follows each program's valid-input contract. Chapter 9 will address error detection and failed reads explicitly, while later chapters add richer compound types for organizing data.
