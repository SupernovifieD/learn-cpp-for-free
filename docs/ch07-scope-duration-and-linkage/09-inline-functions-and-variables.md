# 7.9 Inline functions and variables

Headers are copied into every source file that includes them. A normal externally linked function definition placed in a header therefore becomes several definitions, which the linker rejects. The modern purpose of `inline` is to permit matching definitions in multiple translation units while keeping one program-wide entity.

## One header, several translation units

An **inline function** or **inline variable** with external linkage may be defined in multiple translation units. Those definitions must satisfy the one-definition rule, including being the same token sequence in each unit, and the complete program has one entity with one address.

This flow diagram follows one header definition into two translation units and back to one entity.

```mermaid
flowchart TD
    accTitle: An inline header definition appears in two units but denotes one entity
    accDescr: Cost.h is included into main.cpp and receipt.cpp. Each translation unit sees the same inline definition, and the linker treats them as one program entity.
    header[cost.h definition] --> main[main.cpp unit]
    header --> receipt[receipt.cpp unit]
    main --> entity[one inline entity]
    receipt --> entity
```

Notice that the header is copied twice during preprocessing, yet the bottom of the picture contains one entity rather than two private copies.

Write `inline` on a function definition in a header:

```cpp
inline int addFee(int price)
{
    return price + 3;
}
```

Every translation unit that uses the function needs a reachable definition. A guarded header supplies that definition consistently and avoids accidental drift between copies.

The keyword does not give a function internal linkage. An inline function keeps whatever linkage the other rules assign; the common header pattern uses external linkage so all translation units denote the one entity. A `static inline` function would instead remain private to each translation unit because `static` supplies internal linkage.

The one-entity guarantee has observable consequences. If code compares addresses of the same external inline function or variable from different translation units, those addresses identify the same entity. This is stronger than merely allowing the linker to discard convenient duplicates.

## Historical hint, modern guarantee

The keyword's name comes from an optimization hint: substituting a function body at a call site can remove call overhead. Compilers may perform that optimization without the keyword and may decline it when the keyword is present.

This layout separates the old hint from the rule programmers rely on today.

```mermaid
block-beta
    columns 2
    old["optimization hint<br/>never guaranteed"]
    modern["ODR permission<br/>multiple definitions"]
```

The right block is the dependable language meaning; `inline` is not a speed switch.

Inlining a large body into machine code is an optimizer decision based on the build, target, and call site. Use the keyword when the source-level definition belongs in a header, not as a performance guess.

A `constexpr` function is implicitly inline, so the language already permits its matching header definition in several translation units. Writing both `inline constexpr` on a function is therefore redundant, though `inline constexpr` remains a useful explicit combination for variables.

## The failure without `inline`

This intentionally failing project defines an ordinary external `addFee` function in `cost.h`, then includes the header in two source files:

```cpp title="cost.h"
{{#include ../../examples/ch07/09-header-definition.fail/cost.h}}
```

```cpp title="main.cpp"
{{#include ../../examples/ch07/09-header-definition.fail/main.cpp}}
```

```cpp title="receipt.cpp"
{{#include ../../examples/ch07/09-header-definition.fail/receipt.cpp}}
```

Each source file compiles a definition with external linkage. The linker then finds two definitions of the same ordinary function and rejects the program.

Header guards solve a different duplication problem. They prevent one translation unit from seeing a header body twice through repeated includes, but they do nothing about the same header being included once by each of two translation units. The failing project has guards and still needs `inline` or one source-file definition.

Moving a non-inline definition to one source file would fix the project, as would making the header definition inline. Choose based on whether callers need the definition in the header; a small ordinary function can usually stay in a source file behind a declaration.

## Inline variables since C++17

C++17 extended the same multi-definition model to variables. An inline variable in a header is one entity shared by all translation units, unlike the internally linked const copies from lesson 7.6.

The working project defines an inline `constexpr` global and an inline function in `cost.h`:

```cpp title="cost.h"
{{#include ../../examples/ch07/09-inline/cost.h}}
```

```cpp title="main.cpp"
{{#include ../../examples/ch07/09-inline/main.cpp}}
```

```cpp title="receipt.cpp"
{{#include ../../examples/ch07/09-inline/receipt.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/09-inline.out}}
```

Both source files see the same `addFee` body and the same `g_serviceFee` entity. The header guard prevents duplication inside one translation unit, while `inline` makes matching definitions across translation units legal.

Changing only one translated definition would violate the one-definition rule, and a diagnostic is not guaranteed. Keeping the definition in one guarded header makes mismatched copies much less likely than maintaining repeated source text.

An inline variable used in a translation unit needs a reachable definition, and the header provides it. There is no separate `extern` definition in a source file for this pattern. The initialized header line is both a declaration and a permitted definition in each including translation unit.

Do not add `inline` mechanically to every function. Large implementation details in headers increase recompilation work and expose code that could remain in a source file. Use the feature when a definition intentionally belongs with the header interface.

This pattern enables **header-only** code: declarations and permitted definitions can travel together without a separate implementation file. Lesson 8.15 uses it for the book's original `Random.h` design.

> [!BEST-PRACTICE]
> Use `inline` for a definition that intentionally belongs in a header, not to command the optimizer.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the first diagram. How many inline `addFee` entities exist after the header appears in two translation units?

<details>
<summary>Answer</summary>

One entity exists, provided the inline definitions satisfy the one-definition rule.

</details>

**Question 2.** Does writing `inline` require the compiler to replace every call with the function body?

<details>
<summary>Answer</summary>

No. Inline substitution is optional. The multiple-definition permission still applies even when calls remain calls.

</details>

</details>

## Summary

- A normal external function definition in a multiply included header causes duplicate definitions.
- An inline function or variable may have matching definitions in several translation units.
- Those definitions denote one entity with one address.
- `inline` does not force the optimizer to substitute a function body at a call site.
- Inline variables have been available since C++17.
- A guarded header is the natural home for one shared inline definition.

## Further reading

- [The inline specifier in the C++ working draft](https://eel.is/c++draft/dcl.inline)
- [One-definition rule in the C++ working draft](https://eel.is/c++draft/basic.def.odr)
