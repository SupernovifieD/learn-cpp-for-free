# 7.12 Scope, duration, and linkage summary

The same declaration can be described along three independent axes. Scope says where a name can be found, storage duration says how long its object's storage lasts, and linkage says whether declarations can name the same entity. Classifying each axis separately prevents one familiar keyword, such as `static`, from blurring several rules together.

## Ask three questions

Begin with the source-code question: where can this name be used after its declaration? Then ask the runtime question about storage, and finally ask whether another declaration can denote the same entity.

This decision path classifies linkage for the ordinary names introduced so far.

```mermaid
flowchart TD
    accTitle: A simplified linkage decision for names introduced in chapter 7
    accDescr: A block variable normally has no linkage. At namespace scope, static names and non-inline const names without extern have internal linkage, while the remaining ordinary names have external linkage.
    start{Block variable?} -->|yes| none[No linkage]
    start -->|no| staticName{Declared static?}
    staticName -->|yes| internal[Internal linkage]
    staticName -->|no| privateConst{Plain const?}
    privateConst -->|yes| internal
    privateConst -->|no| external[External linkage]
```

Notice that the path asks about the declaration's location and specifiers; it does not ask how long the object lives.

The chart is deliberately limited to the forms this chapter has introduced. Language-linkage declarations, modules, templates, class members, and other later features add rules without changing the three-question method.

## Scope: where is the name usable?

Scope belongs to a name and is determined from the source. It does not say whether storage exists or whether another file shares the entity.

| Scope introduced here | Begins | Ends |
| --- | --- | --- |
| block scope | at the declaration's locus | at the end of the block |
| parameter scope | at the parameter declaration | at the end of the function definition |
| namespace scope | at the declaration | at the end of the namespace region |

Nested scopes use unqualified lookup from the current region outward. An inner declaration can hide an outer spelling, which the book's `-Wshadow` flag rejects for variables.

## Storage duration: when does storage exist?

Storage duration belongs to storage for an object. Chapter 7 has used two duration categories.

| Storage duration | Common examples | Storage lasts until |
| --- | --- | --- |
| automatic | ordinary locals and parameters | the block or call finishes |
| static | globals and static locals | the program finishes |

A static local proves that scope and duration can point at different boundaries. Its name stays inside one block while its storage survives across calls.

Object lifetime and storage duration are closely related but not identical language concepts. For the scalar examples in this chapter, initialization begins useful object lifetime within the allocated storage, and leaving an automatic block ends that lifetime.

## Linkage: which declarations share identity?

Linkage belongs to a name. It tells the implementation whether declarations in different places can denote the same entity.

| Linkage | Common examples | Cross-file identity? |
| --- | --- | --- |
| none | ordinary local variables | no |
| internal | namespace `static`, non-inline const globals | private to one translation unit |
| external | functions, ordinary globals, external inline entities | yes |

No linkage does not mean “short lifetime”: a static local name has no linkage while its object lasts for the program. Internal linkage does not mean automatic storage: a file-private global has static storage duration.

## Classify one program

The review program contains four combinations. `automaticCount` and `persistentCount` share block scope and no linkage, yet their storage durations differ. `g_fileCode` and `g_sharedCode` both have namespace scope and static duration, yet their linkages differ.

```cpp title="review.cpp"
{{#include ../../examples/ch07/12-review.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/12-review.out}}
```

The repeated lines show duration at runtime: the automatic value restarts, while the static local remembers its increment. The final line cannot demonstrate linkage by itself, but the declarations classify it: `static` keeps `g_fileCode` internal, while the ordinary non-const global name `g_sharedCode` has external linkage.

This fact table places all three answers side by side for the program.

| Name | Scope and duration | Linkage |
| --- | --- | --- |
| `automaticCount` | block, automatic | none |
| `persistentCount` | block, static | none |
| `g_fileCode` | namespace, static | internal |
| `g_sharedCode` | namespace, static | external |

When reviewing an unfamiliar declaration, do not infer one column from another. Read its location, type qualifiers, and specifiers, then answer each question independently.

> [!KEY-INSIGHT]
> Scope is about visibility, duration is about storage over time, and linkage is about identity across declarations.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the linkage path for `static int g_fileCode{7};`. Where does it end?

<details>
<summary>Answer</summary>

It is not a block variable, and it is declared `static` at namespace scope, so the path ends at internal linkage.

</details>

**Question 2.** Classify `persistentCount` by scope, storage duration, and linkage.

<details>
<summary>Answer</summary>

It has block scope, static storage duration, and no linkage.

</details>

**Question 3.** Why does `g_sharedCode` have static storage duration even though its name has external linkage?

<details>
<summary>Answer</summary>

It belongs to namespace scope, so its storage lasts for the program. External linkage separately allows declarations in other translation units to denote the same entity.

</details>

</details>

## Summary

- Scope answers where source code can use a name.
- Storage duration answers how long an object's storage lasts.
- Linkage answers whether declarations can denote the same entity.
- Block scope can combine with automatic or static storage duration.
- Namespace-scope objects have static duration but may have internal or external linkage.
- Classify all three properties independently instead of inferring one from another.

## Further reading

- [Scope in the C++ working draft](https://eel.is/c++draft/basic.scope)
- [Storage duration in the C++ working draft](https://eel.is/c++draft/basic.stc)
- [Linkage in the C++ working draft](https://eel.is/c++draft/basic.link)
