# 7.10 Sharing global constants across multiple files (using inline variables)

A program-wide constant belongs in a header so every source file can use the same spelling and value. The difficult part is choosing what the header creates: a private copy in every translation unit, a declaration that needs one source-file definition, or one shared inline object.

## Three ways to cross a file boundary

The first design places an ordinary `constexpr` definition in a header. Namespace-scope const objects have internal linkage by default, so each translation unit receives a different object.

This diagram follows one header definition to two private copies.

```mermaid
flowchart TD
    accTitle: A non-inline constexpr header constant creates private copies
    accDescr: The constants header is included by first.cpp and second.cpp. Each translation unit receives its own internally linked constant object.
    header[constexpr header] --> first[first.cpp copy]
    header --> second[second.cpp copy]
```

Notice that the path ends at two objects even though both hold the same value.

The second design puts an `extern const` declaration in the header and one initialized definition in a source file. Both users reach one object, but the header declaration does not expose an initializer that can participate in constant expressions in those other translation units.

This diagram brings two uses together at the one source-file definition.

```mermaid
flowchart TD
    accTitle: An extern const declaration leads to one source-file definition
    accDescr: A header declaration serves two source files. Both uses resolve to one const definition owned by a source file.
    declaration[extern const header] --> first[first.cpp use]
    declaration --> second[second.cpp use]
    first --> owner[one definition]
    second --> owner
```

Notice that this design shares identity, but the constant's value is not present in the header declaration.

The third design writes `inline constexpr` in the header. `constexpr` requires an initialized constant object, while `inline` permits the matching definition to appear in every translation unit and still denote one entity with one address.

This diagram shows the two translated definitions joining as one inline entity.

```mermaid
flowchart TD
    accTitle: An inline constexpr header definition denotes one entity
    accDescr: First.cpp and second.cpp both see the initialized inline constexpr definition from the header. Their definitions denote one program-wide entity.
    header[inline constexpr] --> first[first.cpp view]
    header --> second[second.cpp view]
    first --> entity[one entity]
    second --> entity
```

Notice that this version combines the useful parts of the first two designs: the initialized value is visible in every translation unit, and the complete program has one object.

## Compare the designs

The table separates object identity from constant-expression use. Those properties happen to align for `inline constexpr`, but they are different questions.

| Header design | Objects in the program | Constant expression in each file? |
| --- | --- | --- |
| ordinary `constexpr` definition | one per including translation unit | yes |
| `extern const` declaration | one shared definition | no, not from that declaration |
| `inline constexpr` definition | one shared inline entity | yes |

The ordinary `constexpr` form is not wrong when identity does not matter. For a small number used only as a value, private copies may be harmless, but the object count can become observable if later code takes addresses.

The `extern const` form remains useful when initialization belongs in one source file or is unavailable as a compile-time value. It costs an extra definition and cannot provide the initialized value to a constant expression in a different translation unit.

Shared identity matters when an object itself, rather than only its value, represents a program-wide fact. With an inline variable, every translation unit agrees on that identity as well as the stored value. A debugger, address comparison, or later API that refers to the object therefore sees one entity instead of several same-valued copies.

Constant-expression availability matters for a different reason. The compiler must see a suitable initialized declaration while translating the expression; it cannot wait for the linker to discover a value in another source file. Keeping the initializer in the inline `constexpr` header satisfies that compile-time need directly.

For constants known while compiling, this book defaults to the third row. Inline variables have been available since C++17, and the book's C++20 baseline includes them.

## A constants header

The syntax places both specifiers before the type:

```cpp
inline constexpr int g_deliveryFee{4};
```

Because this is a global constant, its name uses the `g_` prefix followed by camelCase. The constants also live in the lowercase namespace `pricing`, which keeps their ownership clear at each qualified use.

The checked project defines two constants in one guarded header. `main.cpp` reads the free-delivery threshold, while `invoice.cpp` uses the delivery fee.

```cpp title="constants.h"
{{#include ../../examples/ch07/10-inline-constants/constants.h}}
```

```cpp title="invoice.cpp"
{{#include ../../examples/ch07/10-inline-constants/invoice.cpp}}
```

```cpp title="main.cpp"
{{#include ../../examples/ch07/10-inline-constants/main.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/10-inline-constants.out}}
```

Both translation units receive the definitions from `constants.h`. The language's inline-variable rule makes each matching definition refer to the same `pricing::g_deliveryFee` and `pricing::g_freeDeliveryThreshold` entities.

The header guard and `inline` solve different duplication problems. The guard prevents repeated inclusion inside one translation unit; `inline` permits the matching definition across several translation units.

Including the header is part of the interface contract. A source file should not repeat the constants' declarations manually, because doing so can lose the initializer or drift away from the authoritative type and namespace. One header keeps every translated definition token-for-token consistent.

Keep the initializer identical by maintaining the definition in one header. Hand-copying definitions into source files risks violating the one-definition rule, even when the copied values appear equal during review.

> [!BEST-PRACTICE]
> Put compile-time program constants in a guarded header as `inline constexpr` variables inside a named namespace.

<details>
<summary>Check your understanding</summary>

**Question 1.** Which diagram gives each translation unit a private constant object?

<details>
<summary>Answer</summary>

The first diagram: an ordinary namespace-scope `constexpr` definition has internal linkage by default, so each including translation unit gets a separate object.

</details>

**Question 2.** Why does the `extern const` row say no for constant-expression use in each file?

<details>
<summary>Answer</summary>

The header declaration has no initializer, so another translation unit cannot obtain the constant value from that declaration while compiling.

</details>

</details>

## Summary

- An ordinary namespace-scope `constexpr` header definition creates an internally linked object per translation unit.
- An `extern const` header declaration can lead to one source-file definition.
- An `inline constexpr` header definition denotes one shared entity across translation units.
- Inline constants expose their initialized values for constant expressions in every including file.
- Header guards prevent duplicate inclusion within one translation unit; `inline` handles matching definitions across units.
- Global constants use the `g_` prefix and belong in a named namespace.

## Further reading

- [Linkage rules in the C++ working draft](https://eel.is/c++draft/basic.link)
- [The inline specifier in the C++ working draft](https://eel.is/c++draft/dcl.inline)
- [The constexpr specifier in the C++ working draft](https://eel.is/c++draft/dcl.constexpr)
