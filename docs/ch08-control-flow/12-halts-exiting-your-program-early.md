# 8.12 Halts (exiting your program early)

Returning, breaking, and continuing all transfer control to another part of the running program. Some conditions instead mean the process itself must end: startup failed, a required resource is unavailable, or continuing would risk damage. A **halt** transfers control back to the host environment rather than to another C++ statement.

## Normal and abnormal endings

Normal termination performs specified cleanup. Returning from `main` first leaves its scopes normally, then invokes the normal termination machinery, including static-duration cleanup and functions registered for the end of the run.

This call sequence shows the normal route taken when `main` returns.

```mermaid
sequenceDiagram
    accTitle: Returning from main performs local and termination cleanup
    accDescr: Main destroys its automatic local objects, normal termination performs static cleanup and registered handlers, and the host receives an exit status.
    participant Main
    participant Term
    Main->>Main: locals end
    Main->>+Term: normal end
    Term->>Term: statics end
    Term->>Term: handlers run
    Term->>-Term: status sent
```

`Term` labels the runtime's termination machinery. The first cleanup step belongs to returning from `main`; a direct `std::exit` call enters the Term lifeline immediately and therefore does not destroy automatic local objects whose scopes it bypasses.

Abnormal termination deliberately omits those cleanup routes.

This shorter sequence shows what is missing after `std::abort`.

```mermaid
sequenceDiagram
    accTitle: Abort stops without destructors or registered handlers
    accDescr: Running code calls abort, which transfers abnormal termination directly to the host without the cleanup calls on the normal route.
    participant Code
    participant Term
    Code->>+Term: abort
    Term->>-Term: stop
```

There is no arrow to a destructor or registered handler. That missing work is why abort is reserved for a state in which normal continuation and normal cleanup cannot be trusted.

The standard paths differ in three practical ways.

| Halt path | Cleanup performed | Status reported |
|---|---|---|
| Return from `main` | Automatic scope exit, then normal termination cleanup | Returned value, or success at the end |
| `std::exit(status)` | Static/thread cleanup and `atexit`; active automatic locals are skipped | Supplied status |
| `std::abort()` | No destructors and no `atexit` handlers | Abnormal termination |

The table separates “normal” from “successful.” `std::exit(3)` is normal termination because it performs the normal cleanup sequence, even though status 3 reports failure to the host.

An exit status is metadata delivered to the process that launched the program; it is not text printed to the terminal. Scripts use it to choose their next path even when a program prints nothing. By convention, zero means success and a nonzero status reports some kind of failure.

## Exit with a status

`std::exit` is declared in `<cstdlib>` and does not return:

```cpp
std::exit(status);
```

It destroys static- and current-thread-duration objects, calls registered `atexit` functions, deals with C streams, and returns a status to the host environment. It does not unwind the active function calls, so automatic local objects in those active scopes are not destroyed as a result of the call.

The checked program registers two cleanup functions, then exits with status 3:

```cpp title="exit.cpp"
{{#include ../../examples/ch08/12-exit.cpp}}
```

```text title="Output"
{{#include ../../examples/ch08/12-exit.out}}
```

The program ends with exit status 3. The `.status` companion makes both the normal and sanitizer checks require that exact status instead of the usual zero.

For a portable success-or-failure category, `<cstdlib>` also provides `EXIT_SUCCESS` and `EXIT_FAILURE`, introduced in lesson 2.2. The C++ standard gives those values their success meanings but leaves other status mappings to the implementation. This example deliberately requests 3 so the book's checker can prove the concrete behavior on its supported test hosts.

On a bash or zsh terminal, `$?` holds the most recent command's status:

```text title="Terminal (bash or zsh)"
$ ./exit
Before exit
Close log
Close report
$ echo $?
3
```

PowerShell stores a native program's status in `$LASTEXITCODE`:

```text title="Terminal (PowerShell)"
PS> .\exit.exe
Before exit
Close log
Close report
PS> echo $LASTEXITCODE
3
```

Run the status command immediately after the program. Starting another command first replaces the stored status with that command's result.

## Register end-of-run work

`std::atexit` accepts a function that takes no arguments and returns nothing. Registration returns zero on success and a nonzero value on failure, so the example checks both calls before relying on them.

Handlers registered in a known sequence run in reverse registration order during normal termination. `closeReport` is registered first and `closeLog` second, which explains why the output closes the log before the report. A function is called once for every successful registration.

An `atexit` handler cannot receive a local object as an argument. More importantly, a direct exit has already abandoned automatic locals, so cleanup that depends on them is the wrong design. Prefer ordinary scope exit and reserve a handler for process-wide work that remains valid during termination.

Calling `std::exit` deep inside a helper also hides a control edge from every caller. A caller expecting a returned error value instead loses the chance to finish its own work. When recovery remains possible, return a failure result through the call chain and let the outermost policy decide whether the process should end.

Returning from `main` is usually the clearest end because it preserves both layers: automatic locals leave their scopes, then normal termination handles longer-lived objects and registered functions. A helper function can report failure to `main`, allowing `main` to choose an exit status without cutting across active scopes.

## Abort when cleanup is unsafe

`std::abort`, also declared in `<cstdlib>`, ends the process abnormally:

```cpp
std::abort();
```

It executes no destructors for automatic, thread, or static objects and calls no `atexit` handlers. The function is appropriate only when the program has reached a state where running cleanup code could itself be unsafe or misleading.

The checked example registers a handler that must not run, flushes its one visible line with `std::endl`, and then aborts:

```cpp title="abort.cpp"
{{#include ../../examples/ch08/12-abort.cpp}}
```

```text title="Output"
{{#include ../../examples/ch08/12-abort.out}}
```

The program ends by aborting rather than with a numeric exit status. Its `.status` companion says `abort`, which the checker verifies as SIGABRT on macOS and Linux in both the normal and sanitizer runs.

The explicit flush matters because abnormal termination does not promise the normal output cleanup path. Without it, text still waiting in an output buffer might never reach the terminal. This is one of the rare places where the flushing behavior of `std::endl`, introduced in lesson 1.5, is intentional.

Flushing preserves only the message already sent to the stream; it does not turn abort into normal termination. Registered handlers still do not run, and stored state that required a later cleanup action remains unfinished. A diagnostic before abort should therefore be short and should not pretend that the program completed its ordinary shutdown.

The library also has `std::terminate`, which is used when certain language and library rules cannot continue safely. Its common causes involve features taught later, so this lesson names it without using it.

> [!WARNING]
> Do not use `std::exit` or `std::abort` as a shortcut for ordinary control flow. Return through active functions when the program can still clean up normally.

<details>
<summary>Check your understanding</summary>

**Question 1.** In the first sequence diagram, which cleanup arrow is skipped by calling `std::exit` directly from inside `main`?

<details>
<summary>Answer</summary>

The local cleanup arrow is skipped. Direct exit performs normal termination cleanup but does not destroy bypassed automatic locals.

</details>

**Question 2.** Why does `Close log` appear before `Close report` in the checked output?

<details>
<summary>Answer</summary>

The log handler was registered second, and `atexit` handlers registered in sequence run in reverse registration order.

</details>

**Question 3.** Which visible arrow from the normal diagram has no counterpart in the abort diagram?

<details>
<summary>Answer</summary>

Neither local cleanup nor termination cleanup appears. Abort transfers directly to an abnormal stop at the host.

</details>

</details>

## Summary

- Returning from `main` leaves automatic scopes and then performs normal termination.
- `std::exit` performs normal termination but does not destroy bypassed automatic locals.
- `std::atexit` registers no-argument functions for normal program termination.
- Sequentially registered handlers run in reverse registration order.
- `std::abort` performs abnormal termination without destructors or registered handlers.
- Prefer returning normally whenever the program can still follow a trustworthy cleanup path.

## Further reading

- [Startup and termination functions in the C++ working draft](https://eel.is/c++draft/support.start.term)
- [Termination ordering in the C++ working draft](https://eel.is/c++draft/basic.start.term)
- [PowerShell's `$LASTEXITCODE` automatic variable](https://learn.microsoft.com/en-us/powershell/module/microsoft.powershell.core/about/about_automatic_variables)
