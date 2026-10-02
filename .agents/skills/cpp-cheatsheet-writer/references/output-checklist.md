# Cheatsheet Output Checklist

Before final delivery, verify every applicable item with concrete evidence.

## Scope and Format

- The output is a cheatsheet, not a full tutorial.
- Scope and exclusions are explicit.
- A long cheatsheet has `## Table of Contents`.
- The TOC matches actual headings.
- Full chapter-only sections are absent.
- No final mini project appears unless explicitly requested.
- One-sentence summaries are accurate and compact.

## Language and Boundaries

- Body text is English.
- Headings, section names, table headers, captions, explanations, examples, commands, outputs, diagnostics, and final responses are English.
- No Chinese characters appear in generated C++ learning materials unless the user explicitly asks for translation work.
- Code, identifiers, filenames, commands, compiler flags, API names, package names, tool names, raw compiler errors, raw linker errors, raw runtime errors, runtime strings, and source comments contain no Chinese characters.
- Syntax, preprocessing, compile time, translation units, linking, runtime, object model, memory model, type system, ownership/lifetime, standard-library, CMake, and toolchain behavior are distinguished when relevant.
- Portable language rules are separated from compiler/platform behavior.

## Tables and Templates

- Syntax/API tables cover the requested scope.
- Comparison tables explain real differences rather than listing names.
- Comparison rows address compile/link/runtime, objects, ownership, lifetime, copy/move, or portability when relevant.
- Every error entry includes wrong code or action, category, diagnostic or symptom, violated rule, cause, correct form, and recognition method.
- Minimal templates are short, semantic, safe to copy, and free of unrelated boilerplate.
- Ownership, lifetime, exception, portability, and toolchain assumptions are stated when relevant.
- CMake/build commands, compiler flags, and sanitizer/debugging commands are included when relevant.
- Toolchain commands and flags match the repository and environment.

## Paths

- Every real path exists locally.
- Real paths match nearby structures.
- Conceptual examples use `Snippet:`.
- Reusable patterns use `Template:`.
- No conceptual label masquerades as a real file.

## Plain Markdown Code Blocks

- Every major code, CMake, terminal, output, compiler, linker, sanitizer, configuration, JSON, YAML, Markdown, and text block uses a plain fenced Markdown block.
- Every major block has a short normal Markdown label immediately before it.
- Every label shows a verified path, `Snippet:`, `Template:`, `Terminal:`, `Output:`, or `Error:`.
- No block uses custom HTML presentation wrappers, colored-dot decorations, custom CSS presentation requirements, or raw HTML `<pre><code>`.
- Fences use only `cpp`, `cmake`, `bash`, `json`, `yaml`, `txt`, or `md` as the opening-fence language identifier.
- Fences do not use attributes.

## Sources and Validation

- Official or authoritative sources are listed.
- Version-sensitive content was verified.
- Unverified content is marked `Verification Needed`.
- Any validation command reported as passed actually ran within task scope and required no setup or project-file changes; otherwise its result is `UNKNOWN`.
- The final response states what was intentionally compressed.
- The final response states what requires full-guide review.
- The final response contains a self-check with `PASS`, `FAIL`, or `UNKNOWN`.
- Every `PASS` cites an exact path, heading, command output, count, diagnostic, or authoritative source.

## Hard-Fail Conditions

Do not deliver while any condition is true:

1. The output is a long tutorial disguised as a cheatsheet.
2. Comparisons do not explain real mechanism differences.
3. Error entries omit required diagnosis fields.
4. Templates are unsafe, verbose, or unrelated to the scope.
5. Compile-time, link-time, runtime, ownership, or lifetime behavior is conflated.
6. Any real-looking path does not exist.
7. Any major block violates the plain Markdown code-block policy.
8. Source code, source comments, cheatsheet prose, headings, table headers, examples, templates, references, or final responses contain Chinese characters.
9. Version-sensitive claims are unsupported and unmarked.
10. Validation was not run but is reported as passed.
