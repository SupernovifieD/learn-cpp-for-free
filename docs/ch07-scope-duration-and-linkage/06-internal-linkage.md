# 7.6 Internal linkage

Two source files may need private helpers or state with the same short names. If those names described one program-wide entity, the definitions would collide at link time. Internal linkage instead makes each name private to its own translation unit.

## A boundary around one translation unit

**Linkage** decides whether declarations in different scopes or files can denote the same entity. A name with **internal linkage** can be shared by declarations within one translation unit, but a matching name in another translation unit denotes a different entity.

A translation unit is the source file after preprocessing, including the declarations brought in by its headers. The linker combines translated units, but internal names do not become cross-file identities.

This nested-box diagram gives each translation unit its own `g_fileCode` and `printCode`.

```mermaid
flowchart TD
    accTitle: Two translation units keep matching internal names separate
    accDescr: First.cpp contains private g_fileCode 11 and printCode. Second.cpp contains different private entities with the same names and value 22. Neither internal name crosses the file boundary.
    subgraph first["first.cpp unit"]
        firstCode[g_fileCode = 11]
        firstPrint[private printCode]
        firstCode --> firstPrint
    end
    subgraph second["second.cpp unit"]
        secondCode[g_fileCode = 22]
        secondPrint[private printCode]
        secondCode --> secondPrint
    end
```

Notice that there is no arrow between the boxes: identical spellings do not join these internal entities.

Internal linkage does not restrict where the name is visible inside its own translation unit; scope handles that. It also does not shorten the variable's lifetime; storage duration handles that. The `g_fileCode` names have namespace scope, static duration, and internal linkage at the same time.

That combination is useful for implementation details. Callers see a small externally reachable wrapper, while the helper names and state used to implement it remain unable to collide with private details in another source file.

## Giving namespace names internal linkage

At namespace scope, the `static` specifier gives a variable or function name internal linkage:

```cpp
static int g_fileCode{11};
static void printCode();
```

This meaning is separate from the block-scope `static` local introduced in lesson 7.11. At namespace scope the key idea is file privacy; a `static` variable also has static storage duration, as every namespace-scope variable does.

The compiler processes each translation unit separately. When it sees `static void printCode()` in `first.cpp`, it can bind calls in that unit to the private function without creating a program-wide linker name that `second.cpp` must share. The second unit performs the same independent work for its own function.

Some namespace-scope names have internal linkage without the keyword. A non-template, non-volatile `const` variable, including an ordinary `constexpr` variable, has internal linkage by default unless another rule such as `extern`, `inline`, or a prior declaration changes it.

This fact table summarizes the common cases introduced so far.

| Namespace-scope declaration | Default linkage | Meaning |
| --- | --- | --- |
| `static int g_count;` | internal | one file-private name |
| `static void helper();` | internal | one file-private function |
| `const int g_limit{3};` | internal | a constant object per unit |
| `constexpr int g_size{8};` | internal | a constant object per unit |

The defaults matter when a declaration is placed in a header: an internally linked constant definition included by two source files creates a separate object in each translation unit. Lesson 7.10 compares that result with one shared inline constant.

## Same names, different objects

The checked project defines `g_fileCode` and `printCode` in both source files. Each public wrapper calls the private helper in its own translation unit.

```cpp title="first.cpp"
{{#include ../../examples/ch07/06-internal/first.cpp}}
```

```cpp title="second.cpp"
{{#include ../../examples/ch07/06-internal/second.cpp}}
```

```cpp title="main.cpp"
{{#include ../../examples/ch07/06-internal/main.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/06-internal.out}}
```

The two lines prove that the names were not merged: one private variable holds 11 and the other holds 22. Only `printFirstCode` and `printSecondCode`, which have external linkage by default, connect the units to `main`.

File privacy is not access control or secrecy. A debugger can still inspect the object, and the program can reveal its value through a public function. Internal linkage is about entity identity during translation and linking, not about protecting sensitive data.

## Private functions should be used

Because an internally linked function cannot be called from another translation unit, leaving it unused means no part of the program can call it. Both supported compiler families warn about that mistake under the strict flags.

This example intentionally defines an unused static function, so `-Wunused-function` combined with `-Werror` rejects it:

```cpp title="unused-static.cpp"
{{#include ../../examples/ch07/06-unused-static.fail.cpp}}
```

The warning is a tool policy rather than an extra language rule. Remove a dead helper, or call it from the translation unit that owns it.

Lesson 7.14 introduces unnamed namespaces, the modern way to give a group of declarations file-private identity. Understanding `static` remains important because existing C++ code uses it widely and it still works for individual names.

<details>
<summary>Check your understanding</summary>

**Question 1.** In the nested boxes, does `first.cpp`'s `printCode` call the variable holding 11 or 22?

<details>
<summary>Answer</summary>

It uses the `g_fileCode` in the same translation unit, which holds 11.

</details>

**Question 2.** If the same `const int g_limit{3};` header definition appears in two source files, how many internally linked objects result?

<details>
<summary>Answer</summary>

There is one separate object in each translation unit, so two objects result.

</details>

</details>

## Summary

- Linkage asks whether declarations can denote the same entity.
- An internally linked name cannot denote the same entity as a matching name in another translation unit.
- Namespace-scope `static` variables and functions have internal linkage.
- Non-template `const` and ordinary `constexpr` namespace-scope variables have internal linkage by default.
- Matching internal names in two source files are separate and do not collide.
- The strict flags reject an unused file-private function.

## Further reading

- [Linkage rules in the C++ working draft](https://eel.is/c++draft/basic.link)
- [Storage-class specifiers in the C++ working draft](https://eel.is/c++draft/dcl.stc)
- [GCC warning options](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html)
