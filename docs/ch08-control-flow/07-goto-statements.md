# 8.7 Goto statements

Structured statements make their routes visible at the point of decision: an `if` contains alternatives and a loop contains its return edge. `goto` instead names a label elsewhere in the same function and transfers control there unconditionally. That freedom can turn a short route into a search for distant labels.

## A named jump

The problem is not that a single arrow is impossible to trace. It is that several arrows can enter and leave unrelated regions without the nesting that normally explains their purpose.

This layout contrasts a tangled set of jumps with structured regions.

```mermaid
block-beta
    columns 2
    tangled["goto:<br/>distant arrows"]
    structured["Structured:<br/>nested paths"]
```

The structured side gives each arrow an enclosing construct; the `goto` side requires readers to find and remember labels separately.

The syntax names an identifier label:

```cpp
goto destination;

destination:
    statement;
```

An identifier label belongs to its function. A `goto` may refer to a label written later in that function, but it cannot target a label in another function. Labels also need unique names within the function.

A jump may point backward as well as forward. That makes repetition possible, but it leaves the condition, the repeated region, and the return edge as separate pieces for the reader to assemble. A loop keeps those pieces together and states that repetition is the intent.

## One checked forward jump

This program demonstrates the mechanism with one forward jump. When the label is ready, execution skips the preparation message and continues at `printResult`.

This path matches the program's names and its selected route.

```mermaid
flowchart TD
    accTitle: A forward goto skips to a label in the same function
    accDescr: A true labelReady condition reaches goto printResult, skips the preparation message, and resumes at the printResult label before printing Label ready.
    ready{labelReady?} -->|yes| jump[goto printResult]
    ready -->|no| prepare[Preparing label]
    jump --> label[printResult label]
    prepare --> label
    label --> output[Label ready]
```

The label is a destination attached to the following output statement. It does not create a scope or call a function.

```cpp title="goto.cpp"
{{#include ../../examples/ch08/07-goto.cpp}}
```

```text title="Output"
{{#include ../../examples/ch08/07-goto.out}}
```

An ordinary `if`/`else` would express this small choice more clearly. The demonstration exists so you can read legacy or low-level code that contains `goto`, not as a model for new branches.

## A jump cannot bypass initialization

As with switch dispatch, a `goto` may not jump into the scope of a block variable when doing so would bypass non-vacuous initialization. The rule ensures that an active automatic object has been initialized.

This program attempts to reach `printCount` without executing `parcelCount`'s initializer, so it is rejected:

```cpp title="past-initialization.fail.cpp"
{{#include ../../examples/ch08/07-past-initialization.fail.cpp}}
```

A jump out of a scope follows the usual scope-exit rules for constructed automatic objects. The dangerous direction is into a region whose initialization path was skipped.

Moving the label does not always repair the design. First ask which structured region the label was trying to represent: an alternative, repeated work, or an early exit. Replacing the jump with that construct preserves the initialization path and makes the route visible where it is chosen.

## Prefer the construct that names the intent

Use `if` for a choice, a function call for reusable work, and the loops introduced in lessons 8.8–8.10 for repetition. Lesson 8.11 later shows `break` for leaving a loop and discusses the rare situation in which one jump might leave deeply nested loops. Even there, a small helper function and `return` often produce a more local route.

> [!BEST-PRACTICE]
> Avoid `goto` in new code. If existing code uses one, draw every arrow and verify that no jump bypasses required initialization.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the diagram when `labelReady` is true. Which output statement is skipped?

<details>
<summary>Answer</summary>

The `Preparing label` statement is skipped. Execution resumes at `printResult` and prints `Label ready`.

</details>

**Question 2.** Can a `goto` in `main` target a label inside another function?

<details>
<summary>Answer</summary>

No. Its destination label must be in the current function.

</details>

</details>

## Summary

- `goto` unconditionally transfers control to an identifier label in the current function.
- A label may appear after the `goto` that names it.
- Labels mark statements; they do not create functions or scopes.
- A jump may not enter an initialized variable's scope by bypassing its initialization.
- Structured statements and small functions usually communicate the route more clearly.

## Further reading

- [Labels in the C++ working draft](https://eel.is/c++draft/stmt.label)
- [`goto` in the C++ working draft](https://eel.is/c++draft/stmt.goto)
- [Transfers around initialized block variables](https://eel.is/c++draft/stmt.dcl)
