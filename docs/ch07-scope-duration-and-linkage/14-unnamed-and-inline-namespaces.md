# 7.14 Unnamed and inline namespaces

Some declarations should be private to one translation unit, while another group should act as the current public version of a library. Unnamed namespaces create the private region; inline namespaces let a nested version behave as part of its enclosing namespace without erasing older explicit versions.

## One private namespace per translation unit

An **unnamed namespace** has no source-code name to qualify from another file. The implementation treats it as a uniquely named namespace for that translation unit, and names declared inside it have internal linkage.

The first nested-box diagram places one private region inside `first.cpp`.

```mermaid
flowchart TD
    accTitle: First.cpp owns one unnamed namespace region
    accDescr: First.cpp contains an unnamed namespace with localCode returning 11.
    subgraph first["first.cpp"]
        subgraph hiddenFirst["unnamed"]
            one[localCode 11]
        end
    end
```

The inner box belongs only to the surrounding `first.cpp` translation unit.

The second nested-box diagram gives `second.cpp` its own private region.

```mermaid
flowchart TD
    accTitle: Second.cpp owns a different unnamed namespace region
    accDescr: Second.cpp contains a separate unnamed namespace with a same-spelled localCode returning 22.
    subgraph second["second.cpp"]
        subgraph hiddenSecond["unnamed"]
            two[localCode 22]
        end
    end
```

Notice that the two diagrams never share a box: the identical `localCode` spellings denote different functions.

The syntax omits a namespace identifier:

```cpp
namespace
{
    // private declarations
}
```

Several unnamed namespace definitions in one translation unit extend the same hidden namespace. A definition in another translation unit receives a different unique identity, so its members do not collide at link time.

Lesson 7.6 used `static` on individual namespace-scope variables and functions. An unnamed namespace gives a whole group internal linkage and makes the boundary visible with braces, so it is the preferred style for new file-private declarations.

The region can hold a private helper beside the constants and other declarations that support it. Grouping those details states that they form one translation-unit implementation rather than part of the program's cross-file interface. External wrapper functions can expose only the operations that callers actually need.

The namespace remains a source-code boundary, not a security boundary. Its functions and objects still exist in the program, and a debugger may inspect them; other translation units merely cannot denote them through the same linked names.

## Same spelling, separate helpers

The checked project defines `localCode` in an unnamed namespace in both `first.cpp` and `second.cpp`. Each public wrapper reaches only the helper in its own translation unit.

```cpp title="first.cpp"
{{#include ../../examples/ch07/14-unnamed/first.cpp}}
```

```cpp title="second.cpp"
{{#include ../../examples/ch07/14-unnamed/second.cpp}}
```

```cpp title="main.cpp"
{{#include ../../examples/ch07/14-unnamed/main.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/14-unnamed.out}}
```

The two output values prove that each wrapper called a different helper. `main.cpp` cannot write a qualified name for either `localCode`; it can reach only the externally linked wrapper functions.

Header definitions should not normally use an unnamed namespace. Every including translation unit would receive its own private declarations, which is rarely the shared interface a header intends.

This outcome differs from the intentional `inline constexpr` header in lesson 7.10. That pattern creates one shared inline entity, while an unnamed namespace in a header deliberately creates separate internal entities. Choose the form by identity, not by whether both happen to link successfully.

## Choose a default namespace version

An **inline namespace** is named and nested, but its members can be used in most respects as though they belonged directly to the enclosing namespace. This makes one version the default while keeping other named versions reachable explicitly.

This namespace tree makes `v2` the inline branch and leaves `v1` as an explicit branch.

```mermaid
flowchart TD
    accTitle: An inline namespace supplies the default version
    accDescr: The audio namespace contains regular v1 and inline v2. An audio-qualified call finds the v2 member, while audio v1 qualification selects the older member.
    audio[audio] --> v2[inline v2]
    audio --> v1[regular v1]
    v2 --> current[default call]
    v1 --> old[explicit v1]
```

Notice that both versions remain in the tree; `inline` changes lookup convenience rather than deleting `v1`.

Write `inline` before the nested namespace definition:

```cpp
inline namespace v2
{
    // current interface
}
```

The checked program defines the same function name in `audio::v1` and inline `audio::v2`. An `audio::` call selects the current version, while full qualification reaches version 1.

```cpp title="inline-namespace.cpp"
{{#include ../../examples/ch07/14-inline.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/14-inline.out}}
```

`audio::adjustedLevel(5)` finds the member of inline `v2` and produces 7. `audio::v1::adjustedLevel(5)` deliberately selects the older rule and produces 6.

Version namespaces make compatibility choices visible at call sites. Code that accepts the current interface can use `audio::`, while code that must preserve an older rule can spell `audio::v1::` and document that dependency directly.

Changing which version is inline changes what the short enclosing qualification finds. Such a change should be treated as an interface decision and tested like any other behavior change, not as a cosmetic namespace edit.

Every definition that extends an inline namespace must continue to mark that namespace inline. Treat the choice of current version as part of the namespace's design, not as a switch to add or remove casually across files.

Inline namespaces do not make declarations inline functions or variables. The shared word changes namespace lookup here; the multiple-definition rules from lesson 7.9 still require their own `inline` specifier where appropriate.

> [!KEY-INSIGHT]
> An unnamed namespace hides a group within one translation unit; an inline namespace exposes a named group through its enclosing namespace.

<details>
<summary>Check your understanding</summary>

**Question 1.** In the nested boxes, can `first.cpp` qualify and call `second.cpp`'s `localCode`?

<details>
<summary>Answer</summary>

No. Each unnamed namespace has a unique translation-unit identity, and its members have internal linkage.

</details>

**Question 2.** Follow the namespace tree. Which function does `audio::adjustedLevel(5)` select, and how would you select the older version?

<details>
<summary>Answer</summary>

The unversioned qualified call selects `audio::v2::adjustedLevel`. Write `audio::v1::adjustedLevel(5)` to select version 1.

</details>

</details>

## Summary

- An unnamed namespace creates a uniquely identified namespace within one translation unit.
- Names inside an unnamed namespace have internal linkage.
- Repeating an unnamed namespace definition in the same translation unit extends the same hidden namespace.
- Inline namespace members are available through the enclosing namespace in most ordinary uses.
- A regular named version remains reachable through explicit qualification.
- Namespace `inline` affects lookup; it does not replace function or variable `inline` rules.

## Further reading

- [Unnamed namespaces in the C++ working draft](https://eel.is/c++draft/namespace.unnamed)
- [Inline namespace rules in the C++ working draft](https://eel.is/c++draft/namespace.def)
