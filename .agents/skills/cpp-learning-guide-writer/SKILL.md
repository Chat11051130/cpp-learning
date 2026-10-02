---
name: cpp-learning-guide-writer
description: "Create, update, expand, or review teaching-oriented Markdown learning guides and chapter guides for modern C++, the standard library, object lifetime, templates, build systems, compilers, testing, debugging, and C++ engineering practice. Use when the requested deliverable is a full learning guide, mechanism-first chapter, teaching document, study guide, or rigorous review of such a document. Do not use for ordinary project cleanup, CMake setup, dependency installation, feature implementation, standalone cheatsheets, quick references, or bug fixing unless the requested deliverable is the guide itself."
---

# C++ Learning Guide Writer

## Purpose

Write rigorous English teaching documents that explain C++ mechanisms, boundaries, and engineering use. Reject shallow summaries, API-only lists, snippet collections, and final projects that replace section-by-section teaching.

This is an instruction-only skill. Do not clean the project, reconfigure CMake, install dependencies, implement features, write standalone cheatsheets, create quick references, fix unrelated bugs, or modify ordinary source files, exercises, tests, or build files while writing a guide.

## Resource Map

- Read `references/cpp-learning-guide-standard.md` before creating, expanding, or substantially updating a full guide.
- Read `references/cpp-source-policy.md` before making standard-, compiler-, toolchain-, library-, testing-, package-, framework-, or platform-sensitive claims.
- Read `references/output-checklist.md` before final delivery.
- Use `assets/chapter-guide-template.md` for a new full chapter unless the user requests a smaller document.
- Use `assets/plain-code-block-template.md` for every major code, command, output, and error example.

## Workflow

1. Inspect the repository.
   - Read the nearest `AGENTS.MD` or `AGENTS.md`.
   - Read relevant `README.md`, `CMakeLists.txt`, `CMakePresets.json`, source files, tests, existing guides, and local references.
   - Ignore build output and generated binaries unless the task targets them.
   - Preserve existing naming, paths, compiler baseline, and learner progression.

2. Establish scope.
   - Identify the topic, learner level, chapter identity, target file, and whether the task is create, update, expand, or review.
   - For review-only work, report findings before editing unless the user requests direct changes.
   - Keep the chapter boundary explicit. Do not add unrelated advanced material.

3. Verify sources.
   - Use local repository evidence first for project-specific paths and behavior.
   - Use the authority order in `references/cpp-source-policy.md`.
   - Verify version-sensitive claims instead of relying only on memory.
   - Mark inaccessible or unresolved claims as `Verification Needed`.

4. Write explanation-led English content.
   - Write the guide body, headings, section names, tables, examples, code comments, commands, outputs, diagnostics, and final response in English.
   - Keep code, identifiers, filenames, commands, compiler flags, API names, package names, tool names, raw compiler errors, raw linker errors, raw runtime errors, runtime strings, and code comments in English.
   - Do not place Chinese characters in source-code blocks, source-code comments, headings, table headers, examples, templates, references, or generated guide prose.
   - Use a specific H1 containing the technology or topic, chapter number, and concrete chapter name.
   - Keep `## Table of Contents` and `## Code Artifact Index` synchronized with actual headings and verified paths.
   - Mark non-file conceptual examples as `Snippet:` or `Template:`; never present a nonexistent path as a real file.

5. Teach the relevant C++ boundaries.
   - Distinguish syntax, preprocessing, compile-time behavior, translation units, declarations and definitions, template instantiation, overload resolution, code generation, object files, linking, runtime behavior, object model, memory model, type system, storage duration, lifetime, ownership, RAII, value categories, copy/move behavior, allocation/destruction, virtual dispatch, exception safety, undefined behavior, standard-library behavior, CMake behavior, and toolchain behavior.
   - Cover only the boundaries relevant to the current subsection, but name them precisely.
   - Explain what problem the concept solves, what the compiler and linker do, what objects exist, where lifetime begins and ends, who owns resources, and why the observed output or diagnostic occurs.

6. Validate and report.
   - Apply `references/output-checklist.md`.
   - Verify real paths against the filesystem.
   - Validate the guide, its paths, and its presentation without changing project setup.
   - Run an existing project command only when the user explicitly includes execution in the guide task and the command requires no setup, dependency, source, exercise, test, or build-file change.
   - Do not reconfigure CMake or install tools or dependencies to obtain a passing result; report an unexecuted or blocked check as `UNKNOWN`.
   - Use `PASS`, `FAIL`, or `UNKNOWN` with concrete evidence in the final self-check.
   - Continue revising while any critical delivery item is `FAIL`.

## Full Chapter Contract

Every full chapter guide must include:

- A specific H1.
- `## Table of Contents`.
- `## Code Artifact Index`.
- `## 1. Chapter Scope and Technical Boundaries`.
- `## 2. Why This Chapter Matters`.
- `## 3. Prerequisite Contract`.
- `## 4. Learning Objectives`.
- `## 5. Learning Sequence`.
- `## 6. Core Terminology and Mechanism Layers`.
- `## 7. Underlying Execution Model`.
- `## 8. Recommended Practice Structure`.
- `## 9. Build, Run, and Debug Methods`.
- `## 10. Section-Based Teaching and Practice`.
- `## 11. API, Syntax, Compiler Flag, or Tool Index` when relevant.
- `## 12. Common Error and Diagnostic Table`.
- `## 13. Final Mini Project`.
- `## 14. Retrieval Practice and Concept Compression`.
- `## 15. Artifact Responsibility and Verification Matrix`.
- `## 16. Study Note Conversion Requirements`.
- `## 17. Final Assessment Questions`.
- `## 18. Final Mental Model`.
- `## 19. Official Documentation Reading List`.

`Chapter Scope and Technical Boundaries` defines exactly what the chapter covers, what it excludes, the prerequisite contract, the C++ standard level, the compiler/toolchain context, and the mechanism boundaries that will be studied.

`Retrieval Practice and Concept Compression` helps the learner convert the chapter into durable recall without turning the guide into a standalone cheatsheet. Include review questions, concept compression prompts, error-recognition prompts, and small prediction tasks.

`Artifact Responsibility and Verification Matrix` lists every real file, snippet, command, output, and generated artifact used by the guide, with its responsibility, whether it is a real path or conceptual snippet, the command that validates it, and the expected result.

List every core `10.x` subsection in the TOC. Use stable explicit anchors such as `<a id="section-10-1"></a>` immediately before `### 10.1 ...`, and link the matching TOC item to `#section-10-1`.

## Mechanism Evidence Rule

Every core subsection must include a section-specific evidence chain:

1. The source statement, command, or user action that triggers the behavior.
2. The preprocessing and translation-unit effect when relevant.
3. Name lookup, parsing, type checking, overload resolution, template instantiation, or constant evaluation when relevant.
4. Object-code and link behavior when relevant.
5. Runtime control flow and concrete objects.
6. Storage duration, lifetime, ownership, construction, copy/move, allocation, and destruction when relevant.
7. The observed output, diagnostic, or undefined-behavior risk.
8. The exact violated rule in the incorrect form.
9. How to recognize the same class of problem later.

If the explanation could be copied unchanged into a different C++ topic, rewrite it with concrete types, expressions, objects, symbols, values, and diagnostics.

## Non-Trivial Example Contract

For each non-trivial example, include:

- Correct code.
- A compile or run command.
- Expected output or compiler/linker result.
- Line-by-line explanation.
- Compile-time process.
- Link process when relevant.
- Runtime process.
- Object lifetime analysis.
- Ownership analysis when relevant.
- Copy, move, allocation, and destruction analysis when relevant.
- Why the result occurs.
- A meaningful contrasting case.
- A common mistake.
- The violated rule.
- A corrected version.
- A recognition method for future occurrences.

Long examples may group related lines, but must still account for every mechanism-critical line.

## Error Classification Contract

Distinguish these categories explicitly when relevant:

- Compile-time error.
- Link-time error.
- Runtime error.
- Undefined behavior.
- Sanitizer diagnostic.
- Static analyzer warning.
- CMake configuration, generation, or build error.

Separate the observed diagnostic from the language, library, lifetime, linkage, build-system, or toolchain rule that caused it.

## Guide and Cheatsheet Separation

- Do not turn the guide into a quick-reference document.
- Do not embed a standalone cheatsheet unless the user explicitly asks for one.
- Use `cpp-cheatsheet-writer` for standalone recall and lookup documents.
- Do not allow the final mini project, file tree, tables, or code volume to displace core teaching.

## Mandatory Plain Markdown Code Blocks

- Use plain Markdown fenced code blocks for every major C++ example, CMake example, terminal command, expected output, compiler diagnostic, linker diagnostic, sanitizer output, configuration example, JSON, YAML, Markdown, and text model example.
- Place a short normal Markdown label immediately before each fenced block.
- Use real verified paths for real files; use `Snippet:`, `Template:`, `Terminal:`, `Output:`, or `Error:` for conceptual examples, reusable patterns, commands, expected output, and diagnostics.
- Use only a fence language identifier on the opening fence. Do not add fence attributes.
- Use appropriate fences: `cpp`, `cmake`, `bash`, `json`, `yaml`, `txt`, or `md`.
- Do not use custom HTML presentation wrappers, colored-dot decorations, custom CSS presentation requirements, or raw HTML `<pre><code>`.

## Delivery Gate

Hard-fail delivery when:

- The H1, TOC, code artifact index, or actual headings disagree.
- A core subsection is label-only filler or lacks a mechanism evidence chain.
- Compile-time, link-time, runtime, lifetime, or ownership claims are conflated.
- A real-looking path does not exist.
- A final mini project substitutes for core teaching.
- A major code, command, output, diagnostic, configuration, or text block lacks a short Markdown label, a plain fenced block, or the correct language identifier.
- A major block uses custom HTML presentation wrappers, colored-dot decorations, custom CSS presentation requirements, raw HTML `<pre><code>`, or fence attributes.
- Source code, source comments, guide prose, headings, section names, table headers, examples, templates, references, or final responses contain Chinese characters.
- Version-sensitive claims lack authoritative support or `Verification Needed`.
- Validation was not run but the final response claims it passed.

## Final Response

Report:

- Files created or updated.
- Local materials and official sources used.
- Manual verification items and `Verification Needed` claims.
- Validation commands and actual results.
- An evidence-based self-check table with `PASS`, `FAIL`, or `UNKNOWN`.
- Whether all code blocks follow the plain fenced-code-block rule.
