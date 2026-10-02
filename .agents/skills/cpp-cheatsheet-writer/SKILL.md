---
name: cpp-cheatsheet-writer
description: "Create, update, compress, or review standalone modern C++ cheatsheets, quick references, syntax tables, mechanism comparison tables, error diagnosis tables, toolchain references, and minimal safe templates. Use when the requested deliverable is compact lookup material, not a full teaching guide. Do not use for full learning guides, long tutorials, ordinary project cleanup, CMake setup, dependency installation, feature implementation, or unrelated bug fixing."
---

# C++ Cheatsheet Writer

## Purpose

Write concise English C++ reference documents for fast recall, syntax lookup, mechanism comparison, error diagnosis, and practical engineering use. Preserve enough mechanism to prevent incorrect shortcuts, but do not expand into a tutorial.

This is an instruction-only skill. Do not clean the project, reconfigure CMake, install dependencies, implement features, write full learning guides, write long tutorials, fix unrelated bugs, or modify ordinary source files, exercises, tests, or build files while writing a cheatsheet.

## Resource Map

- Read `references/cpp-cheatsheet-standard.md` before creating, expanding, or substantially updating a cheatsheet.
- Read `references/cpp-source-policy.md` before making standard-, compiler-, toolchain-, library-, testing-, package-, framework-, or platform-sensitive claims.
- Read `references/output-checklist.md` before final delivery.
- Use `assets/cheatsheet-template.md` for substantial standalone cheatsheets.
- Use `assets/comparison-table-template.md` for mechanism comparisons.
- Use `assets/error-table-template.md` for diagnosis tables.
- Use `assets/minimal-code-template.md` for compact safe patterns.
- Use `assets/plain-code-block-template.md` for every major code, command, output, and error example.

## Workflow

1. Inspect the repository.
   - Read the nearest `AGENTS.MD` or `AGENTS.md`.
   - Read relevant existing guides, cheatsheets, source files, tests, README files, and build configuration when needed to keep examples accurate.
   - Ignore generated build output unless the task targets diagnostics or toolchain behavior.

2. Establish lookup scope.
   - Identify the exact topic, learner level, target file, and intended lookup use.
   - Define assumptions and exclusions.
   - Keep the document compact. If the request requires progressive teaching, route the work to `cpp-learning-guide-writer`.

3. Verify sources.
   - Use local repository evidence for project-specific paths and commands.
   - Use the authority order in `references/cpp-source-policy.md`.
   - Verify version-sensitive claims instead of relying only on memory.
   - Mark inaccessible or unresolved claims as `Verification Needed`.

4. Write compact English reference content.
   - Write the cheatsheet body, headings, section names, tables, examples, code comments, commands, outputs, diagnostics, and final response in English.
   - Keep code, identifiers, filenames, commands, compiler flags, API names, package names, tool names, raw compiler errors, raw linker errors, raw runtime errors, runtime strings, and code comments in English.
   - Do not place Chinese characters in source-code blocks, source-code comments, headings, table headers, examples, templates, references, or generated cheatsheet prose.
   - Use tables for similar-concept comparison and error diagnosis when they improve lookup.
   - Add `## Table of Contents` when navigation is useful, and keep it synchronized with actual sections.
   - Use real paths only when verified. Use `Snippet:` for conceptual examples and `Template:` for reusable patterns.

5. Preserve compact-but-not-shallow quality.
   - Include the rule, the boundary layer, the minimal syntax, the failure pattern, and the safe usage pattern.
   - Distinguish syntax, compile-time behavior, link-time behavior, runtime behavior, object model, ownership, lifetime, memory model, standard-library contract, CMake behavior, and toolchain behavior when relevant.
   - Explain similar concepts by concrete differences, not name-only labels.

6. Validate and report.
   - Apply `references/output-checklist.md`.
   - Verify real paths against the filesystem.
   - Validate presentation and links without changing project setup.
   - Do not reconfigure CMake, install tools, install dependencies, or edit source files to validate a cheatsheet.
   - Use `PASS`, `FAIL`, or `UNKNOWN` with concrete evidence in the final self-check.
   - Continue revising while any critical delivery item is `FAIL`.

## Standalone Cheatsheet Contract

A substantial standalone cheatsheet should prioritize:

- Scope and assumptions.
- Core mental model.
- One-sentence concept map.
- Syntax and API quick reference.
- Compile-time and link-time behavior.
- Runtime behavior.
- Ownership, lifetime, object-model, and memory-model rules.
- Similar-concept comparison tables.
- Error diagnosis tables.
- Practical engineering usage.
- Toolchain commands.
- Compiler flags.
- Sanitizer and debugging commands.
- Minimal safe templates.
- Review triggers for full-guide study.
- Official documentation references.

Do not turn cheatsheets into tutorials.
Do not add final mini projects unless the user explicitly requests one.
Do not import the full chapter-guide structure, section-by-section teaching contract, code artifact index, or final mini project.

## Mandatory Plain Markdown Code Blocks

- Use plain Markdown fenced code blocks for every major C++ example, CMake example, terminal command, expected output, compiler diagnostic, linker diagnostic, sanitizer output, configuration example, JSON, YAML, Markdown, and text model example.
- Place a short normal Markdown label immediately before each fenced block.
- Use real verified paths for real files; use `Snippet:`, `Template:`, `Terminal:`, `Output:`, or `Error:` for conceptual examples, reusable patterns, commands, expected output, and diagnostics.
- Use only a fence language identifier on the opening fence. Do not add fence attributes.
- Use appropriate fences: `cpp`, `cmake`, `bash`, `json`, `yaml`, `txt`, or `md`.
- Do not use custom HTML presentation wrappers, colored-dot decorations, custom CSS presentation requirements, or raw HTML `<pre><code>`.

## Guide and Cheatsheet Separation

- Use this skill for standalone lookup and recall documents.
- Use `cpp-learning-guide-writer` for full teaching-oriented guides, long tutorials, and mechanism-first chapters.
- When compressing a guide into a cheatsheet, preserve correct terminology and rules but omit long derivations and project walkthroughs.
- State what was intentionally compressed and what still requires full-guide review.

## Delivery Gate

Hard-fail delivery when:

- The output is a full tutorial disguised as a cheatsheet.
- The document adds a final mini project without explicit user request.
- A comparison table does not explain real mechanism differences.
- Error entries omit the wrong code, category, violated rule, cause, correction, or recognition method.
- Compile-time, link-time, runtime, lifetime, ownership, or toolchain claims are conflated.
- A real-looking path does not exist.
- A major code, command, output, diagnostic, configuration, or text block lacks a short Markdown label, a plain fenced block, or the correct language identifier.
- A major block uses custom HTML presentation wrappers, colored-dot decorations, custom CSS presentation requirements, raw HTML `<pre><code>`, or fence attributes.
- Source code, source comments, cheatsheet prose, headings, section names, table headers, examples, templates, references, or final responses contain Chinese characters.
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
