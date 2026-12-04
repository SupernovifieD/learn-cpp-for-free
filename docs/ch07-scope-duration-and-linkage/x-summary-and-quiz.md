# 7.x Chapter 7 summary and quiz

A declaration answers three questions that are often blurred together: where its name can be found, when its object exists, and whether declarations in different translation units denote the same entity. This review keeps those axes separate while connecting blocks, namespaces, storage duration, and linkage. The pictures come first so you can reason about each program before reading its declarations.

This concept map asks the three questions in a reading order before one design decision.

```mermaid
flowchart TD
    accTitle: Three independent questions guide where a declaration belongs
    accDescr: Ask where a name is visible, when its object exists, and whether other translation units share the entity, then choose the declaration's home.
    declaration[Choose a declaration] --> scope[Where visible?]
    scope --> duration[When alive?]
    duration --> linkage[Which files share?]
    linkage --> placement[Choose its home]
```

The arrows give a reading order rather than causes: each question still needs an independent answer.

## Chapter summary

- [Lesson 7.1](01-compound-statements-blocks.md) used braces to make several statements act as one and to open a nested region for names.
- [Lesson 7.2](02-user-defined-namespaces-and-the-scope-resolution-operator.md) organized names in user-defined namespaces and selected them with `::`.
- [Lessons 7.3](03-local-variables.md) and [7.4](04-introduction-to-global-variables.md) contrasted block-scoped automatic locals with namespace-scoped objects that last for the program.
- [Lesson 7.5](05-variable-shadowing-name-hiding.md) followed lookup to the nearest matching declaration and explained why the book's flags reject shadowing.
- [Lessons 7.6](06-internal-linkage.md) and [7.7](07-external-linkage-and-variable-forward-declarations.md) separated file-private entities from one entity shared across translation units.
- [Lesson 7.8](08-why-non-const-global-variables-are-evil.md) exposed the hidden dependencies created by shared mutable state.
- [Lessons 7.9](09-inline-functions-and-variables.md) and [7.10](10-sharing-global-constants-across-multiple-files-using-inline-variables.md) placed identical inline definitions and `inline constexpr` constants safely in headers.
- [Lessons 7.11](11-static-local-variables.md) and [7.12](12-scope-duration-and-linkage-summary.md) combined block scope with static duration, then classified the chapter's declarations on all three axes.
- [Lessons 7.13](13-using-declarations-and-using-directives.md) and [7.14](14-unnamed-and-inline-namespaces.md) controlled which namespace names participate in lookup and which namespace version is the default.

## Quiz

Try each question before opening its answer. The first three ask you to read a picture; the remaining four are programming tasks with checked solutions.

### Question 1: classify one declaration

The diagram follows a local static variable through the chapter's three questions.

```mermaid
flowchart TD
    accTitle: Classification of a static local variable
    accDescr: Reading down the three independent properties, a static local name has block scope, its object has static storage duration, and the name has no linkage.
    item[static local] --> where[Block scope]
    where --> when[Static duration]
    when --> sharing[No linkage]
```

Notice that the narrow scope does not shorten the object's lifetime. If `static int ticket{700};` appears inside `nextTicket`, when can code name `ticket`, how long does the object live, and can another source file declare the same object with `extern`?

<details>
<summary>Answer</summary>

Code can name `ticket` only from its declaration to the end of that function block. The object has static storage duration, so it remains alive for the rest of the program after initialization. The local name has no linkage, so an `extern` declaration in another source file cannot reach that local object.

</details>

### Question 2: read two calls over time

This sequence diagram follows one function through two calls, separating an automatic local created per call from one static local that survives both calls.

```mermaid
sequenceDiagram
    accTitle: Automatic and static locals across two calls
    accDescr: The first call initializes the static object and creates then destroys an automatic object. The second call reuses the static object but creates a new automatic object.
    participant Caller
    participant Function
    Caller->>Function: call 1
    activate Function
    Function-->>Caller: fresh 1, static 1
    deactivate Function
    Caller->>Function: call 2
    activate Function
    Function-->>Caller: fresh 1, static 2
    deactivate Function
```

Notice that the automatic value starts again while the static value continues. What pair would the function report on a third call if both variables are incremented once per call?

<details>
<summary>Answer</summary>

It would report automatic value 1 and static value 3. A new automatic object is initialized during the third call, while the existing static object keeps its value from the second call.

</details>

### Question 3: repair a link error

This path collects two source files that try to own an ordinary externally linked definition with the same name.

```mermaid
flowchart TD
    accTitle: Two definitions collide at link time
    accDescr: First.cpp and second.cpp each define the same externally linked name. The linker finds both definitions and reports an error.
    first[first.cpp owns] --> second[second.cpp owns]
    second --> linker[Link same name]
    linker --> error[Two owners: error]
```

The first arrow only collects the two definitions; it does not mean one source file runs before the other. The source files may compile separately, and the collision appears when their compiled pieces are linked. How would you reorganize the declaration and definition so both files can use one `g_dispatchCount` object?

<details>
<summary>Answer</summary>

Put `extern int g_dispatchCount;` in a guarded header and include it wherever the name is needed. Put exactly one initialized definition, such as `int g_dispatchCount{0};`, in one source file. Both declarations then denote the one externally linked object owned by that source file.

</details>

### Question 4: keep a value between calls

Write `nextTicket` so its counter is hidden inside the function but survives between calls. Start at 700, increment before returning, and print the results of three calls without using a global variable.

<details>
<summary>Solution</summary>

```cpp title="static-ticket.cpp"
{{#include ../../examples/ch07/x-q4-static-ticket.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/x-q4-static-ticket.out}}
```

The name `ticket` stays inside `nextTicket`, while static storage duration preserves its value. This is useful state, but it is still hidden state, so callers cannot determine the next result from the arguments alone.

</details>

### Question 5: share one variable across files

Build a three-file project in namespace `depot`. A header should declare `g_packageCount` and `receivePackage`, one source file should define both, and `main.cpp` should call the function and print the shared count. Begin with two packages and receive one more.

<details>
<summary>Solution</summary>

```cpp title="count.h"
{{#include ../../examples/ch07/x-q5-shared-count/count.h}}
```

```cpp title="count.cpp"
{{#include ../../examples/ch07/x-q5-shared-count/count.cpp}}
```

```cpp title="main.cpp"
{{#include ../../examples/ch07/x-q5-shared-count/main.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/x-q5-shared-count.out}}
```

The guarded header supplies declarations, while `count.cpp` supplies the only definitions. Directly shared mutable state is deliberately visible in this exercise; a larger design would usually expose operations and keep the variable private.

</details>

### Question 6: share compile-time constants

Create a guarded `rates.h` with `inline constexpr` crate and label rates in namespace `pricing`. Use each constant from a different source file, then print the combined cost of three crates at 7 and four labels at 2. Keep the constants legal in every translation unit that includes the header.

<details>
<summary>Solution</summary>

```cpp title="rates.h"
{{#include ../../examples/ch07/x-q6-constants/rates.h}}
```

```cpp title="crates.cpp"
{{#include ../../examples/ch07/x-q6-constants/crates.cpp}}
```

```cpp title="labels.cpp"
{{#include ../../examples/ch07/x-q6-constants/labels.cpp}}
```

```cpp title="main.cpp"
{{#include ../../examples/ch07/x-q6-constants/main.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/x-q6-constants.out}}
```

`inline` permits the identical header definition in each translation unit, and `constexpr` exposes the initialized value while each file is compiled. The `g_` prefix signals that these names have namespace scope.

</details>

### Question 7: select a namespace version

Make namespace `protocol` contain an ordinary `v1` namespace and an inline `v2` namespace. Give both a `frameSize` function, then print the default size through `protocol::frameSize()` and the old size through an explicit `protocol::v1::frameSize()` call.

<details>
<summary>Solution</summary>

```cpp title="namespace-version.cpp"
{{#include ../../examples/ch07/x-q7-namespace-version.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/x-q7-namespace-version.out}}
```

Members of `v2` participate as members of `protocol` for this qualified lookup, so the shorter call chooses 48. Naming `v1` explicitly still reaches the older result, 32.

</details>

## What comes next

This chapter located names and objects; Chapter 8 follows the statements that use them. Branches, switches, loops, jumps, and halts will turn straight-line execution into paths that can be traced one decision at a time.
