# 7.7 External linkage and variable forward declarations

A program split across source files sometimes needs one shared object rather than one private object per translation unit. The compiler still translates each file separately, so every file that uses the object needs a declaration, while the complete program must supply exactly one definition.

## Many declarations, one definition

A name with **external linkage** can denote the same entity from declarations in different translation units. Functions at namespace scope have external linkage by default, and non-const namespace-scope variables do too unless another rule changes their linkage.

This path connects a shared header declaration and two uses to one definition.

```mermaid
flowchart TD
    accTitle: External declarations lead to one shared definition
    accDescr: A header declares g_taskCount with extern. Main.cpp and globals.cpp include that declaration, while globals.cpp contains the program's single definition.
    declaration[Header declaration] --> mainUse[main use]
    declaration --> update[helper use]
    mainUse --> definition[one definition]
    update --> definition
```

Notice that both uses end at one definition rather than separate objects inside each box.

A **declaration** tells the compiler a name and type. A **definition** also supplies the entity that the program uses. The same entity may have several compatible declarations, but an ordinary externally linked variable needs one definition in the program.

## Declaring a variable with `extern`

The `extern` specifier makes this header line a declaration rather than a definition:

```cpp
extern int g_taskCount;
```

One source file then provides the definition and initializer:

```cpp
int g_taskCount{2};
```

The declaration and definition must agree on the type and linkage. Putting the declaration in a header gives every including source file the same statement of the interface, instead of asking contributors to repeat it by hand.

An `extern` declaration is often called a **variable forward declaration** because it introduces the name before this translation unit reaches a definition. Unlike a function declaration, it needs the `extern` keyword to avoid becoming an ordinary variable definition.

Do not put the non-inline initialized definition in the header. Each source file would include it and create another external definition, recreating the two-definition failure shown later. The header is the meeting point for declarations; the owning source file is the meeting point for storage and initialization.

Namespace-scope `const` variables normally have internal linkage, so a shared constant needs an explicit external-linkage design. The example uses `extern` on both its header declaration and its initialized definition:

```cpp
extern const int g_taskLimit{5};
```

The initializer makes that line a definition; `extern` gives the const name external linkage. Lesson 7.10 introduces `inline constexpr` constants, which are usually more convenient for a modern header.

## A checked shared variable

The project below declares two globals and a function in `globals.h`. `globals.cpp` owns both variable definitions, and `main.cpp` observes the same mutable count before and after `addTask` changes it.

```cpp title="globals.h"
{{#include ../../examples/ch07/07-external/globals.h}}
```

```cpp title="globals.cpp"
{{#include ../../examples/ch07/07-external/globals.cpp}}
```

```cpp title="main.cpp"
{{#include ../../examples/ch07/07-external/main.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/07-external.out}}
```

The value changes from 2 to 3 across files because both translation units refer to one object. `g_taskLimit` is also one shared object, but its `const` type prevents modification after initialization.

If the definition were missing instead, each use could still compile because its translation unit has a declaration. Linking would fail when no definition could resolve the name. A declaration answers “what is this?” during compilation; the definition answers “where is the entity?” for the complete program.

The function declaration needs no `extern` keyword because an ordinary namespace-scope function already has external linkage. Function forward declarations from lesson 2.7 have been using this rule all along.

## What the linker rejects

If two source files define the same ordinary externally linked variable, the program violates the one-definition rule. Each file may compile on its own, but the linker sees two candidates for one entity.

This path shows why adding declarations is allowed while adding another definition is not.

```mermaid
flowchart TD
    accTitle: The linker accepts one definition and rejects two
    accDescr: The linker collects declarations and definitions. One matching definition resolves the name, while two definitions lead to a multiple-definition error.
    collect[Collect same name] --> count{Definitions found?}
    count -->|one| resolve[Resolve all uses]
    count -->|two| error[Link error]
```

The two-definition path ends before a runnable program exists.

This intentionally failing project puts one `g_status` definition in each of two source files:

```cpp title="first.cpp"
{{#include ../../examples/ch07/07-two-definitions.fail/first.cpp}}
```

```cpp title="second.cpp"
{{#include ../../examples/ch07/07-two-definitions.fail/second.cpp}}
```

```cpp title="main.cpp"
{{#include ../../examples/ch07/07-two-definitions.fail/main.cpp}}
```

Moving the definition into one source file and putting an `extern` declaration in a shared header repairs the ownership. The header should declare; one source file should define.

This is the simplest useful form of the **one-definition rule**: one ordinary variable or function that is used by the program needs one program definition. The complete rule has exceptions for items such as inline definitions and templates; lesson 7.9 introduces the inline exception without requiring the rest yet.

External linkage is not permission for unrestricted mutation. It only supplies cross-file identity. The design warning from lesson 7.8 still applies to `g_taskCount`: prefer functions and explicit values when the whole program does not truly need direct access to one mutable object.

> [!BEST-PRACTICE]
> Give an externally linked variable one obvious owning source file, and put its `extern` declaration in a header.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the first diagram. How many `g_taskCount` objects do `main.cpp` and `globals.cpp` share?

<details>
<summary>Answer</summary>

They share one object, supplied by the single definition in `globals.cpp`.

</details>

**Question 2.** Does `extern int g_taskCount;` allocate and initialize another integer?

<details>
<summary>Answer</summary>

No. It declares the externally linked object so this translation unit can refer to the definition elsewhere.

</details>

</details>

## Summary

- External linkage lets declarations in different translation units denote one entity.
- A shared variable may have several compatible declarations but needs one definition.
- `extern` declares a variable whose definition is supplied elsewhere.
- An initialized `extern const` line can define a const object with external linkage.
- Namespace-scope functions have external linkage by default.
- Two definitions of one ordinary externally linked variable cause a link failure.

## Further reading

- [Linkage rules in the C++ working draft](https://eel.is/c++draft/basic.link)
- [Storage-class specifiers in the C++ working draft](https://eel.is/c++draft/dcl.stc)
- [One-definition rule in the C++ working draft](https://eel.is/c++draft/basic.def.odr)
