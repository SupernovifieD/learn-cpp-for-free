# 7.3 Local variables

A variable declared inside a function feels temporary, but “temporary” hides two separate rules. The compiler decides where its name may be used, while the running program creates and destroys its object. Keeping those questions separate makes later combinations, such as a local name with a program-long object, much easier to understand.

## Where a name can be found

**Scope** answers a compile-time question: where can this name be used to find its declaration? A local variable normally has block scope from its declaration through the end of the block, and a function parameter is available throughout the function definition.

This nested-box diagram maps the names in `printAdjustedTotal`.

```mermaid
flowchart TD
    accTitle: Parameter and local names in a function region
    accDescr: The printAdjustedTotal function contains the startingTotal parameter. The function body contains adjustment and localTotal, and all three are visible at the output statement after their declarations.
    subgraph functionRegion["function definition"]
        parameter[startingTotal]
        subgraph body["function body"]
            adjustment[adjustment]
            total[localTotal]
            output[output statement]
        end
    end
    parameter --> output
    adjustment --> output
    total --> output
```

Notice that every arrow ends inside the function; none of these names can be used from `main`.

Declare a local close to its first use and in the smallest block that needs it. A smaller region leaves fewer statements in which the name can be changed or confused with another idea.

Parameters are local names too. Their parameter scope covers the function definition, and the pass-by-value parameters used so far name objects initialized for that call. They differ in syntax from variables declared in the body, but both stay confined to the function.

## When an object exists

**Storage duration** answers a runtime question: how long does the object's storage last? An ordinary block variable and a function parameter have **automatic storage duration**. Their storage lasts until execution leaves the relevant block or finishes the function call.

The lifetime diagram follows the local object through two separate calls.

```mermaid
sequenceDiagram
    accTitle: An automatic local is created again for each call
    accDescr: Main calls printAdjustedTotal twice. Each call creates its own localTotal object and destroys that object before returning.
    participant Main
    participant Function
    participant localTotal
    Main->>+Function: first call
    Function->>+localTotal: create 7
    localTotal-->>-Function: destroy
    Function-->>-Main: return
    Main->>+Function: second call
    Function->>+localTotal: create 7 again
    localTotal-->>-Function: destroy
    Function-->>-Main: return
```

The two activation bars are separate, so the second call does not revive or reuse the first call's value as the same object.

An object's **lifetime** begins after its storage is obtained and its initialization completes. For these ordinary locals, it ends when execution leaves the block. The storage-duration category tells us why this create-and-destroy pattern repeats.

## A local starts fresh

The checked program uses a parameter and two local variables. Both calls pass the same starting value, and each call creates a new `adjustment` and `localTotal`.

```cpp title="local-variables.cpp"
{{#include ../../examples/ch07/03-local-variables.cpp}}
```

```text title="Output"
{{#include ../../examples/ch07/03-local-variables.out}}
```

Both lines print 7 because `localTotal` starts from the expression `startingTotal + adjustment` on each call. There is no stored local value left over after the first return.

Moving `adjustment` outside the function would not make this calculation faster in any useful way; it would broaden the name's reach and change the object's duration. Start with a local when only one function needs a value. Later lessons show the narrower cases in which shared or persistent state is intentional.

Initialization belongs near the beginning of a local object's lifetime. Defining the object only when its required inputs are available avoids a placeholder value that must be repaired later. It also lets a reader understand the object from one declaration rather than reconstructing several assignments.

Scope and duration line up for these variables, but they are not the same property. Scope belongs to a name and controls source-code lookup; duration belongs to storage and controls runtime existence. Lesson 7.11 will combine block scope with static duration to make that contrast concrete.

## Linkage is a third question

**Linkage** asks whether declarations in different places denote the same entity. Ordinary local variable and parameter names have no linkage, so another function or source file cannot redeclare one of these names to reach the same local object.

This fact table keeps all three answers visible without merging them.

| Question | Ordinary local | Parameter |
| --- | --- | --- |
| Where is the name usable? | its block after declaration | its function definition |
| How long does storage last? | until its block exits | until the call finishes |
| Shared by another file? | no linkage | no linkage |

Notice that the scope and duration entries describe different boundaries even when those boundaries end at nearly the same point in this example.

> [!KEY-INSIGHT]
> Scope is about source-code visibility; duration is about runtime existence; linkage is about identity across declarations.

<details>
<summary>Check your understanding</summary>

**Question 1.** In the nested-box diagram, which names can the output statement use?

<details>
<summary>Answer</summary>

It can use `startingTotal`, `adjustment`, and `localTotal`. All three declarations enclose the output statement and appear before it.

</details>

**Question 2.** In the lifetime diagram, does the second `localTotal` keep the first call's value because it has the same name?

<details>
<summary>Answer</summary>

No. Each call creates a new automatic object and destroys it before returning. Reusing the source-code name does not make the two objects identical.

</details>

**Question 3.** Which property explains why another source file cannot declare the same local object: scope, duration, or linkage?

<details>
<summary>Answer</summary>

Linkage. An ordinary local name has no linkage.

</details>

</details>

## Summary

- Scope says where a name can be used in source code.
- An ordinary local variable has block scope beginning at its declaration.
- Parameters are local to their function definition.
- Ordinary locals and parameters have automatic storage duration and are created for each call.
- Local and parameter names normally have no linkage.
- Scope, duration, and linkage answer independent questions.

## Further reading

- [General scope rules in the C++ working draft](https://eel.is/c++draft/basic.scope.scope)
- [Function parameter scope in the C++ working draft](https://eel.is/c++draft/basic.scope.param)
- [Automatic storage duration in the C++ working draft](https://eel.is/c++draft/basic.stc.auto)
- [Object lifetime in the C++ working draft](https://eel.is/c++draft/basic.life)
- [Linkage in the C++ working draft](https://eel.is/c++draft/basic.link)
