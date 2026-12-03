# 7.13 Using declarations and using directives

Qualified names make ownership explicit, but repeatedly writing a long namespace path can obscure a small calculation. C++ offers two ways to shorten lookup: bring one selected name into a region, or make every name from a namespace eligible there. The second choice carries much more collision risk than the first.

## Make the imported surface visible

A **using-declaration** selects one name from a namespace. Within the declaration's scope, unqualified lookup may find that selected declaration without changing the declaration's original owner.

This region diagram follows only `addFee` from `pricing` into one function block.

```mermaid
flowchart TD
    accTitle: A using-declaration selects one namespace name
    accDescr: The pricing namespace contains addFee and addTax. A function block imports addFee alone, while addTax remains available only through qualification.
    subgraph source["pricing"]
        fee[addFee]
        tax[addTax]
    end
    subgraph block["function block"]
        imported[addFee visible]
    end
    fee --> imported
```

Notice that `addTax` has no arrow into the block; selecting one name does not open the whole namespace.

A **using-directive** instead makes names from a designated namespace usable for unqualified lookup after the directive. It does not create new declarations, but it expands the set of declarations that lookup may find.

That larger set can make a previously clear spelling ambiguous. The danger grows when two namespaces contain the same ordinary name.

This path shows two directives making `rate` impossible to choose without qualification.

```mermaid
flowchart TD
    accTitle: Two using-directives make an unqualified name ambiguous
    accDescr: East and west each contain a variable named rate. An unqualified use finds both declarations and ends in an ambiguity error.
    east[east rate] --> use[Use rate]
    west[west rate] --> use
    use --> error[Ambiguous]
```

Notice that lookup reaches two different entities; the compiler cannot guess which business meaning the caller intended.

## Start with qualification

The clearest default is a qualified name such as `pricing::addTax(20)`. It records the owner at the use and remains stable if another namespace later adds an `addTax` function.

When one function uses one namespace member repeatedly, a block-scoped using-declaration can shorten that name without widening every lookup:

```cpp
using pricing::addFee;
```

The checked program first uses a qualified function, then imports only `addFee` into `main`.

```cpp title="using-declaration.cpp"
{{#include ../../examples/ch07/13-using-declaration.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/13-using-declaration.out}}
```

The call `addFee(20)` still denotes `pricing::addFee`; the using-declaration gives lookup a shorter route to the same declaration. `pricing::addTax` remains qualified because it was not selected.

The using-declaration's effect is bounded by the block that contains it. Placing it inside `main` leaves other functions unchanged, which lets each function expose only the short names it actually needs.

The declaration does not copy, wrap, or rename the function. Calls through `addFee` and `pricing::addFee` reach the same declaration and therefore the same implementation. The shorter spelling changes lookup in the local region, not linkage or ownership.

That distinction matters during review. A reader can inspect the nearby using-declaration to recover the owner of the short name, while a broad directive may require searching every eligible namespace. Keeping the declaration close to its uses makes the shortened path straightforward to audit.

## A directive opens a larger door

The directive syntax names a namespace rather than one member:

```cpp
using namespace pricing;
```

After that point in the containing scope, names from `pricing` are eligible for unqualified lookup. Declarations added to that namespace later can also be found through the directive after they appear, so the lookup surface may grow without changing the directive line.

The intentionally failing example opens both `east` and `west`. Each contains a different variable named `rate`, so the final unqualified use follows the ambiguity picture exactly.

```cpp title="using-directive.cpp"
{{#include ../../examples/ch07/13-using-directive.fail.cpp}}
```

Writing `east::rate` or `west::rate` repairs the use by stating the intended owner. Removing one directive also compiles, but it may conceal the design choice rather than communicate it.

Function overloads have additional resolution rules, but a directive does not make collisions harmless. Begin with qualification and shorten only the names whose ownership remains obvious.

A directive can also change meaning as a namespace grows. Suppose an unqualified call finds one matching function today; adding a same-named candidate to another opened namespace may make tomorrow's build ambiguous without touching the call. Qualification prevents that distant change from expanding the candidate set.

This maintenance cost is why fewer characters do not automatically mean clearer code. The namespace prefix carries useful information, and removing it spends some of that information budget.

## Keep headers neutral

A header is copied into every translation unit that includes it. A using-declaration or using-directive at namespace scope in a header therefore changes name lookup for every includer after the header, including code the header author has never seen.

Never place either form at namespace scope in a header. A consumer should not acquire unqualified names merely by including an otherwise unrelated interface.

Inside a source file, keep a using-declaration in the narrowest block that benefits from it. Avoid using-directives in ordinary code, especially `using namespace std;`, because the Standard Library and the program can both add names over time.

Namespace-scope using forms in a `.cpp` file are less invasive than header forms, but they still affect every later declaration in that source file. A function block gives the reviewer a visible closing brace where the lookup change ends.

[Lesson 5.7](../ch05-constants-and-strings/07-introduction-to-std-string.md) used the accepted narrow exception `using namespace std::string_literals;` inside a function. That namespace contains literal suffixes rather than the whole library, and the block boundary prevents the directive from affecting other functions.

> [!BEST-PRACTICE]
> Prefer qualified names. If repetition harms readability, use a block-scoped using-declaration for one carefully chosen name.

<details>
<summary>Check your understanding</summary>

**Question 1.** In the first diagram, can the function call `addTax(20)` without `pricing::`?

<details>
<summary>Answer</summary>

No. The using-declaration selects only `addFee`, so `addTax` remains qualified.

</details>

**Question 2.** Follow the ambiguity path. What two qualified spellings would make the final use unambiguous?

<details>
<summary>Answer</summary>

`east::rate` selects the east variable, and `west::rate` selects the west variable.

</details>

**Question 3.** Why is a namespace-scope using-directive especially harmful in a header?

<details>
<summary>Answer</summary>

Every including translation unit receives its lookup effects, so the header can introduce collisions into code outside its control.

</details>

</details>

## Summary

- Qualified names show ownership explicitly and are the safest default.
- A using-declaration selects one name for lookup in its scope.
- A using-directive makes all eligible names from a namespace available to unqualified lookup.
- Directives can create ambiguities when namespaces contain matching names.
- Keep using-declarations block-scoped and never place namespace-scope using forms in headers.
- A small literal namespace inside a function is a deliberate narrow exception.

## Further reading

- [Using-declarations in the C++ working draft](https://eel.is/c++draft/namespace.udecl)
- [Using-directives in the C++ working draft](https://eel.is/c++draft/namespace.udir)
