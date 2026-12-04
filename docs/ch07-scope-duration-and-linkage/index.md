# 7. Scope, Duration, and Linkage

A name in C++ carries several independent rules. One rule decides where the name can be written, another decides when its object exists, and a third decides whether matching declarations in different source files denote the same entity. Treating all three as “scope” makes multi-file programs mysterious, so this chapter gives each question its own picture and vocabulary.

This concept map asks the three questions one at a time before later lessons combine their answers.

```mermaid
flowchart TD
    accTitle: Three independent questions about a name
    accDescr: For one declaration, first ask where the name is visible, then when its object exists, then which files can share the entity.
    declaration[One declaration] --> scope[Where visible?]
    scope --> duration[When alive?]
    duration --> linkage[Which files share?]
```

The arrows order the questions rather than making one answer cause another: a name can have a narrow scope and a long duration, or a broad scope and no cross-file identity.

## What you will be able to do after this chapter

- Draw the nested region that controls whether a declaration can be found.
- Distinguish block scope from automatic, static, and other storage durations.
- Explain internal, external, and no linkage across translation units.
- Organize names with namespaces, aliases, and qualified lookup.
- Share functions, variables, and constants across files without duplicate definitions.
- Recognize hidden state and name collisions before they become debugging problems.

## Lessons in this chapter

- [7.1 Compound statements (blocks)](01-compound-statements-blocks.md): grouping statements and opening nested regions for names.
- [7.2 User-defined namespaces and the scope resolution operator](02-user-defined-namespaces-and-the-scope-resolution-operator.md): organizing names and selecting the region that owns one.
- [7.3 Local variables](03-local-variables.md): separating where a local name is visible from when its object exists.
- [7.4 Introduction to global variables](04-introduction-to-global-variables.md): namespace scope, program-long storage, initialization, and the `g_` naming signal.
- [7.5 Variable shadowing (name hiding)](05-variable-shadowing-name-hiding.md): how an inner declaration redirects lookup and why the strict flags reject it.
- [7.6 Internal linkage](06-internal-linkage.md): keeping matching names private to separate translation units.
- [7.7 External linkage and variable forward declarations](07-external-linkage-and-variable-forward-declarations.md): sharing one definition through declarations in several files.
- [7.8 Why (non-const) global variables are evil](08-why-non-const-global-variables-are-evil.md): hidden mutation, startup dependencies, and narrower alternatives.
- [7.9 Inline functions and variables](09-inline-functions-and-variables.md): placing one legal shared definition in a header.
- [7.10 Sharing global constants across multiple files (using inline variables)](10-sharing-global-constants-across-multiple-files-using-inline-variables.md): one shared compile-time constant from a guarded header.
- [7.11 Static local variables](11-static-local-variables.md): block-scoped state that persists across function calls.
- [7.12 Scope, duration, and linkage summary](12-scope-duration-and-linkage-summary.md): classify each declaration along three independent axes.
- [7.13 Using declarations and using directives](13-using-declarations-and-using-directives.md): shorten selected names without losing control of lookup.
- [7.14 Unnamed and inline namespaces](14-unnamed-and-inline-namespaces.md): file-private regions and an explicit default namespace version.
- [7.x Chapter 7 summary and quiz](x-summary-and-quiz.md): review the three classification axes and apply them in four checked programs.
