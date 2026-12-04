# 8.6 Switch fallthrough and scoping

A case label chooses where execution enters a switch, but labels do not form walls. Once a case body starts, execution continues through later statements and labels until a `break`, `return`, or the end of the switch redirects it. That continuing path is **fallthrough**.

## A path that continues into the next case

The important picture is not “choose two cases.” The switch chooses one entry label, and then ordinary statement-by-statement execution reaches the next labeled body.

This route enters at `case 1`, performs two bodies, and stops at `break`.

```mermaid
flowchart TD
    accTitle: Execution falls from case one into case two
    accDescr: The switch enters case one and runs its body. With no break, execution continues into the case two body, where break leaves the switch.
    enter[Enter case 1] --> first[Visitor tools]
    first --> second[Shared tools]
    second --> stop[break]
    stop --> after[After switch]
```

The `case 2` label does not test the original value again. Reaching it by normal sequential execution is enough to run the statements beneath it.

Unintentional fallthrough is a common missing-`break` bug. The book adds `-Wimplicit-fallthrough` explicitly so both GCC and Clang reject this unmarked route under `-Werror`:

```cpp title="unmarked-fallthrough.fail.cpp"
{{#include ../../examples/ch08/06-unmarked-fallthrough.fail.cpp}}
```

The diagnostic is not a language ban on fallthrough. It asks the author to distinguish a missing stop from a deliberate continuing route.

That distinction protects maintenance work. If another case is inserted between two existing cases, an unnoticed continuing path can begin running the new body as well. An explicit marker makes the dependency visible to both the compiler and the next reader.

## Mark deliberate fallthrough

The standard `[[fallthrough]]` attribute documents an intended path. It is attached to a null statement, so the complete spelling includes a semicolon: `[[fallthrough]];`. The next statement reached must carry a case or default label for the same switch.

This checked program deliberately lets level 1 load visitor tools and then the shared tools. It also stacks levels 2 and 3 above one shared body.

```cpp title="fallthrough.cpp"
{{#include ../../examples/ch08/06-fallthrough.cpp}}
```

```text title="Output"
{{#include ../../examples/ch08/06-fallthrough.out}}
```

The first call prints both messages. The second jumps directly to `case 3`, which shares the body below the stacked labels and prints only the shared message.

Place the attribute where the path crosses the boundary: after the last statement in the first body and immediately before the next label. It does not mean “ignore every missing break below here,” and it cannot be used to jump over an unrelated statement. The marker describes one specific edge in the control-flow picture.

Stacked labels do not use fallthrough between two bodies because the first label has no statements beneath it. Both labels are entry names for the same body.

This picture compresses that shared destination.

```mermaid
flowchart TD
    accTitle: Two stacked labels share one body
    accDescr: Values two and three both transfer to adjacent labels above one shared tools body, which then breaks out of the switch.
    value[Value 2 or 3] --> labels[case 2, case 3]
    labels --> body[Shared tools]
    body --> stop[break]
```

There is one body and one stop, so no duplicated statements can drift apart.

## Labels do not open scopes

The braces around the entire switch normally create one block. A case label inside it does not create another scope. Consequently, a direct jump to a later label can bypass the initialization of a variable whose scope has already begun in the source.

This path shows the invalid entry into an initialized variable's scope.

```mermaid
flowchart TD
    accTitle: A later case may not bypass an initialization
    accDescr: Dispatch to case two jumps past the parcelCount initialization but lands where that variable would be in scope, so the program is ill-formed.
    dispatch[Dispatch to case 2] --> bypass[Skip initialization]
    bypass --> scope[Enter active scope]
    scope --> error[Build error]
```

C++ rejects that transfer rather than allow an in-scope object that was never initialized:

```cpp title="jump-past-initialization.fail.cpp"
{{#include ../../examples/ch08/06-jump-past-initialization.fail.cpp}}
```

The usual repair is a block for each case body. A variable declared inside the block belongs only to that case, and the next case label sits outside its scope. The checked fallthrough program uses such blocks even for bodies that currently declare no variables, keeping the boundary ready and visible.

Braces do not replace `break`. Scope and control flow are separate: closing a case block destroys its automatic locals, but execution can still continue to the next label unless a control-flow statement redirects it.

This separation also explains why blocks are useful even when every route already ends with `break`. The block limits where a case's temporary names are visible; the `break` limits where execution can travel. Using both records two different decisions instead of asking one piece of punctuation to suggest both.

> [!BEST-PRACTICE]
> Give each nonempty case its own block and end its route explicitly with `break`, `return`, or a documented `[[fallthrough]];`.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the first diagram. How many case bodies run after entry at `case 1`, and where does the route stop?

<details>
<summary>Answer</summary>

The bodies for case 1 and case 2 both run. The `break` beneath the second body terminates the switch.

</details>

**Question 2.** Do adjacent empty case labels need `[[fallthrough]];` between them?

<details>
<summary>Answer</summary>

No. With no statement between the labels, they are stacked entry points for one body rather than a fallthrough from one body into another.

</details>

**Question 3.** Does closing a case's braces automatically leave the switch?

<details>
<summary>Answer</summary>

No. The braces end a scope. A `break`, `return`, or the end of the switch changes the control path.

</details>

</details>

## Summary

- Case labels mark entry points but do not stop sequential execution.
- Unmarked fallthrough is rejected by the book's strict warning flags.
- `[[fallthrough]];` documents an intentional route into the next labeled body.
- Stacked labels can share one body without fallthrough between bodies.
- Case labels do not create scopes; blocks keep case-local variables from later entry points.
- Scope-ending braces do not replace a control-flow statement.

## Further reading

- [Switch flow in the C++ working draft](https://eel.is/c++draft/stmt.switch)
- [The `fallthrough` attribute in the C++ working draft](https://eel.is/c++draft/dcl.attr.fallthrough)
- [Transfers around initialized block variables](https://eel.is/c++draft/stmt.dcl)
