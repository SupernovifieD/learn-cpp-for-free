# 8.3 Common if statement problems

Most troublesome `if` bugs do not come from a complicated condition. They come from attaching a statement to the wrong decision: an `else` belongs to a different `if`, a semicolon becomes an empty body, or an assignment replaces a comparison. Drawing the path exposes each attachment before runtime values distract from it.

## The dangling else

Without braces, indentation may suggest that an `else` belongs to an outer `if`. The language instead associates it with the nearest preceding unmatched `if`.

This first path is what misleading indentation may suggest for `signedIn` and `isEditor`.

```mermaid
flowchart TD
    accTitle: The route suggested by misleading indentation
    accDescr: A signed-in user reaches the editor check. A user who is not signed in reaches the sign-in message, as though else belonged to the outer decision.
    signed{Signed in?} -->|yes| editor{Editor?}
    editor -->|yes| tools[Editing tools]
    editor -->|no| finish[Finish]
    signed -->|no| prompt[Please sign in]
    prompt --> finish
    tools --> finish
```

The intended outer false route reaches the prompt in this picture.

This second path shows the grammar C++ actually uses: `else` attaches to the inner editor check.

```mermaid
flowchart TD
    accTitle: The compiler attaches else to the nearest unmatched if
    accDescr: A user who is not signed in skips the whole nested if. A signed-in non-editor follows the inner else and receives the sign-in message.
    signed{Signed in?} -->|no| finish[Finish]
    signed -->|yes| editor{Editor?}
    editor -->|yes| tools[Editing tools]
    editor -->|no| prompt[Please sign in]
    tools --> finish
    prompt --> finish
```

Notice the surprising route: a signed-in non-editor prints `Please sign in`, while someone not signed in prints nothing. The strict warning flags reject this ambiguous spelling so the program never reaches runtime.

```cpp title="dangling-else.fail.cpp"
{{#include ../../examples/ch08/03-dangling-else.fail.cpp}}
```

Braces repair the structure by giving each decision an explicit block. They also let a reviewer compare the source directly with the intended arrows.

## An empty body after the condition

A semicolon is a complete null statement. In `if (condition);`, that null statement is the entire controlled body; a following block is separate and runs on every route.

This intentionally failing example preserves the mistaken same-line semicolon. The two clang-format comments prevent the formatter from moving the semicolon to its own line, because Clang treats that separate layout as a possible sign of an intentional empty body.

```cpp title="empty-body.fail.cpp"
{{#include ../../examples/ch08/03-empty-body.fail.cpp}}
```

Both compilers diagnose the same-line form under the book's strict flags. The best repair is not to silence the warning; it is to remove the stray semicolon and make the intended body a braced block.

## Assignment is not comparison

The assignment operator changes its left operand and produces the assigned value. That result can act as a condition, so `if (platform = 4)` would assign 4 and then take the true route rather than ask whether the old value equaled 4.

The warning flags reject this common typo:

```cpp title="assignment.fail.cpp"
{{#include ../../examples/ch08/03-assignment.fail.cpp}}
```

Use `==` for the comparison. If assignment inside a condition is ever genuinely intended, it needs conspicuous structure and explanation; none of this chapter's programs need that pattern.

Warnings help here because the suspicious forms are legal enough for the parser to understand. A warning does not prove what the author intended, however. Turning warnings into errors stops the build and asks a person to choose the repair; it must not be “fixed” by merely suppressing the message.

## Flatten a guarded path

Several nested `if` blocks make the main work depend on every surrounding condition. A logical AND can combine conditions that guard the same work, while an early return can finish a rejected route and leave the successful route at the function's outer level.

For example, “registered and not suspended” is one condition with the same successful route as two nested tests:

```cpp
if (registered && !suspended)
{
    return 2;
}
```

Short-circuit evaluation keeps this combined path ordered: the right operand is considered only when `registered` is true. Combine conditions when they jointly guard the same small body. Keep separate decisions when each failed condition needs different work or a different explanation.

This path shows two rejected states ending before the active result.

```mermaid
flowchart TD
    accTitle: Early returns keep the successful route flat
    accDescr: An unregistered user returns level zero. A registered but suspended user returns level one. Only an active registered user reaches level two.
    registered{Registered?} -->|no| guest[Return 0]
    registered -->|yes| suspended{Suspended?}
    suspended -->|yes| paused[Return 1]
    suspended -->|no| active[Return 2]
```

Each return ends its function call, so no arrows rejoin after these outcomes.

```cpp title="early-return.cpp"
{{#include ../../examples/ch08/03-early-return.cpp}}
```

```text title="Output"
{{#include ../../examples/ch08/03-early-return.out}}
```

Early return is clearest when it handles a short rejected case. A function with many exits scattered among long blocks can be harder to trace, so the goal is a simpler path rather than the largest possible number of returns.

## Read ownership before values

When an `if` behaves unexpectedly, first ignore the particular input and mark which statement each `if` and `else` owns. Draw braces around that grammatical structure, then trace the values. This order separates a structural error from a condition that merely computes the wrong boolean result.

The three failures in this lesson occur at different points. The dangling `else` changes ownership, the semicolon replaces the intended body with a null statement, and assignment changes both state and the condition's value. A path diagram makes the first two visible; a small state trace catches the third by recording `platform` before and after the condition.

Compiler diagnostics are evidence, not a substitute for that reasoning. After repairing a warning, redraw or reread the route and confirm that the new ownership matches the requirement.

> [!WARNING]
> Whitespace cannot choose which `if` owns an `else`, and indentation cannot make a block controlled. Use braces to encode the path you mean.

<details>
<summary>Check your understanding</summary>

**Question 1.** In the compiler's dangling-else diagram, what happens when `signedIn` is `false`?

<details>
<summary>Answer</summary>

Execution goes straight to `Finish`. The inner `if` and its attached `else` are both part of the outer true route, so neither runs.

</details>

**Question 2.** Why does a block after `if (condition);` run even when the condition is false?

<details>
<summary>Answer</summary>

The semicolon is the null statement controlled by the `if`. The following block is a separate statement reached after either route.

</details>

**Question 3.** Which operator asks whether `platform` is 4 without changing it?

<details>
<summary>Answer</summary>

`platform == 4` performs the comparison and leaves `platform` unchanged.

</details>

</details>

## Summary

- An `else` associates with the nearest preceding unmatched `if`.
- A semicolon can accidentally become an empty controlled statement.
- `=` assigns, while `==` compares.
- The strict warnings turn these suspicious forms into build failures.
- Braces, combined conditions, and short early returns make paths easier to trace.
- Diagnose ownership first, then trace the values that select each route.

## Further reading

- [`if` statement association in the C++ working draft](https://eel.is/c++draft/stmt.if)
- [Clang's `-Wempty-body` diagnostic](https://clang.llvm.org/docs/DiagnosticsReference.html#wempty-body)
- [Clang's dangling-else diagnostic](https://clang.llvm.org/docs/DiagnosticsReference.html#wdangling-else)
