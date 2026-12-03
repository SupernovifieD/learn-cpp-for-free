# 8.4 Constexpr if statements

An ordinary `if` chooses a route while the program runs. Sometimes the choice is already fixed by a compile-time setting, so carrying both routes into runtime obscures what executable path can exist. A constexpr if asks the compiler to make that decision and discard the unselected substatement.

## Remove a route while compiling

The key idea is two-stage control flow: the compiler first chooses which source branch belongs to the program, and runtime execution later sees only the retained route.

This path separates those two stages.

```mermaid
flowchart TD
    accTitle: A constexpr if removes one branch before runtime
    accDescr: During compilation, a constant condition chooses one substatement and discards the other. The executable later contains only the chosen route.
    source[Two source branches] --> compile{Constant condition?}
    compile -->|true| keepTrue[Keep true branch]
    compile -->|false| keepFalse[Keep false branch]
    keepTrue --> runtime[Runtime path]
    keepFalse --> runtime
```

The two compiler arrows are alternatives: one reaches the runtime program and the other source branch is discarded.

The syntax adds `constexpr` after `if`:

```cpp
if constexpr (constantCondition)
{
    chosenStatement;
}
```

The condition must be usable as a constant expression after conversion to `bool`. C++ has supported this statement since C++17, so it is available under the book's C++20 baseline.

## A checked compile-time choice

This program fixes the label style with a `constexpr bool`. The compiler retains the compact route.

```cpp title="constexpr-if.cpp"
{{#include ../../examples/ch08/04-constexpr-if.cpp}}
```

```text title="Output"
{{#include ../../examples/ch08/04-constexpr-if.out}}
```

Changing `compactLabels` to `false` and recompiling would create a different runtime path. Input cannot choose this route because input arrives while the program runs.

That rebuild requirement is part of the design. A compile-time setting can describe a product variant, a platform capability, or a feature that the program is built with. It is not suitable for a preference that a reader should change while the executable is running.

An ordinary `if` may still be optimized when its condition is known, but optimization is not the language-level reason to choose `if constexpr`. The important guarantee is semantic: the statement itself designates one substatement as discarded. Write it when later code needs to reason about which source branch belongs to the compiled configuration.

The checker proves that a value read from `std::cin` cannot serve as the condition:

```cpp title="runtime-condition.fail.cpp"
{{#include ../../examples/ch08/04-runtime-condition.fail.cpp}}
```

Use an ordinary `if` when a user, file, sensor, or earlier runtime calculation supplies the condition.

## Discarded does not mean ignored

The compiler still parses both substatements. Outside a template, both must be well-formed even though one is discarded from the runtime program.

This layout contrasts the source-level check with the executable route.

```mermaid
block-beta
    columns 2
    checked["Source:<br/>both valid"]
    retained["Executable:<br/>one route"]
```

The left box prevents “discarded” from becoming “anything may be written here.” The following program selects the true branch, yet still fails because the false branch contains an invalid integer initialization:

```cpp title="discarded-checked.fail.cpp"
{{#include ../../examples/ch08/04-discarded-checked.fail.cpp}}
```

Templates have an additional rule that can avoid instantiating a discarded substatement when its condition depends on the template. Templates arrive later in the book; outside that setting, keep both branches valid.

## Each branch still has a block

The retained and discarded substatements follow the normal scope rules. A name declared inside either block belongs only to that block. Choosing the branch while compiling does not make its local declarations visible after the entire `if constexpr` statement.

This matters when both configurations produce a value needed later. Define the result before the statement and assign it in both valid branches, as with an ordinary `if`. When the two routes merely print or return independently, keep their names inside the smallest branch scope.

Nested `if constexpr` statements are possible, but each extra compile-time choice multiplies the configurations a reader must consider. Prefer one named constant condition per independent choice and keep each retained route small. A build setting should remove irrelevant paths, not hide an entire second program inside a deep tree.

> [!TIP]
> Choose `if constexpr` for a genuine compile-time configuration. Choose ordinary `if` for a decision made during a run.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the first diagram with a false constant condition. Which branch reaches the runtime path?

<details>
<summary>Answer</summary>

The compiler retains the false branch, and that retained branch reaches runtime. The true branch is discarded.

</details>

**Question 2.** Can a non-constant `bool` be used if it happens to hold `true` every time the program has been tested?

<details>
<summary>Answer</summary>

Not as an `if constexpr` condition. The requirement concerns whether the expression is a constant expression, not whether observed runs happen to give one value.

</details>

</details>

## Summary

- Ordinary `if` chooses a route at runtime.
- `if constexpr` chooses a route while compiling and discards the other substatement.
- Its condition must be a constant expression after conversion to `bool`.
- Outside templates, a discarded substatement must still be well-formed.
- Each branch remains a normal scope even though the choice happens during compilation.
- Use the form that matches when the information becomes available.

## Further reading

- [Constexpr if in the C++ working draft](https://eel.is/c++draft/stmt.if)
- [Constant expressions in the C++ working draft](https://eel.is/c++draft/expr.const)
