# C++ Cheatsheet Standard

Use this standard for standalone modern C++ cheatsheets, quick references, syntax tables, mechanism comparisons, error diagnosis tables, toolchain references, and minimal safe code templates.

## Core Output Principles

- Write a lookup document, not a chapter guide or long tutorial.
- Optimize for fast recall, syntax lookup, mechanism comparison, error diagnosis, and practical project use.
- Keep entries concise but preserve the exact mechanism needed to avoid a wrong mental model.
- State whether a rule belongs to syntax, preprocessing, compile time, translation units, linking, runtime, object model, memory model, type system, ownership/lifetime, standard library, CMake, or toolchain behavior.
- Omit a final mini project unless the user explicitly requests one.

## Language Rules

- Write the cheatsheet body in English.
- Write headings, section names, table headers, captions, explanations, examples, commands, outputs, diagnostics, references, and final responses in English.
- Keep code, identifiers, filenames, commands, compiler flags, API names, package names, tool names, raw compiler errors, raw linker errors, raw runtime errors, runtime strings, and source comments in English.
- Do not put Chinese characters in source-code blocks, source comments, cheatsheet prose, headings, table headers, examples, templates, references, or generated C++ reference materials.

## Recommended Structure

For a substantial standalone cheatsheet, use:

1. `## Table of Contents`
2. `## 1. Scope and Assumptions`
3. `## 2. Core Mental Model`
4. `## 3. One-Sentence Concept Map`
5. `## 4. Syntax and API Quick Reference`
6. `## 5. Compile-Time and Link-Time Behavior`
7. `## 6. Runtime Behavior`
8. `## 7. Ownership, Lifetime, Object Model, and Memory Model Rules`
9. `## 8. Similar-Concept Comparison`
10. `## 9. Error Diagnosis`
11. `## 10. Practical Engineering Usage`
12. `## 11. Minimal Safe Templates`
13. `## 12. Toolchain Commands`
14. `## 13. Debugging Checklist`
15. `## 14. Full-Guide Review Triggers`
16. `## 15. Official Documentation References`

A short cheatsheet may omit the TOC and irrelevant sections. A long cheatsheet must keep its TOC synchronized with actual headings.

Do not import:

- Full chapter scoping structure.
- Learning sequence.
- Core teaching subsections.
- Chapter code artifact index.
- Full line-by-line tutorial requirements.
- Mandatory final mini project.
- Final assessment chapter structure.

## Required Content

Prioritize:

- Scope and assumptions.
- Core mental model.
- One-sentence concept map.
- Syntax and API quick reference.
- Compile-time behavior.
- Link-time behavior.
- Runtime behavior.
- Ownership and lifetime rules.
- Object-model rules.
- Memory-model notes when relevant.
- Standard-library contract notes.
- Practical engineering usage.
- Toolchain commands.
- Compiler flags.
- Sanitizer and debugging commands.
- Similar-concept comparisons.
- Error diagnosis tables.
- Minimal safe code templates.
- Review triggers for full-guide study.
- Official documentation references.

## Comparison Rule

Every comparison must explain actual differences:

- Which expressions compile.
- Which symbols link.
- Which objects exist.
- Whether object identity changes.
- Who owns resources.
- When lifetime begins and ends.
- Whether copying, moving, allocation, or destruction occurs.
- Which form is portable.
- Which diagnostic or failure pattern appears.

Do not produce name-only or syntax-only comparisons.

## Common Error Rule

Every error entry must contain:

1. Wrong code or action.
2. Error category.
3. Diagnostic or symptom.
4. Violated rule.
5. Why it fails.
6. Correct code or action.
7. How to recognize the same error later.

Use precise categories: preprocessing, compile, link, runtime, undefined behavior, logic, sanitizer, CMake, or toolchain.

The diagnostic is not the rule. Connect the diagnostic to the language, linkage, lifetime, ownership, library, or build rule.

## Minimal Template Rule

- Keep templates short, semantic, and safe to copy.
- Exclude unrelated boilerplate.
- State important ownership, lifetime, exception, portability, and toolchain assumptions.
- Use `Template:` for reusable patterns.
- Use a real path only when the path exists and a matching structure appears nearby.
- Do not turn one template into a multi-file tutorial.

## C++ Boundary Rules

When relevant, distinguish:

- Preprocessor text transformation from compiler semantics.
- Declarations from definitions.
- Internal, external, and module linkage.
- Compilation from linking.
- Static type from runtime value.
- Object from pointer, reference, handle, or iterator.
- Storage duration from scope and lifetime.
- Ownership from non-owning access.
- Lvalue/rvalue categories from object lifetime.
- `std::move` conversion from an actual move operation.
- Undefined behavior from compile errors and runtime exceptions.
- Standard-library requirements from one implementation's behavior.
- CMake configuration/generation from compilation/build execution.
- Portable language rules from MSVC/GCC/Clang extensions.

## Guide and Cheatsheet Separation

- Use this skill for lookup and recall.
- Use `cpp-learning-guide-writer` for first-time teaching and long-form mechanism explanations.
- When compressing a guide, preserve correct terminology and rules, but omit long derivations and project walkthroughs.
- State what was intentionally compressed and what still needs full-guide review.

## Mandatory Plain Markdown Code Blocks

- Use a plain fenced Markdown block for every major source, CMake, terminal, output, compiler, linker, sanitizer, configuration, JSON, YAML, Markdown, and text example.
- Place a short normal Markdown label immediately before each block.
- Use a verified real path for a real file, or use `Snippet:`, `Template:`, `Terminal:`, `Output:`, or `Error:`.
- Never use custom HTML presentation wrappers, colored-dot decorations, custom CSS presentation requirements, raw HTML `<pre><code>`, or fence attributes.
- Use only a language identifier on the opening fence.
- Use `cpp`, `cmake`, `bash`, `json`, `yaml`, `txt`, or `md`.

## Sources and Uncertainty

- Follow `cpp-source-policy.md`.
- Prefer current authoritative documentation.
- Mark unresolved version-sensitive details as `Verification Needed`.
- List sources in the final response.
- Do not reconfigure CMake, install dependencies, or modify project files to validate a cheatsheet.
- Never mark unexecuted validation as `PASS`.
