# 6.8 Logical operators

One comparison often cannot express a complete decision. Admission may require a valid pass and an age check; a warning may appear when either of two limits is exceeded. Logical operators combine or reverse `bool` conditions, and two of them can stop before evaluating every operand once the answer is already known.

## Conditions are paths

Logical AND, written `&&`, needs both operands to be true. If its left operand is false, the complete result must be false, so C++ does not evaluate the right operand at all. This behavior is **short-circuit evaluation**.

This path follows `hasPass && ageAllowed` from left to right.

```mermaid
flowchart TD
    accTitle: Logical AND stops when the left condition is false
    accDescr: The hasPass condition is checked first. False produces false immediately, while true continues to ageAllowed and uses that result.
    pass{hasPass?} -->|false| falseResult[Result is false]
    pass -->|true| age{ageAllowed?}
    age -->|false| falseResult
    age -->|true| trueResult[Result is true]
```

Notice that the false arrow from `hasPass` bypasses `ageAllowed`; the second condition cannot change the answer on that path.

The three logical operators divide the jobs this way:

| Operator | Name | Result |
| --- | --- | --- |
| `!condition` | logical NOT | reverses the condition |
| `left && right` | logical AND | true only when both are true |
| `left || right` | logical OR | true when either is true |

Logical NOT produces `true` from a false operand and `false` from a true operand. Logical OR short-circuits in the opposite situation from AND: when its left operand is true, the result is already true, so the right operand is skipped.

## Reading the complete truth table

The four possible pairs of `bool` inputs fit in one table. This program prints both combined results for every pair without needing a loop.

```cpp title="truth-table.cpp"
{{#include ../../examples/ch06/08-truth-table.cpp}}
```

The generated table puts AND and OR beside the same inputs.

{{#table ../../examples/ch06/08-truth-table.out header="Inputs | AND result | OR result"}}

Notice that the AND column has only one `true` row, while the OR column has only one `false` row.

For two `bool` values, `left != right` acts as logical **exclusive OR**: it is true when exactly one operand is true. C++ has no separate logical-XOR token. The `&` and `|` tokens are bitwise operators rather than substitutes for `&&` and `||`; a later chapter will explain their different job.

## Seeing a skipped call

Short-circuiting matters when the right operand calls a function. The next program makes the function print whenever it is evaluated, so the missing messages are evidence of the skipped paths.

```cpp title="short-circuit.cpp"
{{#include ../../examples/ch06/08-short-circuit.cpp}}
```

```text title="Output"
{{#include ../../examples/ch06/08-short-circuit.out}}
```

The first expression begins with false, so AND skips its call. The second begins with true, so OR also skips its call. Only the third expression needs its right side, which accounts for the single `Right side checked` line.

Short-circuiting can also guard an operation that is valid only under a condition. For example, a division test can first establish that a divisor is not zero, then use it on the right of `&&`. Keep the dependency obvious: a reader should be able to see why the right operand is safe only after the left succeeds.

This ordering is a language guarantee, not an optimization that might disappear in another build. For `&&`, the left operand is evaluated before the right operand when the right is needed; `||` gives the same left-before-right guarantee. That makes a guard on the left dependable, although a named `bool` or a small function can be clearer when the condition grows.

> [!BEST-PRACTICE]
> Put a required safety check on the left of `&&`, and keep important side effects in separate statements instead of hiding them in a condition.

## Name the positive idea

Conditions become harder to follow when several negatives are combined. Compare `!isClosed && !isLocked` with `isOpen && isUnlocked`: the second form lets each name state the condition that must be true. The best vocabulary depends on the program, but positive names reduce the number of mental reversals.

A helper `bool` can also give a compound rule one readable name. For example, `mayEnter` can hold the result of a pass check and an age check, after which an `if` statement only needs to ask about `mayEnter`. This does not change the truth table; it records what that row means in the problem.

Do not compare a logical result to `true` or `false` merely to make it look like a sentence. `if (hasPass && ageAllowed)` already tests whether both conditions are true. To test the opposite, either use `!` around a well-named combined result or apply De Morgan's laws deliberately.

## Grouping mixed conditions

Logical NOT binds more tightly than logical AND, and AND binds more tightly than logical OR. Thus `a || b && c` groups as `a || (b && c)`. Even when the precedence rule gives the intended answer, parentheses make the decision tree visible.

The strict flags reject this mixed expression because its intended grouping is unclear:

```cpp title="mixed-logical.cpp"
{{#include ../../examples/ch06/08-mixed-logical.fail.cpp}}
```

A spelling such as `(hasPass && isStaff) || isOwner` exposes the two routes to a true result. If the business rule instead requires a pass and either role, write `hasPass && (isStaff || isOwner)`; the parentheses describe a different tree and possibly a different answer.

Logical NOT deserves the same care. This checked failure uses `!left == right` with integer operands:

```cpp title="logical-not.cpp"
{{#include ../../examples/ch06/08-logical-not.fail.cpp}}
```

Because `!` binds first, the expression means `(!left) == right`, not `!(left == right)`. The warning points to the missing parentheses. For `bool` operands, inequality already states the latter idea directly: `left != right`.

## Reversing a combined condition

**De Morgan's laws** show how a NOT operation moves through AND or OR. The operator changes as each operand is reversed.

This fact table pairs each negated expression with its equivalent form.

| Original | Equivalent | Plain meaning |
| --- | --- | --- |
| `!(a && b)` | `!a || !b` | at least one is false |
| `!(a || b)` | `!a && !b` | both are false |

Notice that reversing the operands without swapping AND and OR would describe the wrong rows of the truth table.

These laws are useful when a negative condition feels tangled. Choose the form that reads closest to the rule being implemented, and use names such as `hasAccess` rather than forcing readers to decode several adjacent `!` operators.

The equivalent forms produce the same `bool`, but their short-circuit paths are arranged differently. In `!(a && b)`, evaluation first follows the AND path and then reverses its result. In `!a || !b`, the OR expression can stop after discovering that `a` is false. Both skip `b` in that situation, which is another way to check the law against the earlier path diagram.

<details>
<summary>Check your understanding</summary>

**Question 1.** Follow the short-circuit diagram when `hasPass` is false. Is `ageAllowed` evaluated?

<details>
<summary>Answer</summary>

No. The false path reaches a false result immediately, so the right operand is skipped.

</details>

**Question 2.** Fill in the next row from the truth table: when `a` is true and `b` is false, what are `a && b` and `a || b`?

<details>
<summary>Answer</summary>

`a && b` is false because both operands are not true. `a || b` is true because at least one operand is true.

</details>

**Question 3.** Rewrite `!(doorOpen || windowOpen)` without placing `!` around a compound expression.

<details>
<summary>Answer</summary>

De Morgan's law gives `!doorOpen && !windowOpen`.

</details>

</details>

## Summary

- `!` reverses a condition, `&&` needs both conditions, and `||` needs at least one.
- `&&` skips its right operand after a false left operand.
- `||` skips its right operand after a true left operand.
- Parenthesize mixtures of AND and OR to expose the intended grouping.
- For `bool` operands, `!=` expresses exclusive OR.
- De Morgan's laws swap AND with OR while reversing both operands.

## Further reading

- [Logical AND in the C++ working draft](https://eel.is/c++draft/expr.log.and)
- [Logical OR in the C++ working draft](https://eel.is/c++draft/expr.log.or)
- [Logical negation in the C++ working draft](https://eel.is/c++draft/expr.unary.op)
