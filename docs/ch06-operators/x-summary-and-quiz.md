# 6.x Chapter 6 summary and quiz

Operators are easier to reason about when you first draw their structure and paths. Precedence builds an expression tree, types determine its arithmetic, side effects change stored state, and comparisons feed choices or logical conditions. The pictures in this review reconnect those ideas before you solve the programming tasks.

This concept map shows the chapter's ideas flowing from grouping to decisions.

```mermaid
flowchart TD
    accTitle: Chapter 6 connects expression structure to decisions
    accDescr: Grouping shapes calculations. Calculations may change state or make comparisons, and comparisons lead to choices and combined conditions.
    grouping[Group expression] --> calculate[Calculate values]
    calculate --> state[Change state]
    calculate --> compare[Compare values]
    compare --> choose[Choose a value]
    compare --> combine[Combine conditions]
```

Notice that no later step can repair a wrongly understood tree; grouping remains the starting point.

## Chapter summary

- [Lesson 6.1](01-operator-precedence-and-associativity.md) showed that precedence and associativity group an expression before it is evaluated, while parentheses make the intended tree explicit.
- [Lesson 6.2](02-arithmetic-operators.md) connected operand types to arithmetic, especially integer division, floating-point division, unary signs, and compound assignment.
- [Lesson 6.3](03-remainder-and-exponentiation.md) followed the repeating pattern of `%`, introduced `std::pow`, and explained why `^` is not exponentiation.
- [Lesson 6.4](04-increment-decrement-operators-and-side-effects.md) separated the value produced by prefix or postfix operators from the side effect that changes the object.
- [Lesson 6.5](05-the-comma-operator.md) treated comma as a left-then-right path whose result comes from the right operand.
- [Lesson 6.6](06-the-conditional-operator.md) used `?:` for a small choice between two values and kept statement-sized work in `if`/`else`.
- [Lesson 6.7](07-relational-operators-and-floating-point-comparisons.md) produced `bool` results with six comparison operators and matched floating-point tolerances to scale.
- [Lesson 6.8](08-logical-operators.md) combined conditions with `!`, `&&`, and `||`, including the paths skipped by short-circuit evaluation.

## Quiz

Try each question before opening its answer. The first four ask you to read a visual; the last four ask you to build a complete program from the chapter's tools.

### Question 1: read an expression tree

This tree shows how one expression is grouped.

```mermaid
flowchart TD
    accTitle: An addition with a multiplication on its right
    accDescr: The expression root is addition. Its left operand is points, and its right operand multiplies bonus by multiplier.
    add[addition] --> points[points]
    add --> multiply[multiplication]
    multiply --> bonus[bonus]
    multiply --> multiplier[multiplier]
```

Notice that multiplication is a complete subtree on the right of addition. Which unparenthesized expression has this tree: `points + bonus * multiplier` or `(points + bonus) * multiplier`?

<details>
<summary>Answer</summary>

`points + bonus * multiplier` has this tree because multiplication binds more tightly than addition. The parenthesized alternative would put multiplication at the root and addition in its left subtree.

</details>

### Question 2: read a remainder chart

The checked program behind this chart prints remainders for both negative and positive left operands.

<details>
<summary>The program behind this chart</summary>

```cpp title="remainder-chart.cpp"
{{#include ../../examples/ch06/03-remainder-chart.cpp}}
```

</details>

The line chart shows each printed value of `n % 3`.

{{#chart line ../../examples/ch06/03-remainder-chart.out x="n" y="n % 3" caption="Remainders when integers are divided by 3"}}

Notice that negative inputs produce zero or a negative remainder. What are `-4 % 3` and `4 % 3`, and why do their signs differ?

<details>
<summary>Answer</summary>

`-4 % 3` is -1, while `4 % 3` is 1. A nonzero remainder has the sign of the left operand, so changing the dividend's sign changes this pair's remainder sign.

</details>

### Question 3: extend an increment trace

The checked program behind this table applies four prefix and postfix operations in order.

<details>
<summary>The program behind this table</summary>

```cpp title="increment-trace.cpp"
{{#include ../../examples/ch06/04-increment-trace.cpp}}
```

</details>

The generated table keeps the stored value separate from the expression value.

{{#table ../../examples/ch06/04-increment-trace.out header="Statement | x afterward | Expression value"}}

Notice that the final `x--` row leaves `x` at 5 after producing 6. If the next statement were `expressionValue = ++x;`, what two numbers would the next row contain?

<details>
<summary>Answer</summary>

The next row would contain 6 for `x` afterward and 6 for the expression value. Prefix increment changes 5 to 6 before producing its value.

</details>

### Question 4: read a truth table

The checked program behind this table prints the four possible input pairs.

<details>
<summary>The program behind this table</summary>

```cpp title="truth-table.cpp"
{{#include ../../examples/ch06/08-truth-table.cpp}}
```

</details>

The generated table compares AND and OR for the same inputs.

{{#table ../../examples/ch06/08-truth-table.out header="Inputs | AND result | OR result"}}

Notice that the `false,true` row gives different answers for AND and OR. What does `a != b` produce on that row, and which logical idea does it represent for two `bool` values?

<details>
<summary>Answer</summary>

It produces `true` because the operands differ. For two `bool` values, `!=` represents exclusive OR: exactly one operand is true.

</details>

### Question 5: choose a delivery price

Write a function `deliveryPrice` that receives a parcel count and membership status. The base price per parcel is 6 when there are more than two parcels and 8 otherwise; a member receives a discount of 2. Use conditional operators to choose both values, and print the price for four parcels from a member and one parcel from a guest.

<details>
<summary>Solution</summary>

```cpp title="delivery.cpp"
{{#include ../../examples/ch06/x-q5-delivery.cpp}}
```

```text title="Output"
{{#include ../../examples/ch06/x-q5-delivery.out}}
```

The function names the base price and discount separately, so neither conditional operator needs to be nested.

</details>

### Question 6: wrap a dial position

A dial has positions 0 through 11. Write `wrapPosition` so positive or negative movement from position 0 wraps into that range. First use `% 12`; if its result is negative, add 12 with a conditional operator. Demonstrate movements of 14 and -2.

<details>
<summary>Solution</summary>

```cpp title="wrap-position.cpp"
{{#include ../../examples/ch06/x-q6-wrap-position.cpp}}
```

```text title="Output"
{{#include ../../examples/ch06/x-q6-wrap-position.out}}
```

The first remainder is already in range. The second is -2, so the conditional path adds 12 and returns position 10.

</details>

### Question 7: combine floating-point tolerances

Write `nearlyEqual` with both an absolute and a relative tolerance. Compute the absolute difference, scale the relative allowance with the larger absolute operand, and accept the values when the difference is no greater than the larger allowance. Test a pair near zero, a pair near one billion, and a pair that should remain different.

<details>
<summary>Solution</summary>

```cpp title="nearly-equal.cpp"
{{#include ../../examples/ch06/x-q7-nearly-equal.cpp}}
```

```text title="Output"
{{#include ../../examples/ch06/x-q7-nearly-equal.out}}
```

The absolute allowance handles the near-zero pair, while the scaled allowance handles the large pair. The difference between 10.0 and 10.1 exceeds both allowances.

</details>

### Question 8: state an access rule

Write `mayOpen` for a door with this rule: a valid badge or accepted code supplies a credential, and the alarm must not be active. Parenthesize the OR choice before combining it with the alarm condition. Print three cases that exercise a badge, an accepted code with an alarm, and no credential.

<details>
<summary>Solution</summary>

```cpp title="access-rule.cpp"
{{#include ../../examples/ch06/x-q8-access-rule.cpp}}
```

```text title="Output"
{{#include ../../examples/ch06/x-q8-access-rule.out}}
```

The parentheses make the two credential paths one subtree. Logical AND then requires that subtree to be true while `!alarmActive` is also true.

</details>

## What comes next

Expressions answer what value to compute, but names raise three different questions: where can a name be used, how long does its object exist, and can another source file refer to the same entity? Chapter 7 separates those questions with nested scope boxes, lifetime diagrams, and multi-file examples.
