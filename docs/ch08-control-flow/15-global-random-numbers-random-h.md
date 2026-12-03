# 8.15 Global random numbers (Random.h)

A program split across several source files may need one continuing random sequence. Giving every file its own engine duplicates state, while constructing an engine inside every helper restarts a sequence. The design problem is therefore one of ownership: place one engine where every translation unit can reach the same entity without creating multiple definitions.

## One shared state

Lessons 7.9 and 7.10 established the tool for a definition that belongs in a header: an inline definition may appear identically in several translation units and still denotes one entity with one address. That rule lets a header own the engine while ordinary source files ask it for values.

This nested view shows two source files reaching the same engine through one header function.

```mermaid
flowchart TD
    accTitle: Two source files share one inline random engine from Random.h
    accDescr: Main.cpp and badge.cpp each request a roll from the between function in Random.h, and that function advances the same inline global engine.
    subgraph main["main.cpp"]
        mainCall[Request roll]
    end
    subgraph badge["badge.cpp"]
        badgeCall[Request roll]
    end
    subgraph header["Random.h"]
        between[between function] --> engine[One g_engine]
    end
    mainCall --> between
    badgeCall --> between
```

Both arrows enter the same `between` function and end at the same `g_engine`; the second request continues from the state left by the first rather than beginning another engine.

The engine is global because its namespace-scope definition must outlive every request. It is not exposed in the global namespace: the lowercase `chance` namespace keeps the book's names separate, and the `g_` prefix marks `g_engine` as global state according to the naming convention from Chapter 7.

Global mutable state normally deserves suspicion. In this case, continuity is precisely the service being provided, and a narrow function controls how callers use it. A larger application might instead pass an engine into the parts that need it for easier testing, but references and richer interface design arrive in later chapters.

## Build the header

The complete header has three jobs: create a seeded engine, define the one shared engine, and offer a bounded integer operation.

```cpp title="Filename: Random.h"
{{#include ../../examples/ch08/15-random-header/Random.h}}
```

The `RANDOM_H` include guard prevents one translation unit from processing the header's definitions twice through repeated includes. Guards act within a translation unit; `inline` solves the separate problem of the same definitions appearing in multiple translation units.

`makeEngine` gathers seed material once for the initialization of `g_engine`. It returns an `std::mt19937` whose state then remains in the inline variable. The helper is also inline because its complete definition is in the header.

`between` constructs a uniform integer distribution for the requested inclusive bounds and passes the shared engine to it. Constructing this distribution does not reset `g_engine`; each call advances the existing state. The minimum should not exceed the maximum because that ordering is a precondition of the distribution.

All three definitions are original to this project and intentionally small. The header does not try to hide policy behind a large utility class, nor does it claim cryptographic security. It packages exactly the seeding and range operation needed by these lessons.

## Use it from two source files

The first source file includes the header, makes one request, and then calls a function defined in the other source file:

```cpp title="main.cpp"
{{#include ../../examples/ch08/15-random-header/main.cpp}}
```

The second source file independently includes the same header and makes another request:

```cpp title="badge.cpp"
{{#include ../../examples/ch08/15-random-header/badge.cpp}}
```

Each `.cpp` file is preprocessed into its own translation unit, so each sees an inline definition from `Random.h`. The one-definition rule permits those identical inline definitions, and there is one `chance::g_engine` object shared between them.

Changing only one translated copy would violate that identical-definition requirement. Keep the implementation in the header rather than duplicating it by hand in source files.

One actual run produced this console view:

```text title="Output (example)"
{{#include ../../examples/ch08/15-random-header.example}}
```

The two values happen to match in this captured run, but equality is not evidence that the engine restarted: independent die rolls may legitimately land on the same face. The structural evidence is the inline variable in the diagram and header, while the `.match` companion checks only that each displayed value is from 1 through 6.

On another run, either or both values can differ because initialization gathers fresh seed material. Within one run, however, calls from both source files consume one evolving stream in call order. If `badge.cpp` made several requests before returning, those requests would advance the state seen by the next call from `main.cpp` as well.

## Reuse the header carefully

To reuse the facility, copy `Random.h` into the project, include it where a bounded integer is needed, and call `chance::between(minimum, maximum)`. Compile and link every source file in the project in the same way that the checked example compiles both `main.cpp` and `badge.cpp`.

There is no need to seed at each call site. Initialization of the inline global happens once before it is first used during the program's run, and all callers share the resulting engine. Keeping seeding inside the header also prevents source files from silently choosing conflicting policies.

The convenience has a cost: tests cannot select a fixed seed through this tiny interface, and output depends on hidden shared state. When reproducibility matters, a program can use a locally owned engine with a recorded seed, as lesson 8.14 described. Choose the ownership model that makes the sequence's lifetime and testing policy clear.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the two request arrows in the diagram. Where do they meet, and why is there only one object at their destination?

<details>
<summary>Answer</summary>

They meet at `between`, which uses `g_engine`. The variable is an inline definition in the header, so its identical definitions across translation units denote one shared entity.

</details>

**Question 2.** What separate problems do the include guard and `inline` solve?

<details>
<summary>Answer</summary>

The guard prevents repeated processing within one translation unit. `inline` permits identical definitions in multiple translation units and makes the inline variable one shared entity.

</details>

**Question 3.** Why does matching output such as 3 and 3 not prove that the engine was reseeded?

<details>
<summary>Answer</summary>

Two valid draws from one continuing die distribution can produce the same face by chance. Ownership and state continuity must be determined from the design, not from one pair of outputs.

</details>

</details>

## Summary

- An inline variable in a header can provide one shared engine to several translation units.
- The include guard prevents repeated header processing within one translation unit; `inline` handles definitions across translation units.
- `chance::g_engine` is seeded once and keeps its state between calls from every source file.
- `chance::between` creates a distribution for the requested bounds without recreating the engine.
- Shared global state is convenient here, but a locally owned fixed-seed engine is easier when tests require reproducibility.

## Further reading

- [Inline declarations in the C++ working draft](https://eel.is/c++draft/dcl.inline)
- [The one-definition rule in the C++ working draft](https://eel.is/c++draft/basic.def.odr)
