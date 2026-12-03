# 8.14 Generating random numbers using Mersenne Twister

The tiny engine made state visible, but its short, obvious cycle is unsuitable for real work. C++ supplies thoroughly specified engines and reusable distributions so a program can ask for a useful range without inventing random-number mathematics. The important design is a pipeline: seed once, advance the engine for every request, and let a distribution shape each result.

## Four separate jobs

Seed material, an engine, and a distribution answer different questions. Seed material selects a beginning; the engine supplies a deterministic stream; the distribution maps that stream into the values the program actually wants.

This path traces one requested die value through those jobs.

```mermaid
flowchart TD
    accTitle: A random value passes from seed through engine and distribution
    accDescr: Seed material initializes an engine once. Each request advances the engine, whose bits pass through a distribution to produce a value in the requested range.
    seed[Seed material] --> engine[Stateful engine]
    engine --> distribution[Die distribution]
    distribution --> value[Value 1 through 6]
```

Only the first arrow belongs to initialization. Later rolls revisit the engine and distribution without returning to the seed, which preserves the evolving state instead of restarting the sequence.

C++'s `std::mt19937` is a standard specialization of the Mersenne Twister engine. Its specified parameters give it a period of `2^19937 - 1`, and the type's name reflects that exponent. Given the same state and request sequence, conforming implementations must produce the same engine values.

The default-constructed engine has a specified default seed. The C++ standard even requires its 10,000th generated value to be 4,123,659,995, giving implementations a concrete result to match.

This checked program discards the first 9,999 values and prints the next one:

```cpp title="fixed-engine.cpp"
{{#include ../../examples/ch08/14-fixed-engine.cpp}}
```

```text title="Output"
{{#include ../../examples/ch08/14-fixed-engine.out}}
```

`discard(9'999)` advances the state exactly as if the program had requested and ignored that many values. The following function call requests value 10,000. The checked output is portable because it is an engine result required by the standard, not an implementation's choice of distribution algorithm.

The default sequence is valuable for tests but predictable to anyone who knows the specification. A program seeking a different run should provide seed material rather than relying on default construction.

## Map engine output into a range

An engine's raw result spans the engine's own unsigned range. Taking `% 6` looks tempting, but a remainder can favor some results when the engine's range does not divide evenly into six parts. A standard distribution performs the mapping intended for that statistical shape.

An inclusive, uniform integer distribution for a die is declared like this:

```cpp
std::uniform_int_distribution die{1, 6};
```

The missing angle brackets are deliberate. Since C++17, **class template argument deduction** can infer the distribution's integer type from the two `int` arguments, so this declaration creates the same kind of distribution that an explicit `std::uniform_int_distribution<int>` would name.

Calling `die(engine)` advances the engine as needed and returns an integer from 1 through 6, inclusive. For this distribution, every value in the requested range has constant discrete probability. The distribution owns the mapping rule; the engine remains responsible only for its stream of pseudo-random bits.

The standard specifies the distribution's result range and probabilities but not one exact bit-to-result algorithm. Consequently, the same standard engine and seed can produce a different sequence of die results with libstdc++, libc++, and Microsoft's standard library. That is why the book checks the raw Mersenne Twister value exactly but checks each varying die result against a specific range pattern.

## Do not restart the engine per request

Seeding determines the start of a sequence. If a function constructs the same engine from the same seed every time, every call asks for the first mapped value again.

The following checked program makes that mistake deliberately:

```cpp title="reseed.cpp"
{{#include ../../examples/ch08/14-reseed.cpp}}
```

This table compares each returned value with the first call without depending on which library mapping produced it.

{{#table ../../examples/ch08/14-reseed.out header="Call | Matches first"}}

All three rows are `true` because each call recreates state 42 and makes exactly one distribution request. Moving the engine outside that function would let the second request continue from the state left by the first.

An engine should usually be initialized once for the stream it represents. A distribution is inexpensive to construct for a requested range, but reconstructing it is not a request to restart the engine. The shared-header design in lesson 8.15 keeps one engine alive while allowing each call to choose its own integer bounds.

## Gather seed material once

For a run that should vary, seed material can combine more than one changing input. `std::random_device` exposes nondeterministic values when the implementation has such a source, but it is permitted to use a pseudo-random engine when a nondeterministic source is unavailable. `std::chrono::steady_clock` supplies a clock that never decreases while the program runs, making closely started runs less likely to present the same clock count.

Neither source is a universal security promise. Clock counts are guessable, and `random_device` quality depends on the implementation. Here they are ordinary seed material for a book example whose goal is varied output.

`std::seed_seq` accepts several integer values and generates seed data that reflects the supplied bits. Passing that sequence to `std::mt19937` initializes more of the engine's state than converting everything to one small integer would. The program below creates one seed sequence from two device readings and one clock reading, then constructs one engine.

<details>
<summary>The program behind this chart</summary>

```cpp title="die-counts.cpp"
{{#include ../../examples/ch08/14-die-counts.cpp}}
```

</details>

One actual run produced this console view; future valid runs need not repeat it.

```text title="Output (example)"
{{#include ../../examples/ch08/14-die-counts.example}}
```

This chart turns the same checked example run into die-face frequencies for 600 rolls.

{{#chart bar ../../examples/ch08/14-die-counts.example x="Face" y="Rolls" caption="Die frequencies"}}

Every bar is near 100, the expected long-run average of 600 divided among six equally likely faces, but no rule requires a finite run to have six equal counts. The program's `.match` companion accepts only six labeled rows and a count from 0 through 600 on each row; it does not pretend the varying counts are fixed output.

The bar heights also account for the whole run: their checked counts add to 600. That invariant is stronger than expecting any individual bar to equal 100. If the total were smaller, the picture would reveal a missing `switch` route even if every displayed count were otherwise plausible.

The six counters avoid arrays, which arrive in a later chapter. A `switch` sends each result to the matching counter, and the loop makes exactly 600 distribution requests from the one engine. The chart's values come from the captured run, not from numbers typed into the lesson.

Random results do not prove fairness by looking pleasantly even. A small sample can be lopsided by chance, while a flawed generator can look balanced in one picture. The chart demonstrates the mapping and the varying-output workflow; serious statistical validation needs purpose-built tests and substantially more evidence.

## Choose reproducibility deliberately

Use a recorded integer seed when another person must be able to replay the same simulation. Use appropriate changing seed material when each ordinary run should explore a different sequence. In both cases, keep the resulting engine and draw many values from it.

Separating the two policies makes debugging easier. The distribution describes what values mean to the program, such as a die face. The seed describes whether the run should repeat. The engine is the persistent bridge between them.

<details>
<summary>Check your understanding</summary>

**Question 1.** In the first path, which arrow should be followed only during initialization rather than for every die roll?

<details>
<summary>Answer</summary>

The arrow from seed material to the engine. Later rolls keep advancing the initialized engine and pass its output through the distribution.

</details>

**Question 2.** Why does the fixed engine program have portable exact output while the die-count chart uses one example run?

<details>
<summary>Answer</summary>

The standard fixes `std::mt19937` engine results, including the shown 10,000th value. It does not fix the exact algorithm a uniform integer distribution uses to map engine bits, and the seed material also varies.

</details>

**Question 3.** Which part should change if a program wants values from 20 through 30 while preserving the current pseudo-random stream?

<details>
<summary>Answer</summary>

Change or construct the distribution with bounds 20 and 30. Keep using the same engine so its state continues rather than restarting.

</details>

</details>

## Summary

- `std::mt19937` is a standardized, stateful engine whose sequence is reproducible from the same seed.
- `std::uniform_int_distribution` maps engine output uniformly into an inclusive integer range.
- Class template argument deduction lets `std::uniform_int_distribution die{1, 6};` omit explicit angle brackets.
- Distribution algorithms can differ between standard libraries even when the underlying engine sequence matches.
- Initialize an engine once; repeatedly constructing it from the same seed repeatedly starts the same sequence.
- Use deliberate fixed seeds for reproducibility or suitable changing seed material for varied ordinary runs.

## Further reading

- [`mt19937` parameters and required result in the C++ working draft](https://eel.is/c++draft/rand.predef)
- [Uniform integer distribution requirements in the C++ working draft](https://eel.is/c++draft/rand.dist.uni.int)
- [Seed sequence requirements in the C++ working draft](https://eel.is/c++draft/rand.req.seedseq)
- [`steady_clock` requirements in the C++ working draft](https://eel.is/c++draft/time.clock.steady)
- [Microsoft STL discussion of implementation-defined distribution algorithms](https://github.com/microsoft/STL/issues/3541)
