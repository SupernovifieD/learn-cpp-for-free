# 8.5 Switch statement basics

A long `if`/`else if` chain can compare one value with many exact alternatives, but its shape suggests a sequence of questions. A `switch` expresses a different idea: evaluate one value, then transfer control directly to the label that carries the matching constant. The labels are destinations, not conditions tested from top to bottom.

## Dispatch to a label

Picture a switch as a routing desk. The condition supplies one value, the matching label supplies a destination, and execution begins with the statement after that label.

This path follows the value 2 directly to its matching body.

```mermaid
flowchart TD
    accTitle: A switch transfers control directly to one matching label
    accDescr: The condition produces the value two. Control transfers to case two, its body runs, and break continues after the switch.
    value[Condition gives 2] -->|match| label[case 2]
    label --> body[Run case body]
    body --> stop[break]
    stop --> after[After switch]
```

Notice that the route does not pass through `case 1`. A case label marks a possible entry point; it does not perform a runtime comparison statement of its own.

The basic shape is:

```cpp
switch (value)
{
    case constant:
        break;
}
```

The condition is evaluated once. Its value must have integral or enumeration type, or a class type that converts to one of those types. Through this chapter, the practical choices are integers and characters because enumerations and user-defined classes arrive later.

Each `case` needs a constant expression convertible to the adjusted condition type. A runtime variable cannot become a case label because the compiler builds the destinations before the program runs.

The labels themselves do not belong to the value they name. They belong to statements inside the switch body. This distinction matters: dispatch chooses where statement execution starts, then the usual control-flow rules take over. It also explains why a case label ends with a colon rather than holding a condition in parentheses.

## Cases and the default route

If one case constant equals the condition value, execution transfers to the statement after that label. When none matches, `default` supplies a fallback destination. A switch may contain at most one `default`, and it does not need to appear last, though placing it last makes the route familiar to readers.

This decision shows what happens when a label may be absent.

```mermaid
flowchart TD
    accTitle: A default label handles a value with no matching case
    accDescr: The switch looks for one matching label. A match enters that case, while no match enters default. Both routes later leave the switch.
    value[One value] --> match{Label exists?}
    match -->|yes| body[Matching body]
    match -->|no| fallback[Default body]
    body --> after[After switch]
    fallback --> after
```

Without a matching case and without `default`, none of the switch body runs. Control continues after the switch.

`default` is not an error handler built into the language. It is the label selected when no case value matches. Its body may report an invalid command, choose a sensible fallback, or deliberately do nothing; the surrounding program decides what an unmatched value means.

The following checked program selects the south dock and then exercises the default route:

```cpp title="switch.cpp"
{{#include ../../examples/ch08/05-switch.cpp}}
```

```text title="Output"
{{#include ../../examples/ch08/05-switch.out}}
```

`break` terminates the enclosing switch, so each route continues after its body. A `return` could instead end the whole function call. Lesson 8.6 shows the path produced when neither statement stops a case.

The location after the switch is therefore a meeting point for every route ended by `break`, as well as for an unmatched route when no `default` exists. Thinking in terms of that meeting point helps distinguish `break` from `return`: one rejoins the current function, while the other sends control back to the caller.

## Character commands

A character is an integral type, so character literals make useful case constants. This session reads one command and dispatches to the corresponding label.

```cpp title="menu.cpp"
{{#include ../../examples/ch08/05-menu.cpp}}
```

```text title="Session"
{{#include ../../examples/ch08/05-menu.session}}
```

Only the character `s` is compared as a value; the visible word `Save label` is the selected action. Another valid input could choose `p`, while every other character follows `default`.

## What a switch cannot select

A `std::string` is not an integral or enumeration value, so it cannot be the switch condition. Use an `if` chain with string comparisons when commands are whole words.

This program is rejected because its condition is a string:

```cpp title="string-switch.fail.cpp"
{{#include ../../examples/ch08/05-string-switch.fail.cpp}}
```

A case label also cannot depend on a non-constant local variable:

```cpp title="runtime-case.fail.cpp"
{{#include ../../examples/ch08/05-runtime-case.fail.cpp}}
```

`constexpr` named integers can serve as labels when their values are distinct and convertible to the switch type. Duplicate case values are ill-formed even when they were written with different expressions.

## Switch or if chain?

The two forms describe different kinds of routing.

| Question | Prefer `switch` | Prefer `if` chain |
|---|---|---|
| What is compared? | One integral value | Any boolean condition |
| What selects a route? | Exact constant label | Range or relation |
| How is the route read? | Jump to a destination | Test in written order |

A switch is especially clear for character commands and small integer codes. An `if` chain remains the right picture for ranges such as `temperature < 0` or for conditions involving several variables.

Do not reshape a range into dozens of case labels merely to use a switch. The compact syntax would hide the actual idea: membership in a range. Conversely, a chain that repeatedly asks whether the same command equals one literal after another often becomes easier to scan when each destination has a case label.

> [!BEST-PRACTICE]
> Use `default` when an unexpected value needs an explicit response. Omit it only when doing nothing for all unlisted values is a deliberate route.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the first diagram with condition value 2. Does execution run the statements beneath `case 1` on its way to `case 2`?

<details>
<summary>Answer</summary>

No. Control transfers directly to the statement after the matching `case 2` label.

</details>

**Question 2.** Could a case label use an integer read from `std::cin` earlier in the run?

<details>
<summary>Answer</summary>

No. A case label requires a converted constant expression; input produces a runtime value.

</details>

**Question 3.** Which form better describes a route for `score >= 90`: `switch` or `if`?

<details>
<summary>Answer</summary>

An `if` statement directly expresses that relational condition. A switch selects exact constant values rather than a range.

</details>

</details>

## Summary

- A switch evaluates one condition and transfers control to a matching label.
- Conditions use integral or enumeration values; this chapter uses integers and characters.
- Case labels require distinct constant expressions convertible to the condition type.
- `default` handles the route with no matching case.
- `break` leaves the switch; `return` leaves the function.
- Prefer `if` for ranges, strings, and conditions involving several values.

## Further reading

- [Switch statements in the C++ working draft](https://eel.is/c++draft/stmt.switch)
- [Break statements in the C++ working draft](https://eel.is/c++draft/stmt.break)
