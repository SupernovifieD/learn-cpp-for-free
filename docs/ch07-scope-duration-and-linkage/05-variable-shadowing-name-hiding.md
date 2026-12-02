# 7.5 Variable shadowing (name hiding)

Nested regions let an inner declaration reuse a spelling that already exists outside. The compiler can resolve the spelling, but a reader must remember which declaration is currently hidden. This book turns that ambiguity into a build error before it can become a bug.

## One spelling, two declarations

**Variable shadowing**, also called **name hiding**, occurs when a declaration in an inner scope hides a declaration with the same name in an outer scope. Uses inside the inner region find the nearer declaration; uses after that region closes find the outer one again.

This nested-box diagram connects each use of `score` to the declaration it denotes.

```mermaid
flowchart TD
    accTitle: Inner and outer uses find different score declarations
    accDescr: The function block declares outer score and uses it. A nested block declares another score and its use points to that inner declaration. After the nested block, a use points to the outer declaration again.
    subgraph functionBlock["function block"]
        outerDecl[outer score]
        outerUse[first use]
        subgraph innerBlock["nested block"]
            innerDecl[inner score]
            innerUse[inner use]
        end
        laterUse[later use]
    end
    outerDecl --> outerUse
    innerDecl --> innerUse
    outerDecl --> laterUse
```

Notice that the inner use has no arrow to the outer declaration even though the outer object's lifetime continues.

Shadowing changes name lookup, not object lifetime. Both local objects may exist while execution is in the nested block, but only the inner one is found by the unqualified spelling `score` there.

The hiding begins at the inner declaration's point and ends with its scope. A use earlier in the inner block, before that declaration, can still find the outer name. Relying on that change halfway through one block is particularly difficult to review, which is another reason to use distinct names.

## Lookup stops at the nearer match

The compiler searches relevant scopes from the current region outward. Once lookup finds declarations of the requested name in the nearer scope, it does not keep searching for an outer variable with the same unqualified name.

This path shows the stopping point for a use inside the nested block.

```mermaid
flowchart TD
    accTitle: Name lookup stops when the inner score is found
    accDescr: A use of score checks the current block. Finding inner score ends the search, so the outer score is hidden.
    use[Use score] --> current{Current block?}
    current -->|match found| inner[Select inner score]
    current -->|no match| outer[Check outer block]
    inner --> stop[Stop lookup]
```

The outer route is followed only when the current block has no matching declaration.

The strict `-Wshadow` flag diagnoses shadowing, and `-Werror` turns that warning into a build failure. This intentionally failing example declares two local variables named `score`:

```cpp title="local-shadow.cpp"
{{#include ../../examples/ch07/05-local-shadow.fail.cpp}}
```

Without the book's error-on-warning policy the program would be valid C++, but each output statement would refer to a different object. Renaming the inner value to describe its distinct purpose fixes both the warning and the communication problem.

Removing braces is not a general repair. If two same-named locals end up in one scope, the declarations may become a redefinition error instead. The design fix is to decide what each value means and give each meaning its own name.

## Hiding a global

A local can also hide a global. The next checked failure declares a global `g_score`, then repeats that name for a local:

```cpp title="global-shadow.cpp"
{{#include ../../examples/ch07/05-global-shadow.fail.cpp}}
```

The leading scope resolution operator in `::g_score` reaches the global namespace explicitly. It can disambiguate a use, but it does not make the shadowing declaration acceptable under the book's flags; the local should have a different name.

The global prefix already signals that `g_score` belongs outside the function, so using it for a local contradicts the naming convention as well. A local such as `roundScore` or `bonusScore` should state why the second value exists.

Function parameters can hide outer names too, and namespace nesting can create similar lookup surprises. The simplest rule is consistent across all of them: do not introduce an inner declaration with the same name as a visible outer declaration.

Shadowing can be subtle during maintenance. A function may compile cleanly today, then a newly added global gives an existing local something to hide. Running the strict flags on every build catches that change at the line that introduced the overlap.

> [!BEST-PRACTICE]
> Treat every shadowing diagnostic as a naming problem. Rename the inner declaration instead of suppressing the warning.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the lookup path when the current block contains no declaration named `score`. What happens next?

<details>
<summary>Answer</summary>

Lookup follows the no-match path and checks the outer block.

</details>

**Question 2.** Does writing `::g_score` remove the shadowing warning caused by declaring a local `g_score`?

<details>
<summary>Answer</summary>

No. It selects the global at that use, but the local declaration still hides the global and violates `-Wshadow`.

</details>

</details>

## Summary

- Shadowing occurs when an inner declaration hides a same-named outer declaration.
- Unqualified lookup selects the nearer declaration and stops searching outward.
- Shadowing affects which name is found, not whether the hidden object still exists.
- `::name` explicitly selects a name from the global namespace.
- The book's `-Wshadow -Werror` flags reject local-on-local and local-on-global shadowing.
- Rename the inner value to describe its distinct purpose.

## Further reading

- [General scope rules in the C++ working draft](https://eel.is/c++draft/basic.scope.scope)
- [Point of declaration in the C++ working draft](https://eel.is/c++draft/basic.scope.pdecl)
- [GCC warning options](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html)
