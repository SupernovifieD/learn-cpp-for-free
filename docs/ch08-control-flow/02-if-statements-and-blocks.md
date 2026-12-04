# 8.2 If statements and blocks

An `if` statement chooses whether to run one statement. The difficulty begins when the chosen work needs two or more steps: indentation can make several lines look controlled even though only the first one belongs to the `if`. A block solves that mismatch by turning several statements into one compound statement.

## One controlled statement

Before looking at braces, follow what happens when two statements are merely indented below one condition.

This path shows the first statement controlled by the condition and the second statement reached from both routes.

```mermaid
flowchart TD
    accTitle: An if without braces controls only its next statement
    accDescr: When the badge is valid, the controlled gate message runs. Both the true and false routes then reach the welcome message because it is outside the if statement.
    badge{Badge valid?} -->|yes| gate[Print gate message]
    badge -->|no| welcome[Print welcome]
    gate --> welcome
    welcome --> finish[Continue]
```

The welcome message is not part of the choice, regardless of how its source line is indented. C++ grammar attaches the `if` to one following **substatement**.

The general spelling is:

```cpp
if (condition)
    statement;
```

When `condition` converts to `true`, `statement` runs. When it converts to `false`, execution skips that statement and continues after the `if`.

## Make several steps one statement

A compound statement, introduced in lesson 7.1, can serve as that one substatement. Its braces hold any number of statements while presenting one unit to the `if`.

This path puts both messages on the true route by wrapping them in one block.

```mermaid
flowchart TD
    accTitle: A block keeps two statements on the true route
    accDescr: A valid badge reaches both the gate and welcome messages inside one block. An invalid badge skips the block, and both routes meet after it.
    badge{Badge valid?} -->|yes| gate[Print gate message]
    gate --> welcome[Print welcome]
    welcome --> after[After the if]
    badge -->|no| after
```

Notice that the false route now bypasses both messages. The braces do not add another decision; they package the two steps into the one statement controlled by the decision.

The book writes even a one-line body as a block:

```cpp
if (condition)
{
    statementOne;
    statementTwo;
}
```

This convention keeps a later added statement inside the intended route. It also makes the visual boundary in the source agree with the path boundary in the diagram.

## A checked branch

The following function uses a two-statement true block and a one-statement `else` block. `else` supplies the route taken when the condition is false.

```cpp title="if-blocks.cpp"
{{#include ../../examples/ch08/02-if-blocks.cpp}}
```

```text title="Output"
{{#include ../../examples/ch08/02-if-blocks.out}}
```

The first call follows the true route and prints two lines. The second follows the false route and prints the help message. Every route is visibly enclosed even when it contains only one statement.

An `else if` chain works because the one statement controlled by `else` may itself be another `if` statement. Each condition is considered only after the earlier conditions were false. Braces around every body keep the chain's routes visible without changing this grammar.

## Search a chain from the top

An `if`/`else if`/`else` chain selects at most one body. The first true condition wins, and every later condition in that chain is skipped. The final `else`, when present, handles the route on which every earlier condition was false.

Order therefore matters when conditions overlap. Suppose a parcel weighing 12 kilograms satisfies both “heavier than 5” and “heavier than 10.” Testing the 5-kilogram condition first prevents the more specific 10-kilogram body from ever being reached. Put a narrower or higher-priority condition before a broader one when both could be true.

This is different from writing two independent `if` statements. Independent statements make two separate choices, so both bodies may run. A chain describes alternatives and chooses one; separate `if` statements describe independent facts and may choose several.

An `else` is optional. Leave it out when the false route genuinely needs no work, rather than adding an empty block. The path still exists: it goes directly to the statement after the `if`.

Blocks also localize names. A variable declared inside the true body belongs to that block and cannot be named in the false body or after the decision. If both routes need to update one result, define that result before the `if` and give each block only the temporary names it needs.

## Formatting is not a guard rail

This repository's clang-format configuration chooses where existing braces and statements are laid out. It does not enable clang-format's optional `InsertBraces` transformation, so formatting cannot repair a missing block. Even that optional transformation is documented as potentially unsafe around preprocessor directives, which makes deliberate source structure the reliable choice.

> [!BEST-PRACTICE]
> Put every `if` and `else` body in braces, including a body that currently holds one statement.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the first path for an invalid badge. Which message still prints, and why?

<details>
<summary>Answer</summary>

The welcome message still prints. It is the statement after the `if`, so both the true and false routes reach it.

</details>

**Question 2.** Does a block let an `if` control several statements directly?

<details>
<summary>Answer</summary>

The `if` still controls exactly one statement. That statement is a compound statement whose braces contain the sequence.

</details>

</details>

## Summary

- An `if` controls one substatement.
- A block packages several statements into one compound statement.
- `else` supplies the route selected when the condition is false.
- An `else if` chain tests from the top and selects at most one body.
- Indentation communicates intent to people but does not determine the controlled statement.
- This book braces every `if` and `else` body; clang-format is not a missing-brace checker.

## Further reading

- [`if` statements in the C++ working draft](https://eel.is/c++draft/stmt.if)
- [Compound statements in the C++ working draft](https://eel.is/c++draft/stmt.block)
- [Clang-format's `InsertBraces` option](https://clang.llvm.org/docs/ClangFormatStyleOptions.html#insertbraces)
