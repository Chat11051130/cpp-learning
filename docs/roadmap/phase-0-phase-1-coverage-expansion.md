# Phase 0 and Phase 1 Coverage Expansion

## 1. Purpose

This audit preserves Chapter 1 and Chapter 2 as existing baseline chapters and defines the corrected Phase 0 and Phase 1 expansion plan.

The purpose is not to delete, replace, downgrade, or rewrite the existing chapters. The purpose is to confirm what they already cover, identify what remains missing or underexpanded, and assign that missing coverage to Chapter 3 through Chapter 8.

The intended learner is coming from JavaScript, TypeScript, Python, and React. The project goal is modern C++ engineering practice, not algorithm practice only. Each chapter should help the learner build runnable, debuggable, testable, maintainable, and eventually resume-ready C++ projects.

## 2. Source Documents Inspected

The following local files were inspected before this plan was written:

| File | Exists | Role in this audit |
| --- | --- | --- |
| `AGENTS.MD` | Yes | Repository rules for English C++ learning materials, official-source preference, and plain Markdown code blocks. |
| `README.md` | Yes | Current project environment summary for Windows, CLion, CMake, MSVC, and Ninja. |
| `CMakeLists.txt` | Yes | Root CMake project and root-visible chapter inclusion. |
| `CMakePresets.json` | Yes | `clion-msvc-debug` and `clion-msvc-release` configure/build/test preset structure. |
| `cmake/compiler-options.cmake` | Yes | Shared C++20, MSVC, and non-MSVC warning/conformance options. |
| `docs/roadmap/modern-cpp-engineering-roadmap.md` | Yes | Current roadmap that needs a Phase 0 and Phase 1 correction section. |
| `chapters/01-preliminaries/learning-guide.md` | Yes | Existing Chapter 1 baseline guide. |
| `chapters/02-objects-types-initialization/learning-guide.md` | Yes | Existing Chapter 2 baseline guide. |
| `chapters/CMakeLists.txt` | Yes | Root-managed chapter subdirectory chain. |

## 3. Official Documentation Checked

The plan is based on these official or authoritative sources:

| Source | Checked topic family |
| --- | --- |
| [cppreference C++ basic concepts](https://en.cppreference.com/w/cpp/language/basic_concepts) | Program text, declarations, definitions, entities, statements, expressions, types, scope, and translation. |
| [cppreference C++ language overview](https://en.cppreference.com/w/cpp/language) | Language topic map for ordering early chapters. |
| [cppreference declarations](https://en.cppreference.com/w/cpp/language/declarations) | Declaration syntax and entity introduction. |
| [cppreference definitions and ODR](https://en.cppreference.com/w/cpp/language/definition) | Definitions and one-definition rule boundaries. |
| [cppreference objects](https://en.cppreference.com/w/cpp/language/object) | Object size, storage duration, lifetime, type, value, and names. |
| [cppreference fundamental types](https://en.cppreference.com/w/cpp/language/types) | Fundamental type categories. |
| [cppreference initialization](https://en.cppreference.com/w/cpp/language/initialization) | Initialization overview. |
| [cppreference default initialization](https://en.cppreference.com/w/cpp/language/default_initialization) | Default initialization behavior. |
| [cppreference copy initialization](https://en.cppreference.com/w/cpp/language/copy_initialization) | Copy initialization and distinction from assignment. |
| [cppreference direct initialization](https://en.cppreference.com/w/cpp/language/direct_initialization) | Direct initialization. |
| [cppreference list initialization](https://en.cppreference.com/w/cpp/language/list_initialization) | List initialization and narrowing boundaries. |
| [cppreference expressions](https://en.cppreference.com/w/cpp/language/expressions) | Expression model. |
| [cppreference statements](https://en.cppreference.com/w/cpp/language/statements) | Statement categories and control flow. |
| [cppreference operator precedence](https://en.cppreference.com/w/cpp/language/operator_precedence) | Operator precedence ordering. |
| [cppreference implicit conversions](https://en.cppreference.com/w/cpp/language/implicit_conversion) | Conversion boundaries. |
| [cppreference value categories](https://en.cppreference.com/w/cpp/language/value_category) | glvalue, prvalue, xvalue, lvalue, and rvalue foundations. |
| [cppreference scope](https://en.cppreference.com/w/cpp/language/scope) | Scope and block scope. |
| [cppreference namespaces](https://en.cppreference.com/w/cpp/language/namespace) | Namespace boundaries. |
| [cppreference functions](https://en.cppreference.com/w/cpp/language/functions) | Function declarations, definitions, parameters, and returns. |
| [cppreference references](https://en.cppreference.com/w/cpp/language/reference) | Reference declarations and binding. |
| [cppreference pointers](https://en.cppreference.com/w/cpp/language/pointer) | Pointer declarations, address-of, dereference, and null pointer value. |
| [cppreference arrays](https://en.cppreference.com/w/cpp/language/array) | Array declarations. |
| [cppreference object lifetime](https://en.cppreference.com/w/cpp/language/lifetime) | Lifetime begin/end boundaries. |
| [cppreference storage duration](https://en.cppreference.com/w/cpp/language/storage_duration) | Automatic, static, thread, and dynamic storage duration. |
| [C++ Core Guidelines ES.20](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#es20-always-initialize-an-object) | Initialize objects. |
| [C++ Core Guidelines ES.23](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#es23-prefer-the--initializer-syntax) | Brace initializer preference. |
| [C++ Core Guidelines ES.46](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#es46-avoid-lossy-narrowing-truncating-arithmetic-conversions) | Avoid narrowing conversions. |
| [CMake `add_subdirectory`](https://cmake.org/cmake/help/latest/command/add_subdirectory.html) | Root-managed subdirectory graph. |
| [CMake `add_executable`](https://cmake.org/cmake/help/latest/command/add_executable.html) | Executable target creation. |
| [CMake `target_compile_features`](https://cmake.org/cmake/help/latest/command/target_compile_features.html) | Target-level C++ standard feature request. |
| [CMake `target_include_directories`](https://cmake.org/cmake/help/latest/command/target_include_directories.html) | Target include paths. |
| [CMake `target_compile_options`](https://cmake.org/cmake/help/latest/command/target_compile_options.html) | Target compile options. |
| [CMake `enable_testing`](https://cmake.org/cmake/help/latest/command/enable_testing.html) | CTest enablement. |
| [CMake `add_test`](https://cmake.org/cmake/help/latest/command/add_test.html) | CTest test registration. |
| [CMake CTest manual](https://cmake.org/cmake/help/latest/manual/ctest.1.html) | Running tests and preset-oriented testing. |
| [Microsoft Learn MSVC warning levels](https://learn.microsoft.com/en-us/cpp/build/reference/compiler-option-warning-level) | `/W4` warning level basis. |
| [Microsoft Learn `/permissive-`](https://learn.microsoft.com/en-us/cpp/build/reference/permissive-standards-conformance) | Standards conformance mode. |
| [Microsoft Learn `/Zc:__cplusplus`](https://learn.microsoft.com/en-us/cpp/build/reference/zc-cplusplus) | Accurate `__cplusplus` macro reporting. |
| [Microsoft Learn `/EH`](https://learn.microsoft.com/en-us/cpp/build/reference/eh-exception-handling-model) | MSVC exception handling model. |

## 4. Existing Chapter 1 Coverage

Chapter 1 should be preserved as the Phase 0 build/toolchain baseline.

It already covers:

- the path from source text to an executable program;
- the role of `main`;
- the difference between source code, compilation, linking, and runtime execution;
- CMake target visibility from the root project;
- MSVC and warning-oriented toolchain behavior;
- compiler, linker, runtime, and CMake diagnostic boundaries;
- a root-visible runnable lab target;
- the expectation that CLion opens `D:/Cpp-fundamental`, not a nested lab folder.

## 5. Existing Chapter 1 Missing or Underexpanded Areas

Chapter 1 does not need to become a language-core chapter. Its missing material should not be forced into Chapter 1.

It only needs an appendix that clarifies:

- it is Phase 0, not all of Phase 1;
- how to build, run, and debug the existing lab;
- how compiler, linker, runtime, CMake, and CTest diagnostics are separated;
- which later chapters cover language topics such as types, functions, scope, references, pointers, and lifetime boundaries.

## 6. Existing Chapter 2 Coverage

Chapter 2 should be preserved as the first Phase 1 language-mechanism baseline.

It already covers:

- objects;
- values;
- variables;
- types;
- declarations and definitions at an introductory level;
- default, copy, direct, and list initialization;
- assignment after initialization;
- fundamental type examples;
- expressions and result values;
- basic implicit conversions and narrowing risk;
- scope and automatic storage duration;
- observation through output and the debugger;
- a root-visible runnable lab target named `chapter02_object_type_inspector`.

## 7. Existing Chapter 2 Missing or Underexpanded Areas

Chapter 2 does not complete all of Phase 1.

The missing or intentionally shallow material includes:

- detailed fundamental type families;
- literals in depth;
- `auto`;
- deeper `const` use;
- operator precedence;
- arithmetic, comparison, logical, compound assignment, increment, and decrement operators in depth;
- detailed implicit conversion behavior;
- value categories in depth;
- statements and control flow;
- basic input with `std::cin`;
- functions, parameters, returns, and call stack;
- namespaces and multi-file preparation;
- arrays, references, pointers, `nullptr`, address-of, dereference, and const pointer boundaries;
- static and dynamic storage duration awareness;
- dangling reference awareness.

These should be covered through Chapter 3 to Chapter 8, not by deleting or rewriting Chapter 2.

## 8. Corrected Phase 0 Scope

Phase 0 is the build, toolchain, and project workflow foundation.

Phase 0 should answer:

- How does source text become an executable?
- What does CMake configure?
- What does CMake generate?
- What does the build step compile and link?
- How does CLion discover a root-visible target?
- What is the difference between compiler diagnostics, linker diagnostics, runtime output, and CTest results?
- How does the learner build, run, and debug one lab without opening a nested folder as a separate project?

Phase 0 should not teach all C++ language basics. It should create the workflow that later chapters use.

## 9. Corrected Phase 1 Scope

Phase 1 is the basic language-core foundation.

Phase 1 should cover:

- source-level program structure;
- statements;
- expressions;
- declarations and definitions;
- objects, values, variables, and types;
- fundamental types and literals;
- initialization and assignment;
- `auto` and `const`;
- operators, precedence, conversions, and value categories;
- control flow and basic I/O;
- functions, parameters, return values, and call stack;
- scope, namespaces, and multi-file preparation;
- arrays, references, pointers, const pointer boundaries, and lifetime risk awareness.

Phase 1 should avoid deep manual memory management, RAII in depth, user-defined constructors and destructors, templates, STL containers in depth, frameworks, and package managers.

## 10. Corrected Chapter Sequence

Use this sequence:

| Chapter | Title | Status |
| --- | --- | --- |
| Chapter 01 | Preliminaries: From Source Text to Executable Program | Preserve as existing Phase 0 baseline. |
| Chapter 02 | Objects, Types, Initialization, and Expressions | Preserve as existing Phase 1 baseline. |
| Chapter 03 | Fundamental Types, Literals, auto, const, and Initialization Details | Add next. |
| Chapter 04 | Operators, Expressions, Conversions, and Value Categories | Add after Chapter 3. |
| Chapter 05 | Statements, Control Flow, and Basic I/O | Add after Chapter 4. |
| Chapter 06 | Functions, Parameters, Return Values, and Call Stack | Add after Chapter 5. |
| Chapter 07 | Scope, Namespaces, and Multi-File Preparation | Add after Chapter 6. |
| Chapter 08 | Arrays, References, Pointers, const, and Lifetime Boundaries | Add after Chapter 7. |

## 11. Topic-to-Chapter Coverage Matrix

Use only these status values: `covered`, `partially covered`, `missing`, `covered but needs appendix`, `delay intentionally`.

Use only these action values: `preserve`, `append clarification`, `add new chapter coverage`, `delay to later phase`.

| Topic | Official basis | Current status | Target chapter | Action | Reason |
| --- | --- | --- | --- | --- | --- |
| main | cppreference basic concepts and main function | covered | Chapter 01 | preserve | Chapter 1 is the right place for the executable entry point and source-to-program story. |
| comments | cppreference language overview | partially covered | Chapter 03 | add new chapter coverage | Comments should be reinforced with source-reading practice but do not need a standalone chapter. |
| statements | cppreference statements | missing | Chapter 05 | add new chapter coverage | Control flow needs a dedicated runnable lab after expression basics. |
| expressions | cppreference expressions | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 introduces expressions; Chapter 4 deepens operators and value categories. |
| declarations | cppreference declarations | partially covered | Chapter 06 | add new chapter coverage | Chapter 2 introduces declarations; functions and multi-file preparation need more detail. |
| definitions | cppreference definitions and ODR | partially covered | Chapter 06 | add new chapter coverage | Function and multi-file work require sharper declaration/definition separation. |
| objects | cppreference objects | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 already establishes object vocabulary. |
| values | cppreference basic concepts and objects | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 already connects values to objects and expressions. |
| types | cppreference basic concepts and fundamental types | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 introduces types; Chapter 3 expands type families. |
| fundamental types | cppreference fundamental types | partially covered | Chapter 03 | add new chapter coverage | Chapter 2 uses fundamental types but does not exhaust their categories. |
| integer types | cppreference fundamental types | missing | Chapter 03 | add new chapter coverage | Integer types need focused representation, range, and signedness discussion. |
| floating-point types | cppreference fundamental types | missing | Chapter 03 | add new chapter coverage | Floating-point behavior needs a separate beginner treatment. |
| bool | cppreference fundamental types | partially covered | Chapter 03 | add new chapter coverage | Chapter 2 uses `bool`; Chapter 3 should cover it deliberately. |
| char | cppreference fundamental types | missing | Chapter 03 | add new chapter coverage | Character types belong with fundamental types and literals. |
| literals | cppreference literals and fundamental types | partially covered | Chapter 03 | add new chapter coverage | Chapter 2 uses literals; Chapter 3 should classify them. |
| initialization | cppreference initialization and Core Guidelines ES.20/ES.23 | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 teaches initialization at a baseline level. |
| default initialization | cppreference default initialization | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 covers the beginner risk; Chapter 3 can deepen details. |
| copy initialization | cppreference copy initialization | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 names the form and distinguishes it from assignment. |
| direct initialization | cppreference direct initialization | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 names the form; Chapter 3 can compare more cases. |
| list initialization | cppreference list initialization and Core Guidelines ES.23 | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 correctly introduces brace initialization and narrowing risk. |
| assignment | cppreference assignment operators | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 separates assignment from initialization. |
| auto | cppreference language overview and declarations | missing | Chapter 03 | add new chapter coverage | `auto` should wait until explicit type and initialization basics are stable. |
| const | cppreference cv-qualified types | partially covered | Chapter 03 | add new chapter coverage | Chapter 2 uses `const`; Chapter 3 should deepen const object rules. |
| operator precedence | cppreference operator precedence | missing | Chapter 04 | add new chapter coverage | Precedence belongs after expressions are introduced. |
| arithmetic operators | cppreference arithmetic operators | partially covered | Chapter 04 | add new chapter coverage | Chapter 2 uses arithmetic; Chapter 4 should cover operator families. |
| comparison operators | cppreference comparison operators | partially covered | Chapter 04 | add new chapter coverage | Chapter 2 uses comparison; Chapter 4 should deepen result and conversion rules. |
| logical operators | cppreference operators | missing | Chapter 04 | add new chapter coverage | Logical operators need expression and control-flow context. |
| compound assignment | cppreference assignment operators | missing | Chapter 04 | add new chapter coverage | Compound assignment should follow basic assignment and arithmetic. |
| increment and decrement | cppreference operators | missing | Chapter 04 | add new chapter coverage | These operators need sequencing and value-category care. |
| implicit conversions | cppreference implicit conversions | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 introduces conversion risk; Chapter 4 deepens rules. |
| static_cast | cppreference explicit conversions | partially covered | Chapter 04 | add new chapter coverage | Chapter 2 uses `static_cast`; Chapter 4 should explain when it is appropriate. |
| narrowing | cppreference list initialization and Core Guidelines ES.46 | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 introduces narrowing; Chapter 4 expands conversion categories. |
| sizeof | cppreference sizeof | partially covered | Chapter 04 | add new chapter coverage | Chapter 2 observes `sizeof`; Chapter 4 can explain expression behavior. |
| value categories | cppreference value categories | partially covered | Chapter 04 | add new chapter coverage | Chapter 2 gives only beginner awareness; Chapter 4 needs a focused treatment. |
| scope | cppreference scope | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 covers block scope; Chapter 7 expands namespace and multi-file scope. |
| block scope | cppreference scope | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 has an introductory block-scope model. |
| namespaces | cppreference namespaces | missing | Chapter 07 | add new chapter coverage | Namespaces should appear with multi-file preparation. |
| basic I/O | cppreference language overview and standard I/O references | missing | Chapter 05 | add new chapter coverage | Output appears earlier, but input/output should become a deliberate topic. |
| std::cout | standard library I/O references | partially covered | Chapter 05 | add new chapter coverage | Earlier chapters use output; Chapter 5 should teach it as part of basic I/O. |
| std::cin | standard library I/O references | missing | Chapter 05 | add new chapter coverage | Input should be introduced after expressions and types are stable. |
| if | cppreference statements | missing | Chapter 05 | add new chapter coverage | Selection statements belong in the control-flow chapter. |
| switch | cppreference statements | missing | Chapter 05 | add new chapter coverage | `switch` belongs with selection statements. |
| while | cppreference statements | missing | Chapter 05 | add new chapter coverage | Loops belong in the control-flow chapter. |
| for | cppreference statements | missing | Chapter 05 | add new chapter coverage | `for` belongs in the control-flow chapter. |
| functions | cppreference functions | missing | Chapter 06 | add new chapter coverage | Function mechanics deserve a dedicated chapter. |
| function declarations | cppreference functions and declarations | partially covered | Chapter 06 | add new chapter coverage | Chapter 2 introduces declarations; Chapter 6 should cover function-specific rules. |
| function definitions | cppreference functions and definitions | partially covered | Chapter 06 | add new chapter coverage | Chapter 6 should connect definitions to calls and linking. |
| parameters | cppreference functions | missing | Chapter 06 | add new chapter coverage | Parameters are central to function call mechanics. |
| return values | cppreference functions | missing | Chapter 06 | add new chapter coverage | Return values connect expressions, initialization, and call stack. |
| call stack | implementation and debugger documentation | missing | Chapter 06 | add new chapter coverage | The call stack is a practical debugging model, not a core standard rule. |
| arrays | cppreference arrays | missing | Chapter 08 | add new chapter coverage | Arrays should wait until types, scope, and functions are stable. |
| references | cppreference references | missing | Chapter 08 | add new chapter coverage | References need lifetime and binding context. |
| pointers | cppreference pointers | missing | Chapter 08 | add new chapter coverage | Pointers should be introduced with strict boundaries and no deep manual allocation. |
| address-of | cppreference pointers | missing | Chapter 08 | add new chapter coverage | Address-of belongs with pointers and object identity. |
| dereference | cppreference pointers | missing | Chapter 08 | add new chapter coverage | Dereference belongs with pointer safety and lifetime boundaries. |
| nullptr | cppreference pointer and literal topics | missing | Chapter 08 | add new chapter coverage | Null pointer value awareness belongs with pointers. |
| const object | cppreference cv-qualified types | partially covered | Chapter 03 | add new chapter coverage | Chapter 2 uses `const`; Chapter 3 should make it systematic. |
| pointer to const | cppreference pointers and cv-qualified types | missing | Chapter 08 | add new chapter coverage | Pointer constness belongs with pointer boundaries. |
| const pointer | cppreference pointers and cv-qualified types | missing | Chapter 08 | add new chapter coverage | Pointer object constness belongs with pointer boundaries. |
| automatic storage duration | cppreference storage duration | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 introduces automatic lifetime; Chapter 8 can expand lifetime risks. |
| static storage duration awareness | cppreference storage duration | missing | Chapter 08 | add new chapter coverage | Awareness is needed, but deep global-state design should wait. |
| dynamic storage duration awareness | cppreference storage duration | missing | Chapter 08 | add new chapter coverage | Awareness is needed, but `new` and `delete` in depth should wait. |
| object lifetime | cppreference lifetime | partially covered | Chapter 08 | add new chapter coverage | Chapter 2 introduces lifetime; Chapter 8 should connect it to references and pointers. |
| dangling reference awareness | cppreference references and lifetime | missing | Chapter 08 | add new chapter coverage | Awareness is essential before deeper ownership topics. |
| translation unit | cppreference basic concepts | partially covered | Chapter 07 | add new chapter coverage | Chapter 1 previews translation; Chapter 7 should connect it to headers and source files. |
| preprocessor | cppreference language overview and preprocessor topics | partially covered | Chapter 07 | add new chapter coverage | Chapter 1 previews translation; Chapter 7 should clarify includes and multi-file structure. |
| include | cppreference preprocessor include and local project headers | partially covered | Chapter 07 | add new chapter coverage | Include mechanics belong with header/source preparation. |
| header/source preview | cppreference declarations and definitions | partially covered | Chapter 07 | add new chapter coverage | Chapter 7 should prepare for multi-file projects without overloading Chapter 1. |
| CMake configure | CMake documentation | covered but needs appendix | Chapter 01 | append clarification | Chapter 1 is the correct place to reinforce configure versus build. |
| CMake generate | CMake documentation | covered but needs appendix | Chapter 01 | append clarification | Chapter 1 should clarify generated buildsystem boundaries. |
| CMake build | CMake documentation | covered but needs appendix | Chapter 01 | append clarification | Chapter 1 should preserve the command workflow. |
| CMake target visibility | CMake add_subdirectory and add_executable | covered but needs appendix | Chapter 01 | append clarification | Root-visible targets are a project-wide rule. |
| Build / Run / Debug workflow | CMake, CTest, CLion workflow | covered but needs appendix | Chapter 01 | append clarification | Chapter 1 should state the workflow policy explicitly. |
| CTest workflow | CMake enable_testing, add_test, and CTest manual | partially covered | Chapter 01 | append clarification | CTest should be introduced as part of root project validation. |
| compiler diagnostics | Microsoft Learn and compiler documentation | covered but needs appendix | Chapter 01 | append clarification | Chapter 1 already frames compiler diagnostics; appendix should preserve boundary. |
| linker diagnostics | Microsoft Learn build reference and local toolchain behavior | covered but needs appendix | Chapter 01 | append clarification | Chapter 1 already frames link diagnostics; appendix should preserve boundary. |
| runtime output | cppreference statements and standard I/O references | covered but needs appendix | Chapter 01 | append clarification | Runtime output is part of the Phase 0 evidence loop. |

## 12. What to Preserve

Preserve:

- existing Chapter 1 content;
- existing Chapter 1 examples and target names;
- existing Chapter 2 content;
- existing Chapter 2 examples and target names;
- root project opening workflow at `D:/Cpp-fundamental`;
- CMake target-local style;
- plain Markdown code-block presentation;
- official-source-backed chapter generation rules.

Do not convert Chapter 1 or Chapter 2 into replacement chapters. Append boundary notes only.

## 13. What to Add Next

Add the missing Phase 1 material through new chapters:

1. Chapter 03: Fundamental Types, Literals, auto, const, and Initialization Details.
2. Chapter 04: Operators, Expressions, Conversions, and Value Categories.
3. Chapter 05: Statements, Control Flow, and Basic I/O.
4. Chapter 06: Functions, Parameters, Return Values, and Call Stack.
5. Chapter 07: Scope, Namespaces, and Multi-File Preparation.
6. Chapter 08: Arrays, References, Pointers, const, and Lifetime Boundaries.

Each new chapter should include a learning guide, a root-visible CMake target, one main runnable lab, and validation commands.

## 14. What Not to Teach Too Early

Delay these topics unless they are mentioned only as future context:

- user-defined constructors and destructors;
- RAII in depth;
- `new` and `delete` in depth;
- smart pointers in depth;
- templates;
- concepts;
- STL containers in depth;
- iterators;
- algorithms;
- operator overloading;
- exceptions in depth;
- virtual dispatch;
- inheritance;
- concurrency;
- frameworks such as Qt, Boost, Unreal Engine, and ROS 2;
- package managers such as vcpkg and Conan in depth;
- install/export CMake packaging.

## 15. Build / Run / Debug Policy

Every future chapter must have:

- one root-visible CMake target;
- one main runnable lab;
- clear Build / Run / Debug instructions;
- CTest registration when appropriate;
- no requirement to open a chapter folder separately in CLion.

The learner opens:

```text
D:/Cpp-fundamental
```

Then selects the chapter target from the root CMake project.

## 16. Future Codex Prompt Policy

Future chapter-generation prompts must:

- search or cite official and authoritative documentation first;
- explain the purpose before the prompt;
- define the chapter boundary;
- define files allowed to modify;
- define files forbidden to modify;
- preserve existing content unless explicitly told otherwise;
- require root-visible CMake integration;
- require validation commands;
- require a final PASS / FAIL / UNKNOWN self-check.

## 17. Final Recommendation

Preserve Chapter 1 as the Phase 0 build/toolchain baseline.

Preserve Chapter 2 as the first Phase 1 language-mechanism baseline.

Add Chapter 3 through Chapter 8 to complete the early Phase 1 coverage. Do not delete, rename, or rewrite Chapter 1 or Chapter 2 to force them to carry the entire Phase 1 scope.

The corrected early-stage learning model is:

```text
Chapter 1 proves the project and toolchain workflow.
Chapter 2 introduces the first object/type/expression model.
Chapter 3 through Chapter 8 complete the early language foundation.
Every chapter remains runnable, debuggable, testable, and visible from the root CMake project.
```
