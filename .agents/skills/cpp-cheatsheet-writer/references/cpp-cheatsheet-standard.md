# C++ Cheatsheet Standard

Use this standard for standalone modern C++ cheatsheets, quick references, syntax tables, mechanism comparisons, error diagnosis tables, toolchain references, and minimal safe code templates.

## Core Output Principles

- Write a lookup document, not a chapter guide or long tutorial.
- Optimize for fast recall, syntax lookup, mechanism comparison, error diagnosis, and practical project use.
- Keep entries concise but preserve the exact mechanism needed to avoid a wrong mental model.
- State whether a rule belongs to syntax, preprocessing, compile time, translation units, linking, runtime, object model, memory model, type system, ownership/lifetime, standard library, CMake, or toolchain behavior.
- Omit a final mini project unless the user explicitly requests one.

## Language Rules

- Write ordinary body text in Chinese.
- Keep important technical terms in English or introduce Chinese with English in parentheses.
- Keep code, identifiers, filenames, commands, compiler flags, API names, package names, tool names, raw compiler errors, raw linker errors, raw runtime errors, runtime strings, and source comments in English.
- Do not put Chinese characters in source-code blocks or source comments.
- English table headers are allowed when they improve scanning.

## Recommended Structure

For a substantial standalone cheatsheet, use:

1. `## 目录`
2. `## 0. 范围`
3. `## 1. 核心心智模型`
4. `## 2. 一句话概念图`
5. `## 3. 语法与 API 速查`
6. `## 4. 编译期与链接期行为`
7. `## 5. 运行期行为`
8. `## 6. 对象、所有权与生命周期规则`
9. `## 7. 相似概念对比`
10. `## 8. 常见错误诊断`
11. `## 9. 工程使用场景`
12. `## 10. 最小安全模板`
13. `## 11. 工具链命令`
14. `## 12. 调试检查表`
15. `## 13. 需要回到完整指南复习的内容`
16. `## 14. 官方文档`

A short cheatsheet may omit the TOC and irrelevant sections. A long cheatsheet must keep its TOC synchronized with actual headings.

Do not import:

- Full chapter positioning.
- Learning sequence.
- Core `9.x` teaching sections.
- Chapter code-location index.
- Full line-by-line tutorial requirements.
- Mandatory final mini project.
- Final assessment chapter structure.

## Required Content

Prioritize:

- One-sentence concept summaries.
- Syntax patterns.
- Compile-time behavior.
- Link-time behavior.
- Runtime behavior.
- Ownership and lifetime rules.
- Object-model rules.
- Memory-model notes when relevant.
- Standard-library contract notes.
- CMake and build commands.
- Compiler flags.
- Sanitizer and debugging commands.
- Similar-concept comparisons.
- Error diagnosis tables.
- Minimal safe code templates.
- Official documentation notes.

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

1. Wrong code.
2. Error category.
3. Violated rule.
4. Why it fails.
5. Correct code.
6. How to recognize the same error later.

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

## Mandatory Code Presentation

- Use the HTML title bar plus a normal fenced Markdown block for every major source, CMake, terminal, output, compiler, linker, and sanitizer example.
- Show red, yellow, and green dots.
- Use a verified path or `Snippet:`, `Template:`, `Terminal`, `Output`, or `Error`.
- Keep decoration outside source code.
- Never place source in raw HTML `<pre><code>`.
- Use `cpp`, `cmake`, `bash`, `json`, `txt`, `md`, or `yaml`.
- A standalone document must include all CSS selectors from `assets/macos-code-window-template.md`.

## Sources and Uncertainty

- Follow `cpp-source-policy.md`.
- Prefer current authoritative documentation.
- Mark unresolved version-sensitive details as `Verification Needed`.
- List sources in the final response.
- Do not reconfigure CMake, install dependencies, or modify project files to validate a cheatsheet.
- Never mark unexecuted validation as `PASS`.
