# 6.7 Relational operators and floating point comparisons

Programs often need to answer a yes-or-no question about two values: is this total larger, has a counter reached its target, or do two results agree? Comparisons provide those answers as `bool` values. Exact equality is straightforward for many integers, but a floating-point calculation may land on a nearby representable value instead of the mathematical result you had in mind.

## Nearby is not equal

A floating-point type stores one value from a finite set of representable values. On the supported systems used to check this book, the decimal source values `0.1`, `0.2`, and `0.3` are represented in binary floating point, and the rounded sum is adjacent to rather than equal to the stored value for `0.3`.

This layout places the two comparison operands beside the gap that separates them.

```mermaid
block-beta
    columns 3
    sum["stored<br/>0.1 + 0.2"]
    gap["tiny gap<br/>not equal"]
    target["stored<br/>0.3"]
```

The important feature is the gap: printing both values with a few decimal places can hide it, but `==` still compares the stored values.

The C++ standard makes the representation and accuracy of floating-point operations implementation-defined, while the book checks its promised output on the supported Windows, macOS, and Linux toolchains. The practical lesson is broader than this one sum: equality after floating-point arithmetic deserves a comparison rule chosen for the problem.

## Six comparisons, one result type

C++ supplies six familiar comparison operators:

| Operator | Question | Example |
| --- | --- | --- |
| `<` | less than? | `left < right` |
| `>` | greater than? | `left > right` |
| `<=` | less than or equal? | `left <= right` |
| `>=` | greater than or equal? | `left >= right` |
| `==` | equal? | `left == right` |
| `!=` | not equal? | `left != right` |

Each operator produces `true` or `false`, and its result type is `bool`. Do not confuse equality `==` with assignment `=`; the strict flags reject an assignment used as an `if` condition because it is a common mistake.

This program exercises all six operators, then compares floating-point values.

```cpp title="comparisons.cpp"
{{#include ../../examples/ch06/07-comparisons.cpp}}
```

```text title="Output"
{{#include ../../examples/ch06/07-comparisons.out}}
```

The last line also shows when exact floating-point comparison is reasonable. The small whole number 2 is represented exactly, so `2.0 == 2` is true after the usual arithmetic conversion. Values copied from the same source, sentinels deliberately chosen to be exactly representable, and calculations known to be exact can also use `==` deliberately.

When a variable is already a `bool`, write `if (ready)` rather than `if (ready == true)`. Both ask the same question, but the shorter form says directly that readiness is the condition.

## Comparing a difference

For approximate equality, start by measuring the distance between the values:

```cpp
std::abs(left - right)
```

An **absolute tolerance** accepts the values when that distance is no greater than a fixed amount. This works well when the problem has a natural unit and scale, such as a measurement acceptable within a millionth.

A **relative tolerance** scales the allowed distance with the values being compared. The example uses the larger absolute magnitude as its scale:

```cpp
double scale{std::max(std::abs(left), std::abs(right))};
return std::abs(left - right) <= scale * tolerance;
```

`std::abs` from `<cmath>` removes the sign from the difference. `std::max` from `<algorithm>` chooses the larger magnitude. Neither rule is universally correct; the tolerance must come from what the values mean, not from a number copied blindly into every program.

This checked program defines one function for each rule and prints three comparisons.

```cpp title="tolerance-table.cpp"
{{#include ../../examples/ch06/07-tolerance-table.cpp}}
```

The generated table shows where each fixed rule succeeds or fails.

{{#table ../../examples/ch06/07-tolerance-table.out header="Case | Absolute check | Relative check"}}

Notice that the absolute rule accepts the near-one pair but is far too tight at a scale near one billion. The relative rule adapts to the large values, yet it becomes extremely strict near zero because its scale also approaches zero.

Many real programs therefore combine a small absolute allowance near zero with a relative allowance elsewhere. The combined idea is to accept a difference no larger than the greater allowance:

```cpp
return difference <=
    std::max(absoluteTolerance, relativeTolerance * scale);
```

The right tolerances depend on the domain. Money stored as a whole number of the smallest currency unit may need exact integer comparison. A physical measurement may have an error bound supplied by an instrument. A simulation may need an analysis of how rounding error accumulates.

C++ cannot choose those meanings for you.

## Properties of a useful rule

The two functions compare the magnitude of `left - right`, so swapping the arguments does not change the answer. That symmetry is usually what “nearly equal” means: if the first value is close to the second, the second should be equally close to the first. Scaling by the larger magnitude also keeps the relative rule symmetric.

Both functions use `<=`, which includes a difference exactly on the tolerance boundary. Using `<` would exclude that boundary instead. Neither choice is automatic; it should agree with wording such as “within 0.5 units” or “less than 0.5 units” in the requirement.

A good comparison function also keeps its purpose in its name. `nearlyEqualAbsolute` tells a caller that the tolerance has the same unit as the values, while `nearlyEqualRelative` tells a caller that the tolerance is a proportion. A vague name such as `closeEnough` hides the most important design decision.

Machine epsilon is not a universal application tolerance. It describes the gap from 1.0 to the next representable value for a floating-point type, and representable gaps change with scale. Multiplying epsilon by an unexplained constant still does not say how much error the program's real-world task permits.

> [!WARNING]
> A tolerance is part of the program's requirements. Making it needlessly large can call meaningfully different values equal.

## Ordering still matters

The ordering operators compare floating-point values too, but an approximate equality rule changes how boundaries should be designed. If a value counts as “at the target” within a tolerance, decide explicitly whether values inside that band belong below, at, or above the target. Repeating unrelated `==`, `<`, and `>` tests can otherwise leave overlaps in the program's reasoning.

For ordinary integer ranges, direct ordering remains the clearest choice. Parentheses are helpful when a comparison sits inside a larger logical expression, which the next lesson introduces.

<details>
<summary>Check your understanding</summary>

**Question 1.** In the first layout, would printing both operands as `0.3` prove that `==` is true?

<details>
<summary>Answer</summary>

No. The layout shows a small gap between the stored values. Limited output precision can hide that gap without changing either stored value.

</details>

**Question 2.** Read the generated table. Why does the relative check accept `large-scale` while the absolute check rejects it?

<details>
<summary>Answer</summary>

The relative allowance grows with the magnitude of the values. The absolute allowance stays fixed at one millionth, which is much smaller than the difference between the large values.

</details>

**Question 3.** Should two counts stored as `int` use an approximate comparison merely because approximate functions are available?

<details>
<summary>Answer</summary>

No. Integer counts represent exact whole values, so `==` normally expresses the requirement directly.

</details>

</details>

## Summary

- `<`, `>`, `<=`, `>=`, `==`, and `!=` each produce a `bool` result.
- Floating-point calculations can produce nearby stored values that are not exactly equal.
- An absolute comparison measures a difference against one fixed tolerance.
- A relative comparison scales its tolerance with the magnitudes being compared.
- Relative checks need special thought near zero, and every tolerance should come from the problem.
- Exact comparison remains appropriate when exact stored values are the requirement.

## Further reading

- [Fundamental floating-point types in the C++ working draft](https://eel.is/c++draft/basic.fundamental)
- [Equality operators in the C++ working draft](https://eel.is/c++draft/expr.eq)
- [Relational operators in the C++ working draft](https://eel.is/c++draft/expr.rel)
- [`std::numeric_limits::epsilon` (cppreference)](https://en.cppreference.com/w/cpp/types/numeric_limits/epsilon)
- [`std::abs` for floating-point values (cppreference)](https://en.cppreference.com/w/cpp/numeric/math/fabs)
- [`std::max` (cppreference)](https://en.cppreference.com/w/cpp/algorithm/max)
