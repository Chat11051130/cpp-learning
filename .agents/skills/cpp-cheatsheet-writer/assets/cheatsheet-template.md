# C++ Topic Cheatsheet

Replace the topic name, assumptions, syntax, examples, commands, diagnostics, and references before using this template. Keep the document compact and lookup-oriented.

<style>
.macos-code-window {
  overflow: hidden;
  margin: 16px 0;
  border: 1px solid #30363d;
  border-radius: 12px;
  background: #0d1117;
}

.macos-code-titlebar {
  display: flex;
  align-items: center;
  gap: 8px;
  min-height: 36px;
  padding: 0 12px;
  border-bottom: 1px solid #30363d;
  background: #161b22;
}

.macos-code-dot {
  display: inline-block;
  width: 12px;
  height: 12px;
  flex: 0 0 auto;
  border-radius: 999px;
}

.macos-code-dot-red { background: #ff5f57; }
.macos-code-dot-yellow { background: #ffbd2e; }
.macos-code-dot-green { background: #28c840; }

.macos-code-title {
  margin-left: 8px;
  color: #c9d1d9;
  font-family: ui-monospace, SFMono-Regular, Menlo, Monaco, Consolas, monospace;
  font-size: 13px;
}

.macos-code-titlebar + pre {
  overflow-x: auto;
  margin: 0;
  padding: 16px;
  border-radius: 0 0 12px 12px;
  background: transparent;
}

.macos-code-titlebar + pre code {
  font-family: ui-monospace, SFMono-Regular, Menlo, Monaco, Consolas, monospace;
  font-size: 14px;
}
</style>

## Table of Contents

- [1. Scope and Assumptions](#1-scope-and-assumptions)
- [2. Core Mental Model](#2-core-mental-model)
- [3. One-Sentence Concept Map](#3-one-sentence-concept-map)
- [4. Syntax and API Quick Reference](#4-syntax-and-api-quick-reference)
- [5. Compile-Time and Link-Time Behavior](#5-compile-time-and-link-time-behavior)
- [6. Runtime Behavior](#6-runtime-behavior)
- [7. Ownership, Lifetime, Object Model, and Memory Model Rules](#7-ownership-lifetime-object-model-and-memory-model-rules)
- [8. Similar-Concept Comparison](#8-similar-concept-comparison)
- [9. Error Diagnosis](#9-error-diagnosis)
- [10. Practical Engineering Usage](#10-practical-engineering-usage)
- [11. Minimal Safe Templates](#11-minimal-safe-templates)
- [12. Toolchain Commands](#12-toolchain-commands)
- [13. Debugging Checklist](#13-debugging-checklist)
- [14. Full-Guide Review Triggers](#14-full-guide-review-triggers)
- [15. Official Documentation References](#15-official-documentation-references)

## 1. Scope and Assumptions

State the exact topic, target C++ standard, compiler/toolchain context, what is included, and what is excluded.

## 2. Core Mental Model

State the smallest accurate model needed to use the topic correctly.

## 3. One-Sentence Concept Map

Use one sentence to connect syntax, compile-time behavior, link-time behavior, runtime behavior, and lifetime or ownership when relevant.

## 4. Syntax and API Quick Reference

| Form | Meaning | Layer | Safe Use | Common Trap |
| --- | --- | --- | --- | --- |
| Replace with syntax or API | Replace with precise meaning | syntax / compile time / runtime / library | Replace with safe use | Replace with misuse |

<div class="macos-code-window">
  <div class="macos-code-titlebar">
    <span class="macos-code-dot macos-code-dot-red"></span>
    <span class="macos-code-dot macos-code-dot-yellow"></span>
    <span class="macos-code-dot macos-code-dot-green"></span>
    <span class="macos-code-title">Snippet: minimal syntax example</span>
  </div>

```cpp
#include <iostream>

int main() {
    const int value = 42;
    std::cout << value << '\n';
}
```
</div>

## 5. Compile-Time and Link-Time Behavior

| Item | Compile-Time Rule | Link-Time Rule | Diagnostic Pattern |
| --- | --- | --- | --- |
| Replace with item | Replace with rule | Replace with rule or not applicable | Replace with diagnostic |

## 6. Runtime Behavior

Describe only the runtime behavior needed for lookup. Keep it concrete and short.

## 7. Ownership, Lifetime, Object Model, and Memory Model Rules

| Rule | Applies To | Consequence | Safe Pattern |
| --- | --- | --- | --- |
| Replace with rule | Replace with object, reference, pointer, container, thread, or resource | Replace with consequence | Replace with safe pattern |

## 8. Similar-Concept Comparison

| Concept A | Concept B | Key Difference | Compile/Link Effect | Runtime/Lifetime Effect | Use When |
| --- | --- | --- | --- | --- | --- |
| Replace | Replace | Replace with real difference | Replace | Replace | Replace |

## 9. Error Diagnosis

| Wrong Code or Action | Error Type | Diagnostic or Symptom | Violated Rule | Correct Form | Recognition Method |
| --- | --- | --- | --- | --- | --- |
| Replace | compile time / link time / runtime / undefined behavior / sanitizer / CMake | Replace | Replace | Replace | Replace |

## 10. Practical Engineering Usage

List the practical usage patterns, project boundaries, and review heuristics.

## 11. Minimal Safe Templates

Use `Template:` for reusable patterns and keep each template short.

<div class="macos-code-window">
  <div class="macos-code-titlebar">
    <span class="macos-code-dot macos-code-dot-red"></span>
    <span class="macos-code-dot macos-code-dot-yellow"></span>
    <span class="macos-code-dot macos-code-dot-green"></span>
    <span class="macos-code-title">Template: minimal safe pattern</span>
  </div>

```cpp
#include <memory>

class ResourceOwner {
public:
    explicit ResourceOwner(std::unique_ptr<int> value)
        : value_(std::move(value)) {}

private:
    std::unique_ptr<int> value_;
};
```
</div>

## 12. Toolchain Commands

| Purpose | Command | Expected Result |
| --- | --- | --- |
| Configure | `cmake --preset clion-msvc-debug` | Build files are generated |
| Build | `cmake --build --preset clion-msvc-debug` | Target builds successfully |
| Test | `ctest --preset clion-msvc-debug` | Tests run when a matching preset exists |

## 13. Debugging Checklist

- Identify whether the issue is syntax, compile time, link time, runtime, undefined behavior, or toolchain configuration.
- Check the first meaningful diagnostic, not only the last line.
- Verify object lifetime and ownership before changing control flow.
- Verify that a real path exists before documenting it as a real file.

## 14. Full-Guide Review Triggers

Return to a full guide when the topic requires multi-step mechanism explanation, line-by-line reasoning, project walkthroughs, or extended practice.

## 15. Official Documentation References

| Source | Use |
| --- | --- |
| `https://isocpp.org/` | C++ status and official context |
| `https://en.cppreference.com/` | Language and standard library reference |
| `https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines` | Engineering guidelines |
| `https://learn.microsoft.com/cpp/` | MSVC and Windows toolchain |
| `https://cmake.org/cmake/help/latest/` | CMake behavior |
