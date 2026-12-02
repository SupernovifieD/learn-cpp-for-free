# 7.4 Introduction to global variables

Sometimes several functions need to observe the same value. Placing a variable outside every function makes its name available at namespace scope and gives its object storage for the whole program, but that convenience also widens the amount of code that can depend on it.

## One object across the run

A **global variable** is defined at namespace scope, outside every function. Its name is visible from its declaration to the end of the relevant namespace region, subject to the lookup rules, and its object has static storage duration.

This lifetime diagram contrasts one global object with automatic locals created during two calls.

```mermaid
sequenceDiagram
    accTitle: A global object outlives locals from two calls
    accDescr: The program creates the global visitor count before main. Each recordVisit call creates and destroys its own locals, while the global survives until program termination.
    participant Program
    participant Global
    participant Function
    participant Local
    Program->>+Global: create before main
    Program->>+Function: first call
    Function->>+Local: create
    Local-->>-Function: destroy
    Function-->>-Program: return
    Program->>+Function: second call
    Function->>+Local: create again
    Local-->>-Function: destroy again
    Function-->>-Program: return
    Global-->>-Program: destroy at termination
```

Notice that the global has one uninterrupted activation while the local has two separate activations.

Variables that belong to namespace scope and are not `thread_local` have static storage duration. Their storage lasts for the program's duration, whether their names have internal or external linkage; later lessons separate those linkage choices.

## File scope around functions

For the simple global namespace used here, a global name declared near the top of a source file can be found by functions that appear after it. Code before the declaration cannot use that name without an earlier declaration.

This nested-box diagram places a global declaration around the later function regions in one file.

```mermaid
flowchart TD
    accTitle: A source-file region containing a global and two functions
    accDescr: The file region contains g_visitorCount, recordVisit, and main. Each function has its own nested block, and both later functions can find the global declaration.
    subgraph file["source-file region"]
        global[g_visitorCount]
        subgraph record["recordVisit body"]
            update[update global]
        end
        subgraph mainBlock["main body"]
            read[read global]
        end
    end
    global --> update
    global --> read
```

The arrows cross function boxes because both uses find the same namespace-scope name; locals declared inside either function would stay inside that function's box.

This book prefixes every global variable and global constant with `g_`, followed by camelCase. The prefix makes broad state visible at each use: `g_visitorCount` cannot be mistaken for an ordinary local named `visitorCount`.

A global's namespace scope can span more than one physical file through declarations, but that does not happen merely because two files repeat a spelling. Linkage and declarations control cross-file identity, as lessons 7.6 and 7.7 explain. For now, read the source-file box as the portion of the global namespace visible in this translation unit.

Qualification can make ownership even clearer. If the variable belongs to a user-defined namespace, a use such as `traffic::g_visitorCount` states both the namespace and the global naming convention. Keeping unavoidable globals in a named namespace also avoids filling the global namespace with project-specific names.

## Initialization before `main`

Static initialization happens as part of program startup. A global scalar with no explicit initializer is zero-initialized, unlike an uninitialized automatic scalar local.

The following program deliberately omits the initializer for `g_visitorCount`. Its first output line verifies the initial zero, and two function calls change the same object.

```cpp title="globals.cpp"
{{#include ../../examples/ch07/04-globals.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/04-globals.out}}
```

The count does not start over inside `recordVisit` because the function does not own it. Both calls reach the one object in the outer file region.

`g_dailyLimit` is a global constant and follows the same `g_` naming rule. A scalar `const` object needs an initializer because its value cannot be assigned later. Prefer an explicit initializer for every global, including values that should begin at zero, because the intended starting state then appears in the declaration.

Static duration does not mean that a variable is immutable. `g_visitorCount` lives for the whole run and changes twice, while `g_dailyLimit` lives for the whole run and cannot be changed after initialization. Duration and constness answer different questions.

Nor does static duration say which files can name the object. A file-private global and a program-shared global can both exist for the entire run. This is the reason the chapter keeps duration and linkage on separate branches of its concept map.

## Use the narrowest owner

A global constant can describe a program-wide fact without allowing mutation. A non-const global permits every function that can name it to change shared state, which makes the effect of a call harder to predict. Lesson 7.8 develops that cost and shows narrower alternatives.

Before choosing a global, ask who owns the value. If one calculation owns it, use a local; if callers supply it, use a parameter; if the entire program shares a fixed fact, a global constant may fit. That ownership question usually produces a narrower design than beginning with “several functions need it.”

> [!BEST-PRACTICE]
> Prefer local variables and parameters. Use a global only when the value genuinely belongs to the program rather than to one call.

<details>
<summary>Check your understanding</summary>

**Question 1.** In the lifetime diagram, which object survives between the two function calls?

<details>
<summary>Answer</summary>

The global object survives. Each call's local object is destroyed before that call returns.

</details>

**Question 2.** What value does an uninitialized global `int` receive during static initialization?

<details>
<summary>Answer</summary>

It is zero-initialized, so its value is 0. Writing an explicit initializer is still clearer.

</details>

</details>

## Summary

- A global variable is defined at namespace scope, outside every function.
- Its object has static storage duration and exists for the program's duration.
- A global scalar without an explicit initializer is zero-initialized.
- Global variables and constants use the `g_` prefix followed by camelCase in this book.
- Later functions can find an earlier global declaration in their enclosing namespace.
- Prefer locals and parameters unless the value truly needs a program-wide owner.

## Further reading

- [Static storage duration in the C++ working draft](https://eel.is/c++draft/basic.stc.static)
- [Static initialization in the C++ working draft](https://eel.is/c++draft/basic.start.static)
