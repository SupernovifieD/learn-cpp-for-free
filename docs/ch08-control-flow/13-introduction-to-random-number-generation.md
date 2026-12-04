# 8.13 Introduction to random number generation

Games, simulations, and test generators often need values that are hard to predict from the outside. A computer still follows exact instructions, so useful “random” values usually come from a deterministic process with a changing memory. Understanding that process prevents two common mistakes: expecting magic unpredictability and accidentally restarting the same sequence.

## A machine with state

A **pseudo-random number generator** is a state machine. A seed chooses its starting state; each request transforms the state and produces an output. If two copies begin with the same seed and follow the same rules, they produce the same sequence.

This state diagram separates the remembered state from the value delivered to the caller.

```mermaid
stateDiagram-v2
    accTitle: A pseudo-random engine advances a deterministic state
    accDescr: A seed selects the starting state. Each request produces an output from the current state, advances to a next state, and waits for another request.
    [*] --> Seeded: choose seed
    Seeded --> Output: request value
    Output --> Next: advance state
    Next --> Output: request again
```

The return arrow is the essential feature: the next output depends on the state left by the preceding request, not on a new act of randomness.

The sequence must eventually revisit a state because an engine has only finitely many possible states. Once it returns to an earlier state, all later transitions repeat. The number of steps before that repetition is the engine's **period**; a longer period postpones a repeated cycle but does not make the process nondeterministic.

A real engine has a large state and a carefully designed transition. We can expose the same idea with a deliberately tiny engine whose complete rule fits on one line:

```cpp
next = (current * 3 + 1) % 7;
```

This is a teaching model, not an engine to use in an application. Its state can hold only the values 0 through 6, and the remainder operation makes the cycle straightforward to inspect.

<details>
<summary>The program behind this chart</summary>

```cpp title="tiny-engine.cpp"
{{#include ../../examples/ch08/13-tiny-engine.cpp}}
```

</details>

This chart follows the checked states produced from seed 1 for ten requests.

{{#chart line ../../examples/ch08/13-tiny-engine.out x="Step" y="State" caption="Tiny engine cycle"}}

Steps 1 and 7 both reach state 4, so the values after step 7 repeat the values after step 1. The visible cycle is `4, 6, 5, 2, 0, 1` and then 4 again.

The function receives the current state and returns the next one. `main` stores that returned value before printing it, so the variable is the engine's memory between calls. A production engine packages its state and transition together, but the same seed–state–output model still applies.

## Seeds choose sequences

A **seed** initializes an engine's state. It chooses where the engine begins; it does not change the transition rule. Reusing the same seed is therefore useful when a failure must be reproduced exactly.

The next program prints the first two states from two repeated seeds and one different seed:

```cpp title="seeds.cpp"
{{#include ../../examples/ch08/13-seeds.cpp}}
```

This generated table compares the starts of those three checked runs.

{{#table ../../examples/ch08/13-seeds.out header="Run | First | Second"}}

Runs 1 and 2 both use seed 1 and consequently begin `4, 6`. Run 3 uses seed 2 and begins `0, 1`; a different seed selects a different starting point, although a tiny state space means different seeds can eventually enter the same cycle.

Repeatability is not a defect. A simulation can record its seed so a surprising result can be replayed, and a test can use a fixed seed so its result does not change between machines. A program that wants a fresh-looking run instead obtains seed material from outside the engine and seeds it once at startup.

Repeatedly seeding an engine is different from repeatedly asking it for values. A request preserves the new state for the next request. Reconstructing or reseeding the engine discards that progress and can return the sequence to its beginning. Lesson 8.14 will show that mistake with a standard engine.

## What makes an engine useful

A useful engine is judged by more than a long list of outputs. Its values should be well spread for the intended statistical work, nearby outputs should not reveal simple patterns, its period should be comfortably longer than the run, and it should produce values quickly enough for the application.

The tiny engine fails those tests conspicuously. The line chart exposes its six-value cycle, and knowing one state makes the next state trivial to calculate. Its job is to make the mechanism visible, not to imitate a good generator.

A standard random-number facility separates two jobs. An **engine** advances state and supplies pseudo-random bits. A **distribution** maps those bits to values with a requested statistical shape, such as equally likely whole numbers from 1 through 6. Keeping those roles separate lets one reliable engine serve many ranges and shapes.

## Pseudo-random and nondeterministic input

Pseudo-random generation is deterministic once its seed is fixed. **Nondeterministic** input instead comes from a source whose result is not determined solely by the program's previous state, when the platform provides such a source. C++ exposes that possibility through `std::random_device`, which the next lesson uses as seed material.

The standard permits `std::random_device` to use a pseudo-random engine when nondeterministic sources are unavailable. A program should therefore not promise that it receives physical randomness merely because it uses that type. It should also not treat the small clock value or one engine output as a security system; security-grade randomness has threat and platform requirements beyond this chapter.

For ordinary games, demonstrations, and simulations, the practical model is simple: gather seed material once, initialize a suitable standard engine, and then let that engine keep advancing. For reproducible work, store the chosen seed instead. Both approaches respect the state machine shown at the start of the lesson.

<details>
<summary>Check your understanding</summary>

**Question 1.** In the line chart, step 10 ends at state 2. Which state appears at step 11, and where has that state appeared before?

<details>
<summary>Answer</summary>

The rule gives `(2 * 3 + 1) % 7`, which is state 0. State 0 previously appeared at step 5, so the sequence is revisiting the same cycle.

</details>

**Question 2.** Two tests use the same engine, seed, and number of requests. Should their sequences differ?

<details>
<summary>Answer</summary>

No. A pseudo-random engine is deterministic. Matching seeds and matching requests produce matching sequences.

</details>

**Question 3.** Why is a long period not enough by itself to make an engine suitable for every job?

<details>
<summary>Answer</summary>

A useful engine also needs appropriate statistical spread and speed, and it may need properties for a particular application. A long sequence can still contain obvious or harmful patterns.

</details>

</details>

## Summary

- A pseudo-random engine stores state and changes it deterministically for every request.
- A seed chooses the starting state, so the same seed reproduces the same sequence.
- A finite engine eventually repeats; its period measures the distance before repetition.
- Engines produce changing bits, while distributions map those bits into useful ranges or shapes.
- Seed a stateful engine once and keep using it unless deliberate reproducibility requires a fresh start.
- `std::random_device` may supply nondeterministic seed material, but the standard permits a deterministic fallback.

## Further reading

- [Random number engine requirements in the C++ working draft](https://eel.is/c++draft/rand.req.eng)
- [`random_device` requirements in the C++ working draft](https://eel.is/c++draft/rand.device)
