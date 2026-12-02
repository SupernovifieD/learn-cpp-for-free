# 7.2 User-defined namespaces and the scope resolution operator

Large programs and libraries inevitably want some of the same short names. If every function lived in one undivided global region, adding a library could make an unrelated declaration collide with yours. A namespace gives a group of declarations an owner, so the complete names remain distinct.

## A named place for names

A **namespace** is a named region that can contain declarations. The standard library uses `std`; this book names its own namespaces with one lowercase word, such as `pricing` or `geometry`.

This tree places two user-defined regions beside `std` and nests a regional pricing area.

```mermaid
flowchart TD
    accTitle: Namespaces nested under the global namespace
    accDescr: The global namespace contains std, pricing, and geometry. Pricing contains a nested regional namespace.
    global[global namespace] --> standard[std]
    global --> pricing[pricing]
    global --> geometry[geometry]
    pricing --> regional[regional]
```

Notice that `pricing::regional` has a complete path of owners; a function there can coexist with a function that has the same short name in `geometry`.

Define a namespace by placing declarations between its braces:

```cpp
namespace pricing
{
    int basePrice();
}
```

The braces of a namespace do not make a runtime block. They organize declarations, and the same named namespace can be **reopened** later or in another file. All matching definitions extend the one namespace.

A namespace definition must appear at namespace scope rather than inside a function. Its declarations can include functions that are later called from any suitable function, but running a namespace definition is not a step in the program. This is why the namespace tree describes ownership, not execution order.

Reopening is especially useful for separating an interface from its implementation. A header can open `pricing` for declarations, and a source file can open `pricing` again for definitions. The namespace name and the function signature connect the pieces; physical proximity is not required.

## Selecting a name with `::`

The **scope resolution operator** `::` joins a region to a member name. `pricing::basePrice` selects `basePrice` from `pricing`, while `pricing::regional::addTax` follows two namespace levels.

When `::` has no name on its left, it starts from the global namespace. For example, `::printHeading()` asks for the global function even if a nearer region later gains another `printHeading`.

Unqualified lookup for the examples in this lesson can be pictured as an outward search. C++'s complete lookup rules cover more cases, but this path is the useful model for an ordinary name inside nested blocks and namespaces.

This path checks the nearest region first and stops when it finds a matching declaration.

```mermaid
flowchart TD
    accTitle: Simplified outward lookup for an unqualified name
    accDescr: Lookup begins in the current block, then checks enclosing blocks, the function region, enclosing namespaces, and finally the global namespace, stopping at the first matching region.
    current[Current block] --> outer[Enclosing blocks]
    outer --> function[Function region]
    function --> namespace[Enclosing namespace]
    namespace --> global[Global namespace]
```

Notice that the search does not gather every declaration with that spelling. Finding a name in a nearer relevant scope can hide one farther out, which lesson 7.5 examines directly.

## Nested namespaces and aliases

C++17 added a compact spelling for nested namespace definitions:

```cpp
namespace pricing::regional
{
    int addTax(int price);
}
```

It has the same nesting effect as opening `pricing` and then opening `regional` inside it. Use the spelling that keeps the ownership easiest to see.

A **namespace alias** gives a shorter local name to an existing namespace:

```cpp
namespace costs = pricing;
```

The alias does not create or copy a namespace. `costs::basePrice()` and `pricing::basePrice()` select the same function. A short alias is useful near code that repeatedly names a long nested namespace, but an unexplained abbreviation can make ownership less obvious.

An alias can also isolate a long external name at one point in a function. If the original namespace changes, updating the alias may be easier than editing every qualified call. Keep aliases local when their abbreviation only makes sense in one small region.

## Designing a namespace boundary

Put declarations together because they share a purpose, not merely because they happen to be in the same project. `pricing` is meaningful because its functions answer questions about prices; a namespace called `helpers` says little about what its members own.

A namespace name becomes part of the reader-facing name of each member. `geometry::area` supplies context that `area` alone lacks, while `geometry::calculateGeometryArea` repeats the same idea twice. Prefer a concise member name whose qualification completes its meaning.

The global namespace still exists around every user-defined namespace. Small programs often place `main` and a few program-specific functions there, but reusable code benefits from an explicit owner. Leading `::` should be rare; it is most useful when you deliberately need to distinguish a global declaration from a nearer name.

## One namespace across files

The project below declares its pricing functions in a header, defines them in a source file, and calls them from `main.cpp`. The `pricing` namespace is opened in the header and reopened for one definition; the nested C++17 spelling defines the other.

{{#tabs}}

{{#tab Windows}}

```powershell
cl /std:c++20 /EHsc /W4 /WX main.cpp pricing.cpp
.\main.exe
```

{{#endtab}}

{{#tab macOS}}

```bash
clang++ -std=c++20 -Wall -Wextra -Wpedantic -Werror main.cpp pricing.cpp -o namespaces
./namespaces
```

{{#endtab}}

{{#tab Linux}}

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -Werror main.cpp pricing.cpp -o namespaces
./namespaces
```

{{#endtab}}

{{#endtabs}}

```cpp title="pricing.h"
{{#include ../../examples/ch07/02-namespaces/pricing.h}}
```

```cpp title="pricing.cpp"
{{#include ../../examples/ch07/02-namespaces/pricing.cpp}}
```

```cpp title="main.cpp"
{{#include ../../examples/ch07/02-namespaces/main.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/02-namespaces.out}}
```

`main` creates the alias `costs`, calls the global function with leading `::`, and follows the nested path for `addTax`. The project therefore exercises every edge shown in the namespace tree without placing unrelated names into one region.

Namespaces are not a substitute for small interfaces. Put related declarations together, and prefer a qualified name when it tells the reader where an operation comes from.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the namespace tree to write the qualified name of `regional`'s `addTax` function.

<details>
<summary>Answer</summary>

The path is `pricing::regional::addTax`.

</details>

**Question 2.** Does `namespace costs = pricing;` make a second copy of the functions in `pricing`?

<details>
<summary>Answer</summary>

No. It introduces another name for the existing namespace, so both qualifications select the same declarations.

</details>

</details>

## Summary

- A namespace keeps related declarations together and separates their complete names from collisions.
- `region::name` selects a name from a namespace; leading `::` starts at the global namespace.
- Reopening a namespace extends the existing region rather than creating another one.
- `namespace outer::inner` is the C++17 spelling for a nested namespace definition.
- A namespace alias provides another name for an existing namespace.
- Headers and source files can contribute declarations and definitions to the same namespace.

## Further reading

- [Namespace definitions in the C++ working draft](https://eel.is/c++draft/namespace.def)
- [Namespace aliases in the C++ working draft](https://eel.is/c++draft/namespace.alias)
- [Qualified name lookup (cppreference)](https://en.cppreference.com/w/cpp/language/qualified_lookup)
