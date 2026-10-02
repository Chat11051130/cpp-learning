# C++ Learning Guide Standard

Use this standard for full teaching-oriented modern C++ learning guides, mechanism-first chapters, study guides, and rigorous reviews of those documents.

## Core Output Principles

- Write a teaching document, not a quick-reference sheet.
- Optimize for mechanism understanding, error recognition, debugging ability, and durable mental models.
- Explain what problem the concept solves, what the compiler and linker do, what objects exist, how lifetime and ownership work, and why the observed output or diagnostic occurs.
- Keep each chapter bounded. Do not add unrelated advanced material to appear comprehensive.
- Use final mini projects only to integrate already-taught mechanisms. Do not let a project replace section-by-section teaching.

## Language Rules

- Write the guide body in English.
- Write headings, section names, table headers, captions, explanations, examples, commands, outputs, diagnostics, references, and final responses in English.
- Keep code, identifiers, filenames, commands, compiler flags, API names, package names, tool names, raw compiler errors, raw linker errors, raw runtime errors, runtime strings, and source comments in English.
- Do not put Chinese characters in source-code blocks, source comments, guide prose, headings, table headers, examples, templates, references, or generated learning materials.

## Chapter Identity Rule

Keep the chapter identity consistent across the directory, filename, H1, TOC, code artifact index, code-block labels, and artifact responsibility matrix. Do not rename an established path merely to satisfy a new template; adapt the document around the real path.

## Required Structure

Every full chapter guide must include:

1. A specific H1.
2. `## Table of Contents`.
3. `## Code Artifact Index`.
4. `## 1. Chapter Scope and Technical Boundaries`.
5. `## 2. Why This Chapter Matters`.
6. `## 3. Prerequisite Contract`.
7. `## 4. Learning Objectives`.
8. `## 5. Learning Sequence`.
9. `## 6. Core Terminology and Mechanism Layers`.
10. `## 7. Underlying Execution Model`.
11. `## 8. Recommended Practice Structure`.
12. `## 9. Build, Run, and Debug Methods`.
13. `## 10. Section-Based Teaching and Practice`.
14. `## 11. API, Syntax, Compiler Flag, or Tool Index` when relevant.
15. `## 12. Common Error and Diagnostic Table`.
16. `## 13. Final Mini Project`.
17. `## 14. Retrieval Practice and Concept Compression`.
18. `## 15. Artifact Responsibility and Verification Matrix`.
19. `## 16. Study Note Conversion Requirements`.
20. `## 17. Final Assessment Questions`.
21. `## 18. Final Mental Model`.
22. `## 19. Official Documentation Reading List`.

A smaller guide may omit irrelevant sections only when the user explicitly asks for a smaller deliverable. A full chapter must keep the structure above.

## New Structural Section Responsibilities

### Chapter Scope and Technical Boundaries

Define exactly what the chapter covers, what it excludes, the prerequisite contract, the C++ standard level, the compiler/toolchain context, and the mechanism boundaries that will be studied.

### Retrieval Practice and Concept Compression

Help the learner convert the chapter into durable recall without turning the guide into a standalone cheatsheet. Include review questions, concept compression prompts, error-recognition prompts, and small prediction tasks.

### Artifact Responsibility and Verification Matrix

List every real file, snippet, command, output, and generated artifact used by the guide, with its responsibility, whether it is a real path or conceptual snippet, the command that validates it, and the expected result.

The artifact matrix must distinguish:

- Real files.
- Conceptual snippets.
- Reusable templates.
- Terminal commands.
- Expected outputs.
- Diagnostics.
- Generated artifacts.

Each real path must be verified. Each conceptual item must be labeled `Snippet:` or `Template:`.

## Code Artifact Index Rule

Use `## Code Artifact Index` to map learning goals to exact real paths, conceptual snippets, reusable templates, commands, outputs, and diagnostics.

- Real files must exist locally before delivery.
- Conceptual examples must use `Snippet:`.
- Reusable patterns must use `Template:`.
- A terminal command must use `Terminal`.
- Expected output must use `Output`.
- Diagnostics must use `Error`.
- Do not allow a conceptual label to masquerade as a real path.

## Core Teaching Section Rule

Every core `10.x` subsection must teach one concrete mechanism. It must not be label-only filler.

Each core subsection must include:

- A specific conclusion.
- The problem solved by the section.
- Technical significance.
- Boundary classification.
- Mechanism trace.
- Example code or a justified explanation for why code is not applicable.
- Line-by-line or step-by-step explanation.
- Compile-time process.
- Link process when relevant.
- Runtime process.
- Object lifetime and ownership analysis when relevant.
- Copying, moving, allocation, and destruction analysis when relevant.
- Why the result occurs.
- A contrasting case.
- Common mistake, violated rule, and correction.
- Relationship to real project work.
- A final local mental model.

## Mechanism Evidence Rule

Every important explanation must trace the evidence chain that applies to the topic:

1. Source statement, command, or user action.
2. Preprocessing and translation-unit effect when relevant.
3. Name lookup, parsing, type checking, overload resolution, template instantiation, or constant evaluation when relevant.
4. Object-code and link behavior when relevant.
5. Runtime control flow and concrete objects.
6. Storage duration, lifetime, ownership, construction, copy/move, allocation, and destruction when relevant.
7. Observed output, diagnostic, or undefined-behavior risk.
8. Exact violated rule in the incorrect form.
9. Recognition method for future occurrences.

If the explanation could be copied unchanged into another chapter, rewrite it with concrete types, expressions, objects, symbols, values, and diagnostics.

## Non-Trivial Example Rule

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
- A recognition method.

Long examples may group related lines, but must still explain every mechanism-critical line.

## Error Classification Rule

Use precise categories:

- Compile-time error.
- Link-time error.
- Runtime error.
- Undefined behavior.
- Sanitizer diagnostic.
- Static analyzer warning.
- CMake configuration, generation, or build error.

Separate the observed diagnostic from the language, library, lifetime, linkage, build-system, or toolchain rule that caused it.

## Guide and Cheatsheet Separation

- Do not turn a guide into a quick-reference document.
- Do not embed a standalone cheatsheet unless the user explicitly asks for one.
- Use `cpp-cheatsheet-writer` for standalone recall and lookup documents.
- Do not allow tables, file trees, or final projects to displace core teaching.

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
- Do not reconfigure CMake, install dependencies, or modify project files merely to validate a guide.
- Never mark unexecuted validation as `PASS`.
