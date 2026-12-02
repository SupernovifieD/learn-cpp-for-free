# 7.1 Compound statements (blocks)

Some language constructs control one statement, yet useful work often needs several statements to travel together. A block solves both problems at once: it groups a sequence into one compound statement and creates a nested region for the names declared inside it.

## A region inside a region

A **block**, also called a **compound statement**, begins with `{`, ends with `}`, and can contain a sequence of statements. A function body is a block, and another block can be nested inside it.

This nested-box diagram places an `if` block inside `printPrice`'s function body.

```mermaid
flowchart TD
    accTitle: A function block containing an if block
    accDescr: The printPrice function body contains age and price. Its nested if block also contains discount, which is not part of the surrounding function region.
    subgraph functionBlock["printPrice body"]
        age[age parameter]
        price[price local]
        subgraph ifBlock["if block"]
            discount[discount local]
        end
    end
```

Notice that `discount` sits inside both boxes, while `price` sits only in the function box; the inner block can use the surrounding name, but the surrounding region cannot use the inner name.

The braces form one statement as far as the surrounding `if` is concerned:

```cpp
if (condition)
{
    statementOne;
    statementTwo;
}
```

The block may be empty, hold one statement, or hold many. This book still uses braces for a one-statement `if` body because adding a second statement later cannot accidentally leave it outside the decision.

## A checked block

The following function starts with a price of 12. For a younger customer, its nested block creates `discount`, subtracts it, and then ends; the function prints `price` after that inner region has closed.

```cpp title="blocks.cpp"
{{#include ../../examples/ch07/01-blocks.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/01-blocks.out}}
```

`price` remains usable because its declaration belongs to the surrounding function block. Writing `discount` beside the final output statement would fail: its name belongs only to the nested block.

A block also controls object lifetime for ordinary local variables. When execution leaves the inner block, the automatic object named `discount` no longer exists. Lesson 7.3 separates this runtime fact from the compile-time rule about where the name can be used.

## Keep the picture shallow

Blocks can nest without a small fixed language limit, but human attention has one. Several decisions inside one another force a reader to remember every surrounding condition while examining the innermost statement.

This path compares deep nesting with a flatter route that finishes a rejected case early.

```mermaid
flowchart TD
    accTitle: Deep decisions compared with an early result
    accDescr: The deep route passes three nested checks before doing the work. The flatter route rejects a failed check early, then continues to the work.
    deepA{check A} -->|true| deepB{check B}
    deepB -->|true| deepC{check C}
    deepC -->|true| workA[Do the work]
    flatA{valid input?} -->|false| finish[Finish early]
    flatA -->|true| workB[Do the work]
```

Notice that the flatter route reaches its main work after one remembered condition. Splitting a well-named part into a function can flatten code further, as lesson 2.6 demonstrated.

Blocks should reflect the program's decisions rather than serve as decoration. An extra block can intentionally shorten a local name's scope, but unexplained braces make the region map harder to read.

> [!BEST-PRACTICE]
> Keep nesting shallow enough that each block's purpose is visible from its opening line.

<details>
<summary>Check your understanding</summary>

**Question 1.** In the nested-box diagram, can the `if` block use `price`, and can the function region after the `if` use `discount`?

<details>
<summary>Answer</summary>

The inner block can use `price` from its enclosing function block. Code after the inner block cannot use `discount`, because that name belongs to the inner block.

</details>

**Question 2.** Why can an `if` control a block containing three statements even though it controls one statement?

<details>
<summary>Answer</summary>

A compound statement groups the sequence into one statement. The `if` controls that one block.

</details>

</details>

## Summary

- A block groups a sequence of statements into one compound statement.
- Every block introduces a nested scope for declarations inside it.
- An inner block can use names from its enclosing regions.
- A name declared in an inner block is unavailable after that block ends.
- Shallow blocks and small functions keep control paths easier to follow.

## Further reading

- [Compound statements in the C++ working draft](https://eel.is/c++draft/stmt.block)
- [Block scope in the C++ working draft](https://eel.is/c++draft/basic.scope.block)
