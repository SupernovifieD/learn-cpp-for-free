# 7. Scope, Duration, and Linkage

A name in C++ carries several independent rules. One rule decides where the name can be written, another decides when its object exists, and a third decides whether matching declarations in different source files denote the same entity. Treating all three as “scope” makes multi-file programs mysterious, so this chapter gives each question its own picture and vocabulary.

This concept map separates the three questions before later lessons combine them.

```mermaid
flowchart TD
    accTitle: Three independent questions about a name
    accDescr: A declaration leads to scope, duration, and linkage. Scope asks where the name is visible, duration asks when its object exists, and linkage asks which files share the entity.
    declaration[One declaration] --> scope[Scope]
    declaration --> duration[Duration]
    declaration --> linkage[Linkage]
    scope --> where[Where visible?]
    duration --> when[When alive?]
    linkage --> files[Which files share?]
```

Notice that the three branches never merge: a name can have a narrow scope and a long duration, or a broad scope and no cross-file identity.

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
