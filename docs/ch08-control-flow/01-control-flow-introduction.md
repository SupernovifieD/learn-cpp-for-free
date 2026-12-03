# 8.1 Control flow introduction

Reading source code from top to bottom works only until a statement changes what comes next. A condition can select one route, a loop can return to an earlier point, a jump can skip ahead, and a halt can end the route entirely. To reason about such a program, trace the path execution actually takes rather than the order in which the lines are printed on the page.

## From a list to a route

**Straight-line execution** moves from one statement to the following statement. A **control-flow statement** can replace that single next step with a choice about where execution continues.

This path follows a parcel through a badge check and then a repeated scan.

```mermaid
flowchart TD
    accTitle: One route through a branch and a loop
    accDescr: A failed badge check ends the route. A valid badge reaches a loop that scans one parcel and returns to its condition until no parcels remain.
    start[Arrive] --> badge{Badge valid?}
    badge -->|no| finish[Finish]
    badge -->|yes| left{Parcels left?}
    left -->|yes| scan[Scan one parcel]
    scan --> left
    left -->|no| finish
```

Notice the two different arrow shapes in the route: the badge creates alternatives, while the scan arrow returns to an earlier question. The diagram explains the idea without requiring the branch and loop syntax that later lessons introduce.

Every route still consists of individual statements. Control flow changes only which statement runs next and whether a statement may run again.

## Five families of path

The chapter separates control-flow tools by the route they create. This table is a map, not a syntax reference; follow its lesson links when each family arrives.

| Path family | What happens next | Lessons |
|---|---|---|
| Branch | One route is selected | [8.2](02-if-statements-and-blocks.md)–8.6 |
| Loop | A route may repeat | 8.8–8.10 |
| Loop transfer | The current loop route changes | 8.11 |
| Jump | Execution continues at a label | 8.7 |
| Halt | The program stops early | 8.12 |

An exception will eventually form another kind of path, but exceptions need language tools from a later chapter. Naming them here completes the map without teaching their syntax early.

The same program may nest several families. A loop can contain a branch, a branch can contain another loop, and a branch inside a loop can leave it. A useful trace asks one question at every arrow: “Which statement runs next?”

## Trace state, not indentation

A path diagram records the information needed at each decision. In the parcel route, the badge result selects the first arrow and the number of parcels left selects each later arrow. Indentation helps people see intended structure, but the language rules—not the amount of whitespace—decide which statement an arrow controls.

This state diagram compresses the same route into three meaningful stages.

```mermaid
stateDiagram-v2
    accTitle: Parcel processing as three states
    accDescr: Processing starts at the badge check, moves to scanning when the badge is valid, repeats scanning while parcels remain, and then finishes.
    [*] --> Badge
    Badge --> Finished: invalid
    Badge --> Scanning: valid
    Scanning --> Scanning: parcel remains
    Scanning --> Finished: none remain
    Finished --> [*]
```

The self-arrow on `Scanning` means the program can revisit that state; it does not mean several scans happen at once. A trace can therefore record the current state and the value that selects the outgoing arrow.

> [!NOTE]
> A flowchart emphasizes statements and decisions. A state diagram emphasizes the stage the program is in. This chapter uses whichever picture makes the next step clearest.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the first diagram for a valid badge and two parcels. Which decision is asked once, and which decision is asked three times?

<details>
<summary>Answer</summary>

`Badge valid?` is asked once. `Parcels left?` is asked before each of the two scans and once more to discover that no parcels remain, so it is asked three times.

</details>

**Question 2.** In the state diagram, what does the self-arrow on `Scanning` communicate?

<details>
<summary>Answer</summary>

After one parcel is handled, processing can return to the scanning state when another parcel remains. It pictures repetition.

</details>

</details>

## Summary

- Straight-line execution advances to the next statement.
- A control-flow statement changes which statement runs next or whether work repeats.
- Branches select routes, loops revisit routes, jumps relocate execution, and halts stop it.
- Trace a program by following its actual arrows and the state used at each decision.
- Flowcharts emphasize paths; state diagrams emphasize stages.

## Further reading

- [Statements in the C++ working draft](https://eel.is/c++draft/stmt.stmt)
- [Selection statements in the C++ working draft](https://eel.is/c++draft/stmt.select)
- [Iteration statements in the C++ working draft](https://eel.is/c++draft/stmt.iter)
