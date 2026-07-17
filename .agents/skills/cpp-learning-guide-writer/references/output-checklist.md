# Learning Guide Output Checklist

Before final delivery, verify every applicable item with concrete evidence.

## Scope and Structure

- The output is a teaching guide, not a standalone cheatsheet.
- The H1 is specific.
- `## Table of Contents` exists near the top.
- `## Code Artifact Index` exists.
- The TOC matches actual headings.
- Directory name, filename, H1, TOC, code artifact index, title bars, and artifact responsibility matrix use a consistent chapter identity.
- `## 1. Chapter Scope and Technical Boundaries` exists.
- `## 14. Retrieval Practice and Concept Compression` exists.
- `## 15. Artifact Responsibility and Verification Matrix` exists.
- The artifact matrix distinguishes real files, conceptual snippets, terminal commands, expected outputs, diagnostics, and generated artifacts.
- Each real path is verified.
- Each conceptual item is labeled `Snippet:` or `Template:`.

## Language and Boundaries

- Body text is English.
- Headings, section names, table headers, captions, explanations, examples, commands, outputs, diagnostics, and final responses are English.
- No Chinese characters appear in generated C++ learning materials unless the user explicitly asks for translation work.
- Code, identifiers, filenames, commands, compiler flags, API names, package names, tool names, raw compiler errors, raw linker errors, raw runtime errors, runtime strings, and source comments contain no Chinese characters.
- Syntax, preprocessing, compile time, translation units, linking, runtime, object model, memory model, type system, ownership/lifetime, standard-library, CMake, and toolchain behavior are distinguished when relevant.
- Portable language rules are separated from compiler/platform behavior.

## Teaching Quality

- Why the chapter matters is concrete, not motivational filler.
- Prerequisites are connected to chapter mechanisms.
- Learning objectives are verifiable.
- The learning sequence is justified.
- Core terminology includes mechanism-layer classification.
- The underlying model is specific to the chapter.
- Build, run, and debug methods match the repository and toolchain context.
- Core subsections include mechanism evidence chains.
- Each non-trivial example includes compile-time, link-time when relevant, runtime, lifetime, ownership, and error-recognition reasoning.
- The final mini project integrates already-taught mechanisms rather than replacing teaching.
- Retrieval practice includes review questions, compression prompts, error-recognition prompts, and prediction tasks.
- Final assessment questions require mechanism-level answers.
- The final mental model is predictive and usable.
- The official documentation reading list is relevant to the topic.

## Paths and Artifacts

- Every real path exists locally.
- Real paths match nearby structures and code-window title bars.
- Conceptual examples use `Snippet:`.
- Reusable patterns use `Template:`.
- Terminal commands are labeled `Terminal`.
- Expected outputs are labeled `Output`.
- Diagnostics are labeled `Error`.
- No conceptual label masquerades as a real file.

## macOS-Style Code Windows

- Every major code, CMake, terminal, output, compiler, linker, and sanitizer block uses the HTML title bar plus a normal fenced Markdown block.
- Every title bar has red, yellow, and green dots.
- Every title bar shows a verified path, `Snippet:`, `Template:`, `Terminal`, `Output`, or `Error`.
- Decorative elements remain outside fenced content.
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

- Official or authoritative sources are listed.
- Version-sensitive content was verified.
- Unverified content is marked `Verification Needed`.
- Any validation command reported as passed actually ran within task scope and required no setup or project-file changes; otherwise its result is `UNKNOWN`.
- The final response contains a self-check with `PASS`, `FAIL`, or `UNKNOWN`.
- Every `PASS` cites an exact path, heading, command output, count, diagnostic, or authoritative source.

## Hard-Fail Conditions

Do not deliver while any condition is true:

1. The guide is a quick-reference sheet disguised as a chapter.
2. The H1, TOC, code artifact index, or headings disagree.
3. A core subsection lacks a mechanism evidence chain.
4. Compile-time, link-time, runtime, ownership, or lifetime behavior is conflated.
5. The final mini project substitutes for core teaching.
6. Any real-looking path does not exist.
7. Any major block violates the macOS code-window policy.
8. Source code, source comments, guide prose, headings, table headers, examples, templates, references, or final responses contain Chinese characters.
9. Version-sensitive claims are unsupported and unmarked.
10. Validation was not run but is reported as passed.
