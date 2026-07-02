---
name: cpp-cheatsheet-writer
description: "Create, update, compress, review, or reorganize standalone modern C++ cheatsheets, quick references, syntax tables, mechanism comparisons, compiler/linker error tables, toolchain command references, and minimal safe code templates. Use when the requested deliverable is a cheatsheet or quick-reference Markdown document for C++, the standard library, CMake, compilers, testing, debugging, or related engineering tools. Do not use for full learning guides, long-form tutorials, ordinary project cleanup, CMake setup, dependency installation, feature implementation, or bug fixing."
---

# C++ Cheatsheet Writer

## Purpose

Write concise Chinese C++ reference documents for fast recall, syntax lookup, mechanism comparison, error diagnosis, and practical engineering use. Preserve enough mechanism to prevent incorrect shortcuts, but do not expand into a tutorial.

This is an instruction-only skill. Do not clean the project, reconfigure CMake, install dependencies, implement features, or modify ordinary source files, exercises, tests, or build files while writing a cheatsheet.

## Resource Map

- Read `references/cpp-cheatsheet-standard.md` before creating, compressing, reviewing, or substantially updating a cheatsheet.
- Read `references/cpp-source-policy.md` before writing standard-, compiler-, library-, toolchain-, testing-, package-, framework-, or platform-sensitive content.
- Read `references/output-checklist.md` before final delivery.
- Use `assets/cheatsheet-template.md` for a new standalone cheatsheet unless the user asks for a smaller document.
- Use `assets/comparison-table-template.md` for mechanism comparisons.
- Use `assets/error-table-template.md` for compile, link, runtime, undefined-behavior, and tooling failures.
- Use `assets/minimal-code-template.md` for safe copyable patterns.
- Use `assets/macos-code-window-template.md` for every major code, command, output, and error example.

## Workflow

1. Inspect the repository.
   - Read the nearest `AGENTS.MD` or `AGENTS.md`.
   - Read relevant source, CMake, tests, guides, existing cheatsheets, and local references.
   - If compressing a guide, read the guide before reducing it.

2. Establish scope.
   - Identify the topic, target file, learner level, and create/update/compress/review intent.
   - Keep the document optimized for lookup.
   - If the user needs first-time teaching, use or recommend `cpp-learning-guide-writer`.

3. Verify sources.
   - Use local project evidence for repository-specific behavior.
   - Follow `references/cpp-source-policy.md` for authoritative sources.
   - Mark unresolved or inaccessible version-sensitive claims as `Verification Needed`.

4. Write the cheatsheet.
   - Write ordinary body text in Chinese.
   - Keep code, identifiers, filenames, commands, compiler flags, API names, package names, tool names, raw compiler errors, raw linker errors, raw runtime errors, runtime strings, and code comments in English.
   - Do not place Chinese characters inside source-code blocks or source-code comments.
   - Add `## 目录` when navigation is useful, and keep it synchronized with actual sections.
   - Prioritize one-sentence summaries, syntax patterns, compile-time behavior, link behavior, runtime behavior, ownership/lifetime rules, object-model and memory-model notes, CMake/build commands, compiler flags, sanitizer/debugging commands, comparison tables, error tables, and minimal safe templates.

5. Preserve C++ boundaries.
   - Separate syntax, preprocessing, compile time, translation units, linking, runtime, object model, memory model, type system, ownership/lifetime, copy/move, exception behavior, standard-library behavior, CMake behavior, and toolchain behavior when relevant.
   - Keep each entry compact, but state the exact layer that controls the behavior.

6. Validate and report.
   - Apply `references/output-checklist.md`.
   - Verify real paths and commands.
   - Validate the cheatsheet, its paths, commands, and presentation without changing project setup.
   - Run an existing project command only when the user explicitly includes execution in the cheatsheet task and the command requires no setup, dependency, source, exercise, test, or build-file change.
   - Do not reconfigure CMake or install tools or dependencies to obtain a passing result; report an unexecuted or blocked check as `UNKNOWN`.
   - Report `PASS`, `FAIL`, or `UNKNOWN` with evidence.

## Standalone Cheatsheet Contract

A substantial standalone cheatsheet should prioritize:

- Scope and core mental model.
- One-sentence concept map.
- Syntax and API quick tables.
- Compile-time, link-time, and runtime behavior tables.
- Ownership, lifetime, object-model, and memory-model rules when relevant.
- Similar-concept comparison tables with real differences.
- Error diagnosis tables.
- Practical project usage.
- CMake and build commands.
- Compiler flags.
- Sanitizer and debugging commands.
- Minimal safe code templates.
- Debugging checklist.
- What to review in the full learning guide.
- Official documentation links.

Do not import the full chapter-guide structure, section-by-section teaching contract, code-location index, or final mini project. Add a mini project only when the user explicitly requests one.

## Common Error Contract

Every error entry must include:

- Wrong code.
- Error category: compile, link, runtime, undefined behavior, logic, sanitizer, CMake, or toolchain.
- The violated rule.
- Why the failure occurs.
- Correct code.
- How to recognize the same error later.

Do not treat a compiler diagnostic as the rule itself. Explain the language, object, lifetime, linkage, or toolchain rule that produced it.

## Minimal Template Contract

- Keep templates short, safe, and focused on one task.
- Use semantic identifiers.
- Exclude unrelated boilerplate.
- State assumptions, ownership, lifetime, exception, and toolchain constraints when they affect safe copying.
- Use `Template:` for reusable patterns that are not exact files.
- Use a real path only when the matching structure is shown and the path is verified.

## Guide and Cheatsheet Separation

- Do not expand the cheatsheet into a full tutorial.
- Do not add the full learning-guide teaching sequence.
- Point first-time learners to `cpp-learning-guide-writer`.
- When compressing a guide, state what was intentionally omitted and which mechanisms require full-guide review.

## Mandatory macOS-Style Code Windows

- Wrap every major C++ example, CMake example, terminal command, expected output, compiler diagnostic, linker diagnostic, and sanitizer output with the HTML title-bar pattern from `assets/macos-code-window-template.md`.
- Place a normal fenced Markdown code block immediately after the title bar.
- Never place real source code inside raw HTML `<pre><code>`.
- Show red, yellow, and green dots and a real verified path, `Snippet:`, `Template:`, `Terminal`, `Output`, or `Error`.
- Use appropriate fences: `cpp`, `cmake`, `bash`, `json`, `txt`, `md`, or `yaml`.
- Keep decoration outside the fenced source.
- Include the required CSS selectors when the document must render standalone.

## Delivery Gate

Hard-fail delivery when:

- The output reads like a long tutorial instead of a lookup document.
- Comparison tables list names without mechanism differences.
- Error entries omit wrong code, category, violated rule, cause, correction, or recognition method.
- Minimal templates are unsafe, verbose, or contain unrelated boilerplate.
- Compile-time, link-time, runtime, lifetime, or ownership behavior is conflated.
- A real-looking path does not exist.
- A code window lacks the title bar, fenced block, dots, language identifier, or required CSS.
- Source code or source comments contain Chinese characters.
- Version-sensitive claims lack authoritative support or `Verification Needed`.
- Validation was not run but the final response claims it passed.

## Final Response

Report:

- Files created or updated.
- Local materials and official sources used.
- What was intentionally compressed.
- What requires full-guide review.
- Manual verification items and `Verification Needed` claims.
- Validation commands and actual results.
- An evidence-based self-check table with `PASS`, `FAIL`, or `UNKNOWN`.
- Whether all code blocks follow the HTML title-bar plus fenced-code-block rule.
