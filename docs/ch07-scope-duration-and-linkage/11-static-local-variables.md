# 7.11 Static local variables

An ordinary local starts over whenever its block runs again. Sometimes a function needs a private value that callers cannot name but that still remembers earlier calls. A static local combines that narrow block scope with storage that lasts for the program.

## One name, one persistent object

A **static local variable** is declared inside a block with `static`. Its name has block scope and no linkage, like an ordinary local name, but its object has static storage duration.

This lifetime diagram follows an automatic local and a static local through three calls.

```mermaid
sequenceDiagram
    accTitle: A static local persists while automatic locals are recreated
    accDescr: The first call initializes the static object. Each call creates and destroys a separate automatic local, while the static object remains until program termination.
    participant Calls
    participant Static
    Calls->>+Static: initialize 1
    Calls->>+Calls: automatic 1
    Calls-->>-Calls: ends
    Calls->>Static: keep 2
    Calls->>+Calls: automatic 1
    Calls-->>-Calls: ends
    Calls->>Static: keep 3
    Calls->>+Calls: automatic 1
    Calls-->>-Calls: ends
    deactivate Static
```

Notice the three short automatic activations beside one uninterrupted static activation.

The syntax adds `static` to a block variable definition:

```cpp
static int persistentCount{0};
```

The declaration remains inside the function, so code outside that block cannot name `persistentCount`. The object is nevertheless the same object on every call.

This use of `static` differs from the namespace-scope use in lesson 7.6. At block scope it selects static storage duration; at namespace scope it gives a name internal linkage.

The specifier does not make the value constant. `persistentCount` may change on every call because `static` controls storage duration here, while `const` would control whether the object may be modified. A declaration may use both specifiers when it needs a persistent value that never changes after initialization.

## Initialization happens once

Dynamic initialization of a static block variable occurs the first time control passes through its declaration. Later passes skip the initializer and keep the stored value.

The initializer does not have to be a constant expression. A function could obtain a starting value on first use:

```cpp
static int nextTicket{readStartingTicket()};
```

The call to `readStartingTicket` happens only when execution first reaches the declaration. This “initialize on first use” behavior can avoid a dependency between globals during program startup, although the persistent hidden state still deserves care.

Initialization completes before another thread may use the object; the language makes concurrent first entry wait. Threads arrive in a later chapter, so the important rule here is that the initializer produces one object once.

## Watch both counters change

The checked program calls `printCounters` three times without a loop. Each call creates `automaticCount` with 1, increments the existing `persistentCount`, and prints both values.

```cpp title="static-locals.cpp"
{{#include ../../examples/ch07/11-static-locals.cpp}}
```

The data table is generated from the program's checked output.

{{#table ../../examples/ch07/11-static-locals.out header="Call | Automatic | Static"}}

Notice that the Automatic column repeats 1 because three objects are initialized separately. The Static column advances because all calls modify one persistent object.

The same pattern can allocate sequence numbers or count calls without exposing a global name. For example, a function can increment a static local before returning the next identifier. The caller sees the result, but it cannot directly overwrite the counter.

That privacy is useful but incomplete. The value is still hidden mutable state: a call's result may depend on how often other code called the function first.

Returning to the diagram helps expose that dependency. The third call reaches the same long activation that the first call created, so the call cannot be understood as if execution began with a fresh object. The function's documentation and name should make that remembered history unsurprising.

## Choose persistence deliberately

A static local works well when one function truly owns state for the whole run and that state should not be reset between calls. It is a poor fit when tests or callers need to supply the starting state, inspect it directly, or run independent scenarios.

An ordinary local makes each call independent. A parameter makes the input visible, and a returned value makes the result visible. Prefer those designs until persistence is part of the function's stated job.

Do not use a static local merely to avoid passing a value. Removing a parameter may shorten a call expression, but it transfers information into invisible history and makes independent tests harder to arrange.

Static locals of simple scalar types require no manual cleanup. For object types introduced later, destruction happens during program termination if construction completed, which can create ordering concerns similar to other static-duration objects.

> [!WARNING]
> A narrow name does not guarantee simple behavior. Document that a function remembers earlier calls when a static local affects its result.

<details>
<summary>Check your understanding</summary>

**Question 1.** In the lifetime diagram, which activation survives from the first call through the third?

<details>
<summary>Answer</summary>

The Static activation survives. Each automatic activation ends before the next call begins.

</details>

**Question 2.** Fill in the next table row if `printCounters(4)` is called: what are the Automatic and Static values?

<details>
<summary>Answer</summary>

The row would be `4 | 1 | 4`. A new automatic object starts at 1, while the persistent object advances from 3 to 4.

</details>

**Question 3.** Can `main` name `persistentCount` directly because its storage lasts for the program?

<details>
<summary>Answer</summary>

No. Its block scope still confines the name to `printCounters` even though the object's storage has static duration.

</details>

</details>

## Summary

- A static local has block scope, static storage duration, and no linkage.
- Its dynamic initializer runs the first time control reaches the declaration.
- Later calls reuse the same object and preserve its stored value.
- An automatic local is created afresh for each execution of its block.
- A static local can keep implementation state private to one function.
- Persistent hidden state can make calls depend on earlier calls, so use it deliberately.

## Further reading

- [Static storage duration in the C++ working draft](https://eel.is/c++draft/basic.stc.static)
- [Initialization of static block variables in the C++ working draft](https://eel.is/c++draft/stmt.dcl)
- [Block scope in the C++ working draft](https://eel.is/c++draft/basic.scope.block)
