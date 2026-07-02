# Learning Guide Output Checklist

Before final delivery, verify every applicable item with concrete evidence.

## Language and Identity

- Body text is Chinese.
- Code, identifiers, filenames, commands, compiler flags, API names, package names, tool names, raw compiler errors, raw linker errors, raw runtime errors, runtime strings, and source comments contain no Chinese characters.
- The H1 contains the C++ topic, chapter number, and concrete chapter name.
- Directory name, filename, H1, TOC, code-location index, title bars, and final file list use a consistent chapter identity.

## Structure

- `## 目录` exists near the top.
- `## 本章代码定位索引` exists.
- The TOC matches actual headings.
- The TOC lists every core `9.x` subsection.
- Every core `9.x` TOC item uses a matching stable `#section-9-x` target.
- Every core heading has the matching unique `<a id="section-9-x"></a>` immediately before it.
- The guide explains why the chapter should be learned.
- Prerequisites, learning objectives, and learning sequence exist.
- The terminology glossary classifies relevant mechanism layers.
- The underlying model and recommended directory structure exist.
- Compilation and execution methods exist.
- API, syntax, flags, or tool index exists when relevant.
- Common errors, final mini project, cheatsheet usage note, final file list, note-conversion requirements, assessment questions, final memory model, and official reading list exist.

## Mechanism Quality

- Explanations are section-specific rather than reusable filler.
- Syntax and preprocessing are distinguished when relevant.
- Compile-time, translation-unit, object-file, link-time, and runtime behavior are distinguished.
- Declaration, definition, linkage, and ODR behavior are accurate when relevant.
- Type-system behavior is separated from emitted machine/runtime behavior.
- Object model, storage duration, lifetime, and ownership are explained when relevant.
- RAII, value categories, reference binding, copy/move, allocation, and destruction are explained when relevant.
- Template instantiation, overload resolution, virtual dispatch, exception safety, undefined behavior, standard-library contracts, CMake, and toolchain behavior are explained when relevant.
- Every core subsection contains at least one concrete mechanism evidence chain from trigger to observed result.
- The exact violated rule and future recognition signal are present for incorrect forms.

## Code Examples

- Every non-trivial example includes correct code.
- A compile, build, run, or test command is included.
- Expected output or compiler/linker result is included.
- Mechanism-critical lines receive line-by-line explanation.
- Compile-time process is explained.
- Link-time process is explained when relevant.
- Runtime process is explained.
- Object lifetime and ownership are explained when relevant.
- Copy, move, allocation, and destruction are explained when relevant.
- The result is connected to the mechanism.
- A meaningful contrasting case is included.
- Wrong code, error category, violated rule, cause, corrected version, and recognition method are included.
- Error sections distinguish compile-time errors, link-time errors, runtime errors, undefined behavior, sanitizer diagnostics, static analyzer warnings, and CMake configuration/generation/build errors when relevant.

## Paths and Project

- Every real path exists locally.
- Real paths match nearby structures, code-window title bars, the code-location index, and final file list.
- Conceptual examples use `Snippet:` or `Template:`.
- `Snippet:` and `Template:` entries are not listed as real final files.
- The final mini project integrates already-taught mechanisms.
- The final mini project does not replace or outweigh core teaching.
- Every project file has a clear responsibility.

## macOS-Style Code Windows

- Every major code, CMake, terminal, output, compiler, linker, and sanitizer block uses the HTML title bar plus a normal fenced Markdown block.
- Every title bar has red, yellow, and green dots.
- Every title bar shows a verified path, `Snippet:`, `Template:`, `Terminal`, `Output`, or `Error`.
- Decorative elements remain outside the fenced content.
- No source appears inside raw HTML `<pre><code>`.
- Fences use `cpp`, `cmake`, `bash`, `json`, `txt`, `md`, or `yaml` appropriately.
- Standalone CSS defines:
  - `.macos-code-window`
  - `.macos-code-titlebar`
  - `.macos-code-dot`
  - `.macos-code-dot-red`
  - `.macos-code-dot-yellow`
  - `.macos-code-dot-green`
  - `.macos-code-title`
  - `.macos-code-titlebar + pre`
  - `.macos-code-titlebar + pre code`

## Sources and Validation

- Official or authoritative documentation sources are listed.
- Version-sensitive claims were verified.
- Unverified claims are marked `Verification Needed`.
- Any configure/build/test command reported as passed actually ran within task scope and required no setup or project-file changes; otherwise its result is `UNKNOWN`.
- The final response includes an evidence-based self-check table.
- Each self-check result is `PASS`, `FAIL`, or `UNKNOWN`.
- Every `PASS` cites an exact path, heading, command output, file count, diagnostic, or authoritative source.

## Hard-Fail Conditions

Do not deliver while any condition is true:

1. The guide is primarily code, tables, a project, or generic labels rather than teaching.
2. Any core `9.x` section lacks specific mechanism evidence.
3. Compile-time, link-time, runtime, lifetime, or ownership behavior is conflated.
4. A real-looking path does not exist.
5. The final mini project substitutes for core teaching.
6. Any major block violates the macOS code-window policy.
7. Source code or source comments contain Chinese characters.
8. Version-sensitive claims are unsupported and unmarked.
9. Validation was not run but is reported as passed.
