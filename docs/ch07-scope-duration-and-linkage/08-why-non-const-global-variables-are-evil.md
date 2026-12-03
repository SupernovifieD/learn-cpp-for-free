# 7.8 Why (non-const) global variables are evil

A function is easiest to understand when its inputs appear in its parameters and its result appears in its return value or output. A mutable global creates an invisible input and an invisible output: any function that can reach it may depend on or change state that is absent from the call.

## Hidden connections

When several functions point at one mutable global, reading one function is no longer enough to predict the next value. A call elsewhere may have changed the shared object first.

This layout contrasts hidden shared state with explicit value flow.

```mermaid
block-beta
    columns 2
    hidden["Mutable global<br/>hidden sharing"]
    explicit["Parameters<br/>visible flow"]
```

The left block stands for dependencies that no call expression shows; the right block exposes values at the function boundary.

Shared mutation also makes call order part of the answer. Two individually reasonable functions can produce different results when their order changes, and a test must reset global state before it can isolate either one.

## A name that promises too little

The following function sounds as though it only prints availability. It also decrements the global seat count before printing.

```cpp title="hidden-global.cpp"
{{#include ../../examples/ch07/08-hidden-global.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/08-hidden-global.out}}
```

The final line is 2 rather than 3 because `printAvailability` has changed an object not mentioned in its parameter list. A reader must inspect the function body and then search for every other use of `g_availableSeats` to understand future calls.

A clearer design passes the available count into a calculation and returns the new count, or gives the mutation a name such as `reserveSeat`. The call then advertises that state changes, even before later chapters introduce richer types for owning that state.

Putting a getter and setter around a global is only a partial improvement. The functions centralize access, but callers still communicate through state that is absent from their parameter lists. Prefer an explicit value flow whenever it represents the problem naturally.

## Startup dependencies across files

Globals with constant initialization are ready during static initialization, but some non-block variables require dynamic initialization. For ordinary ordered globals in different translation units with no ordering relationship, their dynamic initializations are indeterminately sequenced in a single-threaded startup: either one can finish first.

This path diagram shows the two permitted cross-file orders rather than promising one.

```mermaid
flowchart TD
    accTitle: Dynamic initialization across files can use either order
    accDescr: Program startup may initialize the File A global before the File B global, or File B before File A. Code should not assume one of these cross-file orders.
    start[Startup] --> first{First file?}
    first -->|A| aFirst[A initializes]
    aFirst --> bSecond[B initializes]
    first -->|B| bFirst[B initializes]
    bFirst --> aSecond[A initializes]
```

The two branches are both valid, so an initializer in one file should not depend on a dynamically initialized global in the other already having its final value.

The full rules also cover inline variables, templates, threads, and deferred initialization. The practical beginner rule is smaller: prefer constant initialization, and avoid cross-file global initialization dependencies. A function-local static in lesson 7.11 can defer initialization until the value is first needed.

## Narrower alternatives

Prefer locals for state owned by one call and parameters for values a caller supplies. Returning a result exposes the changed value, and a `const` global is reasonable when it represents a fixed program-wide fact.

These choices also make examples and tests repeatable. A function of explicit inputs can be called twice with the same values without first restoring hidden state. A function that consumes a mutable global may require setup and cleanup around every call.

When a mutable global truly cannot be avoided, put it in a clearly named namespace, keep the `g_` prefix, and restrict mutation through a small set of functions. This does not remove shared state, but it gives changes a searchable boundary and leaves most code unable to assign the variable directly.

Const globals do not carry the central mutation problem because no call can change them after initialization. They can still create initialization or linkage design questions, so prefer `constexpr` and the header pattern in lesson 7.10 for values known at compile time.

> [!BEST-PRACTICE]
> Make data flow visible in parameters and results. Treat mutable global state as a last resort with a narrow, named interface.

<details>
<summary>Check your understanding</summary>

**Question 1.** In the first diagram, why is the mutable-global design harder to reason about than the explicit-value design?

<details>
<summary>Answer</summary>

Its calls do not show the shared value entering or changing. The explicit design shows values at the function boundary.

</details>

**Question 2.** Which branch of the startup diagram should code assume?

<details>
<summary>Answer</summary>

Neither. Both cross-file orders are permitted in the situation shown, so the initializers should not depend on one happening first.

</details>

**Question 3.** Is a global `constexpr` constant harmful for the same reason as `g_availableSeats`?

<details>
<summary>Answer</summary>

No. The constant cannot be mutated by arbitrary functions. It may still need a sound linkage and initialization design.

</details>

</details>

## Summary

- A mutable global acts as a hidden input and output for every function that can reach it.
- Shared mutation makes behavior depend on calls elsewhere and complicates isolated tests.
- Dynamic initialization order across unrelated translation units should not be assumed.
- Prefer locals, parameters, and returned results so data flow appears at each call.
- Fixed global constants avoid the central mutation problem.
- If mutable global state is unavoidable, keep it in a namespace behind a small function interface.

## Further reading

- [Dynamic initialization of non-block variables in the C++ working draft](https://eel.is/c++draft/basic.start.dynamic)
- [C++ Core Guidelines: non-const global variables](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#Ri-global)
