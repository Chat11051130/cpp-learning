# C++ Learning Guide Standard

Use this standard for full teaching-oriented Markdown guides about modern C++, the standard library, CMake, compilers, testing, debugging, toolchains, and project-based C++ learning.

## Core Output Principles

- Write a chapter-level teaching document, not a summary, API list, checklist, snippet collection, or disguised cheatsheet.
- Teach a serious learner to predict compiler, linker, runtime, object, lifetime, ownership, and toolchain behavior.
- Explain the exact rule, not only the convenient syntax.
- Bind explanations to concrete types, expressions, symbols, objects, storage, values, output, and diagnostics.
- Keep the final mini project subordinate to section-by-section teaching.
- Keep unrelated topics out of scope.

## Required Coverage Tracks

Cover the applicable parts of this full modern C++ learning scope:

1. C++ language fundamentals.
2. Expressions, statements, functions, and scope.
3. Types, conversions, references, pointers, and `const`.
4. Object lifetime, storage duration, and RAII.
5. Classes, constructors, destructors, copy/move, and operator overloading.
6. Templates, generic programming, and compile-time programming.
7. Standard-library containers, iterators, algorithms, strings, streams, smart pointers, and utilities.
8. Error handling, exceptions, `std::optional`, `std::variant`, `std::expected` when available, and error-code-based APIs.
9. Memory model, concurrency, threads, atomics, mutexes, futures, and async.
10. Build systems, CMake, compilation, linking, compiler flags, package managers, and CI.
11. Debugging, sanitizers, static analysis, formatting, linting, testing, benchmarking, and profiling.
12. Framework directions: Qt, Boost, Unreal Engine, ROS 2, networking, database/client libraries, and systems tooling.
13. Career and project directions: application development, game development, robotics, embedded, high-performance computing, infrastructure, financial systems, graphics, tooling, and systems programming.

For every selected track, explain not only the syntax or API, but also the problem it solves and what the compiler, linker, runtime, and standard library actually do when relevant.

## Language Rules

- Write ordinary body text and structural headings in Chinese.
- Keep important C++ terms in English or introduce Chinese with English in parentheses.
- Keep code, identifiers, filenames, commands, compiler flags, API names, package names, tool names, raw compiler errors, raw linker errors, raw runtime errors, runtime strings, and source comments in English.
- Do not put Chinese characters in source-code blocks or source comments.
- English table headers are allowed when they improve precision.

## Required Chapter Identity

The H1 must include:

1. The technology or C++ topic.
2. A chapter number.
3. A concrete chapter name.

Keep the chapter identity consistent across the directory, filename, H1, TOC, code-location index, title bars, and final file list. Do not rename an established path merely to satisfy a new template; adapt the document around the real path.

## Required Full Chapter Structure

Use this structure unless the user explicitly requests a smaller document:

1. `## 目录`
2. `## 本章代码定位索引`
3. `## 0. 文件定位`
4. `## 1. 为什么要学习本章`
5. `## 2. 前置概念`
6. `## 3. 学习目标`
7. `## 4. 推荐学习顺序`
8. `## 5. 核心术语表`
9. `## 6. 底层模型`
10. `## 7. 推荐目录结构`
11. `## 8. 编译与运行方式`
12. `## 9. 分节教学与练习`
13. `## 10. API、语法与工具索引`
14. `## 11. 常见错误表`
15. `## 12. 最终小项目`
16. `## 13. 速查表使用说明`
17. `## 14. 最终文件清单`
18. `## 15. 如何转换成个人笔记`
19. `## 16. 必须能回答的问题`
20. `## 17. 最终记忆模型`
21. `## 18. 官方文档阅读清单`

The TOC must list every actual numbered top-level section, every core `9.x` section, and important final-project subsections.

## Stable Core-Section Anchors

Use explicit anchors for every core subsection:

```md
- [9.1 Object lifetime](#section-9-1)

<a id="section-9-1"></a>

### 9.1 Object lifetime
```

Continue through the actual final `9.x` section. Do not depend on complex automatic Chinese-heading slugs. Keep each ID unique and place it immediately before the matching heading.

## Code Location and Structure Rules

- Use `## 本章代码定位索引` to map learning goals to exact real paths or logical snippets.
- Verify every real path against the local filesystem before delivery.
- Mark conceptual examples as `Snippet:` and reusable patterns as `Template:`.
- Never put a `Snippet:` or `Template:` in the real final file list.
- Distinguish:
  - Current repository structure.
  - Chapter document structure.
  - Conceptual snippet structure.
  - Real practice structure.
  - Final mini-project structure.
- Use descriptive directory and file names. Avoid repeatedly using `main.cpp`, `example.cpp`, `demo.cpp`, or `test.cpp` for unrelated concepts.

## C++ Mechanism Layers

Select and explain the layers relevant to each subsection:

- Syntax and grammar.
- Preprocessing and macro expansion.
- Translation-unit boundaries.
- Declaration, definition, linkage, and the One Definition Rule.
- Name lookup and scope.
- Type checking and implicit conversions.
- Overload resolution.
- Template deduction and instantiation.
- Constant evaluation.
- Code generation and object files.
- Static and dynamic linking.
- Runtime control flow.
- Object model and object representation.
- Storage duration and lifetime.
- Ownership, borrowing, aliases, pointers, and references.
- RAII and deterministic destruction.
- Value categories and reference binding.
- Copy and move construction/assignment.
- Allocation, deallocation, and resource release.
- Virtual dispatch and polymorphic destruction.
- Exception guarantees and unwinding.
- Undefined, implementation-defined, unspecified, and erroneous behavior.
- Standard-library contracts and iterator invalidation.
- CMake configuration/generation and build-tool behavior.
- Compiler, linker, debugger, sanitizer, and IDE behavior.

Do not repeat every layer mechanically. Explain the layers that control the current result and explicitly mark important non-applicable layers when omission could cause confusion.

## Section-Specific Mechanism Evidence

Every core `9.x` section must trace at least one concrete evidence chain:

1. Source statement, command, input, or action.
2. Preprocessor/translation-unit effect when relevant.
3. Compiler decisions: lookup, types, conversions, overloads, templates, constants.
4. Object-file and linker effect when relevant.
5. Runtime statements and objects.
6. Storage, lifetime, ownership, aliases, construction, copy/move, allocation, and destruction when relevant.
7. Observed output, diagnostic, crash, sanitizer report, or undefined-behavior risk.
8. Exact violated rule in the incorrect form.
9. Recognition signal in a future project.

Apply a portability test to the prose: if it can move unchanged to another C++ chapter, it is generic filler and must be rewritten.

## Non-Trivial Code Example Requirements

Each non-trivial example must include:

- Correct code.
- Compile/run/test command.
- Expected output or compiler/linker result.
- Line-by-line explanation of mechanism-critical lines.
- Compile-time process.
- Link-time process when relevant.
- Runtime process.
- Object lifetime analysis.
- Ownership analysis when relevant.
- Copy/move/allocation/destruction analysis when relevant.
- Why the result occurs.
- A meaningful contrasting case.
- Wrong code.
- Error category.
- Violated rule.
- Corrected code.
- Recognition method.

Do not use code volume as a substitute for explanation.

## Error Classification

Classify errors precisely:

- Preprocessing error.
- Compile error.
- Link error.
- Runtime failure.
- Undefined behavior.
- Logic error.
- Sanitizer diagnostic.
- Static analyzer warning.
- CMake configuration, generation, or build error.
- Build-tool or toolchain error.

Distinguish the observable diagnostic from the underlying rule. A compiler message is evidence, not the language rule itself.

## Final Mini Project

Open with a natural statement that the project integrates the chapter mechanisms and does not replace core teaching.

Include:

- Goal and scope.
- Why it fits the chapter.
- Verified real structure.
- File responsibilities.
- Complete code.
- Configure/build/run/test commands.
- Expected output or interaction.
- Compile/link/runtime/lifetime flow.
- Common failures and recognition methods.
- Extensions limited to the chapter scope.

Reject the chapter if a core concept appears only in the project or project code outweighs shallow core sections.

## Guide and Cheatsheet Boundary

- A guide teaches first-time understanding and mechanism.
- A cheatsheet supports recall and lookup.
- Include a short note directing readers to `cpp-cheatsheet-writer`.
- Do not embed a standalone cheatsheet unless the user explicitly requests an extra cheatsheet section.
- Do not turn API/tool tables into the main teaching body.

## Mandatory Code Presentation

- Use the HTML title bar plus a normal fenced Markdown block for every major source, CMake, terminal, output, compiler, linker, and sanitizer example.
- Show red, yellow, and green dots.
- Use a verified path or `Snippet:`, `Template:`, `Terminal`, `Output`, or `Error`.
- Keep decoration outside source code.
- Never use raw HTML `<pre><code>` for source.
- Use `cpp`, `cmake`, `bash`, `json`, `txt`, `md`, or `yaml` fences.
- A standalone guide must define all CSS selectors from `assets/macos-code-window-template.md`.

## Research and Verification

- Follow `cpp-source-policy.md`.
- List authoritative sources in the guide and final response.
- Mark inaccessible or unresolved version-sensitive claims `Verification Needed`.
- Report project validation as `PASS` only when an existing in-scope command actually ran without setup, dependency, source, exercise, test, or build-file changes; otherwise report `UNKNOWN`.
- Do not reconfigure CMake, install dependencies, or modify project files to validate a guide.
- Never mark a check `PASS` without reproducible evidence.

## Delivery Rule

Use the evidence-based table:

| 检查项 | 结果 | 证据 |
| --- | --- | --- |
| Replace with a concrete check | PASS / FAIL / UNKNOWN | Exact path, heading, command output, count, diagnostic, or source |

Do not place delivery-gate notes, Codex execution notes, or the final self-check inside the textbook body. Keep them in the final response.
