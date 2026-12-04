# 6.6 The conditional operator

Sometimes a calculation needs one value in one situation and a different value in another. An `if` statement can choose statements to run, but it does not itself produce a value that can initialize an object. The conditional operator fills that smaller role: it follows one of two paths and hands one chosen value to the surrounding expression.

## One condition, one result

The **conditional operator** first checks a condition. A true condition selects the second operand, a false condition selects the third, and only the selected operand is evaluated.

This path shows a delivery price chosen from membership status.

```mermaid
flowchart TD
    accTitle: A condition chooses one of two delivery prices
    accDescr: A member condition selects price 6 when true or price 8 when false, and the selected price becomes the result.
    condition{Is a member?} -->|true| member[Choose price 6]
    condition -->|false| regular[Choose price 8]
    member --> result[One price result]
    regular --> result
```

Notice that the two price paths meet at one result; an execution follows only one of them.

Write the operator with three operands:

```cpp
condition ? valueWhenTrue : valueWhenFalse
```

The condition is converted to `bool`. C++ evaluates it before the selected result operand, so an unselected function call or side effect does not happen. The two possible result operands must also have types that C++ can bring to a common result type.

An `if` statement and a conditional expression can represent the same decision, but they serve different surroundings.

This layout compares the jobs of the two forms.

```mermaid
block-beta
    columns 2
    statementChoice["if/else<br/>choose statements"]
    valueChoice["conditional operator<br/>choose one value"]
```

The left form controls what the program does, while the right form supplies a value where an expression belongs.

## Choosing an initializer

The following program makes two choices. `deliveryDays` is a constant expression because its condition and both possible values are constant expressions. `pricePerParcel` makes the same kind of choice from an ordinary variable while the program runs.

```cpp title="conditional.cpp"
{{#include ../../examples/ch06/06-conditional.cpp}}
```

```text title="Output"
{{#include ../../examples/ch06/06-conditional.out}}
```

The first initializer follows the true branch and produces 2. The second condition, `parcelCount > 2`, is also true and therefore produces 6, matching the names and values in the path diagram.

The operator is most readable when each branch is one short value-producing expression. If choosing a path requires several statements, use an `if` statement and a block instead.

> [!BEST-PRACTICE]
> Use the conditional operator for a small choice between values. Use `if` and `else` when the branches perform actions.

## The result types must fit

C++ does not postpone type checking until it knows the condition's value. Both possible result operands are part of the expression and must form one valid result type.

This example deliberately tries to choose between an `int` and a `std::string`. Those operands have no suitable common type, so the program does not build even though the condition is the constant `true`:

```cpp title="incompatible.cpp"
{{#include ../../examples/ch06/06-incompatible.fail.cpp}}
```

Arithmetic types can often be converted to a common type. That convenience can still lose information, so an explicit pair of operands with the same intended type is easier to review.

## Parentheses around output choices

The output operator `<<` binds more tightly than `?:`. Without parentheses, the compiler groups this statement as though the output operation were the condition:

```cpp
std::cout << isMember ? 6 : 8;
```

The strict warning flags reject that likely mistake because the selected integer value is then discarded. This checked failure preserves the exact spelling:

```cpp title="output-parentheses.cpp"
{{#include ../../examples/ch06/06-output-parentheses.fail.cpp}}
```

Put parentheses around the complete conditional expression when inserting its result into a stream:

```cpp
std::cout << (isMember ? 6 : 8);
```

Parentheses expose the same structure as the first diagram: make the choice first, then send its one result to `std::cout`.

Avoid nesting one conditional operator inside another. Although the operator groups from right to left, a reader has to reconstruct several overlapping paths. An `if`/`else if` chain gives those paths names and blocks.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the path diagram when `isMember` is false. Which value reaches the result?

<details>
<summary>Answer</summary>

The false path chooses price 8, so the complete conditional expression produces 8.

</details>

**Question 2.** Which form better fits a choice that must print two lines on either path: `?:` or `if`/`else`?

<details>
<summary>Answer</summary>

Use `if`/`else`. Each branch performs multiple statements instead of supplying one value.

</details>

**Question 3.** Why are parentheses needed in `std::cout << (ready ? "go" : "wait");`?

<details>
<summary>Answer</summary>

They make the conditional expression choose a string first. Without them, `<<` binds to `ready` before `?:`, so the chosen string is not sent to the stream.

</details>

</details>

## Summary

- The conditional operator checks one condition and produces one of two values.
- Only the selected result operand is evaluated.
- Its form is `condition ? valueWhenTrue : valueWhenFalse`.
- Both possible values must form a compatible result type.
- Use parentheses when a conditional expression is inserted into an output stream.
- Prefer `if`/`else` when either path needs several statements.

## Further reading

- [Conditional operator in the C++ working draft](https://eel.is/c++draft/expr.cond)
- [Conditional operator (cppreference)](https://en.cppreference.com/w/cpp/language/operator_other#Conditional_operator)
