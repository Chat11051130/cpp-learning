# C++ Chapter 1: Preliminaries: From Source Text to Executable Program

Generated for this repository and reviewed against the official documentation listed in Section 19.

## Table of Contents

- [Code Artifact Index](#code-artifact-index)
- [1. Chapter Scope and Technical Boundaries](#1-chapter-scope-and-technical-boundaries)
- [2. Why This Chapter Matters](#2-why-this-chapter-matters)
- [3. Prerequisite Contract](#3-prerequisite-contract)
- [4. Learning Objectives](#4-learning-objectives)
- [5. Learning Sequence](#5-learning-sequence)
- [6. Core Terminology and Mechanism Layers](#6-core-terminology-and-mechanism-layers)
- [7. Underlying Execution Model](#7-underlying-execution-model)
- [8. Recommended Practice Structure](#8-recommended-practice-structure)
- [9. Build, Run, and Debug Methods](#9-build-run-and-debug-methods)
- [10. Section-Based Teaching and Practice](#10-section-based-teaching-and-practice)
  - [10.1 C++ source files and the build pipeline](#section-10-1)
  - [10.2 Preprocessing and why #include is not import](#section-10-2)
  - [10.3 Translation units and separate compilation](#section-10-3)
  - [10.4 Declarations, definitions, symbols, and link errors](#section-10-4)
  - [10.5 main, process startup, return value, and observable output](#section-10-5)
  - [10.6 CMake target model in this repository](#section-10-6)
  - [10.7 MSVC, standard mode, warnings, and portability boundaries](#section-10-7)
  - [10.8 Debug and Release presets as learning tools](#section-10-8)
- [11. API, Syntax, Compiler Flag, or Tool Index](#11-api-syntax-compiler-flag-or-tool-index)
- [12. Common Error and Diagnostic Table](#12-common-error-and-diagnostic-table)
- [13. Final Mini Project](#13-final-mini-project)
- [14. Retrieval Practice and Concept Compression](#14-retrieval-practice-and-concept-compression)
- [15. Artifact Responsibility and Verification Matrix](#15-artifact-responsibility-and-verification-matrix)
- [16. Study Note Conversion Requirements](#16-study-note-conversion-requirements)
- [17. Final Assessment Questions](#17-final-assessment-questions)
- [18. Final Mental Model](#18-final-mental-model)
- [19. Official Documentation Reading List](#19-official-documentation-reading-list)

## Code Artifact Index

| Learning Goal | File, Snippet, or Template | Artifact Type | Section |
| --- | --- | --- | --- |
| Preserve the complete teaching chapter | `chapters/01-preliminaries/learning-guide.md` | Real file | All |
| Build the Chapter 1 lab independently | `chapters/01-preliminaries/labs/toolchain-reporter/CMakeLists.txt` | Real file | 9, 10.6, 10.8, 13 |
| Provide the runtime entry point | `chapters/01-preliminaries/labs/toolchain-reporter/src/main.cpp` | Real file | 10.1, 10.5, 13 |
| Declare compiler-environment reporting behavior | `chapters/01-preliminaries/labs/toolchain-reporter/include/chapter01/compiler_environment_report.hpp` | Real file | 10.2, 10.4, 13 |
| Define compiler-environment reporting behavior | `chapters/01-preliminaries/labs/toolchain-reporter/src/compiler_environment_report.cpp` | Real file | 10.3, 10.4, 10.7, 13 |
| Declare build-configuration reporting behavior | `chapters/01-preliminaries/labs/toolchain-reporter/include/chapter01/build_configuration_snapshot.hpp` | Real file | 10.2, 10.4, 13 |
| Define build-configuration reporting behavior | `chapters/01-preliminaries/labs/toolchain-reporter/src/build_configuration_snapshot.cpp` | Real file | 10.3, 10.8, 13 |
| Build and test the lab | `Terminal` | Command | 9, 13, 15 |
| Interpret a successful report | `Output` | Expected output shape | 9, 13 |
| Recognize unresolved external symbols | `Error: linker` | Diagnostic | 10.4, 12 |
| Represent the source-to-executable pipeline | `Snippet: translation pipeline` | Conceptual snippet | 7, 10.1 |
| Represent an invalid include/import substitution | `Snippet: include is not import` | Conceptual snippet | 10.2 |
| Represent duplicate definitions | `Snippet: duplicate definition in a header` | Conceptual snippet | 10.4 |

## 1. Chapter Scope and Technical Boundaries

This chapter explains how a small C++20 program becomes an executable program in this repository. The focus is the path from source text to build system target to compiler invocation to linker output to runtime process.

- Covered topics: the high-level purpose of C++, procedural programming, object-oriented programming, generic programming, compilation, preprocessing, source files, header files, translation units, object files, linking, executable files, `main`, diagnostics, CMake targets, Ninja, CLion presets, MSVC conformance flags, Debug and Release configuration boundaries.
- Explicit exclusions: classes, RAII, templates, standard-library containers, smart pointers, move semantics, concurrency, modules, frameworks, package managers, and deep debugger workflows. They are future milestones, not Chapter 1 material.
- Required prior knowledge: basic command-line navigation, plain text files, directories, and the idea that one program can be built from more than one file.
- C++ standard level: this repository requests C++20. The verified current published ISO C++ standard is C++23, while C++26 work is still in progress. This chapter teaches the repository's C++20 baseline and marks broader standard-status facts with their documentation source.
- Toolchain context: the repository is designed for Windows, CLion, CMake 3.25+, Ninja, and an MSVC toolchain. Ordinary PowerShell may not have `cl.exe` or `ninja.exe` in `PATH`.
- Mechanism boundaries: syntax, preprocessing, compile time, translation unit, link time, runtime, object lifetime, standard library, build system, and toolchain behavior are treated as separate layers.

## 2. Why This Chapter Matters

C++ is often confusing at the start because the visible code is only one layer. A header can be included without generating a compiled object file by itself. A source file can compile successfully and still fail at link time. A program can build successfully and still have runtime behavior that depends on compile-time macros, build type, and compiler mode.

This chapter matters because it gives you a diagnostic map. When a C++ build fails, you should ask which layer failed before changing code. A syntax error, missing declaration, duplicate definition, missing object file, wrong CMake target, and wrong compiler mode are different problems even when they all appear as "the build failed" in an IDE.

C++ supports multiple programming styles. Procedural programming organizes behavior around functions and execution steps. Object-oriented programming later organizes state, behavior, and lifetime around types and objects. Generic programming later uses templates and the standard library to write type-parameterized code. Chapter 1 does not teach those paradigms in depth; it builds the source, build, and runtime model needed before studying them.

## 3. Prerequisite Contract

| Prerequisite | Required Understanding | Why It Matters Here |
| --- | --- | --- |
| Files and directories | You can identify a source file, header file, build file, and generated build directory. | C++ build errors often name one path while the real cause is in another path. |
| Terminal commands | You can run a command from the repository root and read the first failing line. | CMake, compiler, linker, and CTest diagnostics are command outputs. |
| Basic functions | You know that a function has a name, parameters, a body, and a return type. | The difference between declaration and definition is central to linking. |
| Basic variables and strings | You can read simple local variables and output statements. | The lab prints compile-time configuration through runtime output. |
| No required JavaScript assumptions | You know that JavaScript or TypeScript `import` loads modules according to that platform's rules. | C++ `#include` is preprocessing-time text inclusion, not the same mechanism. |

## 4. Learning Objectives

By the end of this chapter, you should be able to:

- Explain why C++ is normally compiled into object files and linked into an executable.
- Predict whether a mistake belongs to preprocessing, compile time, link time, runtime, CMake configuration, CMake generation, or CMake build.
- Trace how a `.cpp` file plus included headers becomes a translation unit.
- Distinguish a declaration in a header from a definition in a source file.
- Explain why `#include` does not behave like JavaScript or TypeScript `import`.
- Build and run the Chapter 1 `toolchain-reporter` lab.
- Read the lab output as compile-time and toolchain-dependent information.
- Explain why Debug and Release settings are build configuration choices, not runtime choices.

## 5. Learning Sequence

The chapter moves in the same order as the build pipeline:

1. Start with source files and headers because they are the files you edit.
2. Study preprocessing because `#include` changes the text that the compiler sees.
3. Study translation units because each `.cpp` file is compiled independently.
4. Study declarations, definitions, symbols, and linking because multi-file C++ depends on that contract.
5. Study `main` and runtime output because the executable has one hosted entry point.
6. Study CMake targets because this repository does not call the compiler by hand.
7. Study MSVC flags and warnings because toolchain mode changes diagnostics and macros.
8. Study Debug and Release because build configuration changes compiled code and diagnostics.

This order reduces a common misconception: the compiler, linker, runtime process, and build system do not solve the same problem.

## 6. Core Terminology and Mechanism Layers

| Term | Definition | Mechanism Layer | Why It Matters |
| --- | --- | --- | --- |
| Source file | A file such as `src/main.cpp` that is compiled as a primary input. | Build system, translation unit | CMake lists source files in targets; each listed `.cpp` can produce object code. |
| Header file | A file such as `compiler_environment_report.hpp` intended to be included by source files. | Preprocessing, declarations | Headers usually declare interfaces used by more than one translation unit. |
| Preprocessing | The phase that handles directives such as `#include` before ordinary parsing. | Preprocessing | It explains why including a header is text inclusion. |
| Translation unit | The source file after preprocessing, treated as one unit of compilation. | Compile time | Link errors are often caused by mismatched translation units. |
| Declaration | A statement that introduces a name and type information. | Compile time | A caller can compile when it has a declaration. |
| Definition | A declaration that fully provides the entity, such as a function body. | Compile-time language rule; link-time symbol resolution when externally referenced | The compiler must see whether a declaration is also a definition, and the linker needs definitions for referenced external symbols. |
| Object file | Compiler output for one translation unit. | Link time, toolchain | Object files are linked into the final executable. |
| Linker | The tool that combines object files and libraries into a program image. | Link time | Missing or duplicate definitions surface here. |
| Executable | The runnable program produced by linking. | Runtime, toolchain | Runtime output starts only after a successful build. |
| CMake target | A logical build unit such as `chapter01_toolchain_reporter`. | Build system | Compile features, include paths, definitions, and sources attach to targets. |
| Preset | A named CMake configure, build, or test setting. | Build system, tooling | CLion can use root presets for Debug and Release workflows. |
| Diagnostic | A compiler, linker, CMake, runtime, or test message. | Toolchain | The category tells you where to look first. |

## 7. Underlying Execution Model

**Snippet:** translation pipeline

```txt
source files and headers
  -> preprocessing
  -> translation units
  -> parsing, name lookup, type checking, and code generation
  -> object files
  -> linking
  -> executable program image
  -> process startup
  -> main
  -> runtime output and return code
```

The model is intentionally layered. A header file is not automatically a separately compiled unit. It contributes text to any source file that includes it. A source file becomes a translation unit after preprocessing. A compiled translation unit can contribute symbols to an object file. The linker combines object files and libraries. The operating system starts the executable, then the hosted C++ program enters `main`.

## 8. Recommended Practice Structure

Keep the chapter guide, lab build file, headers, and source files separate. The guide explains the mechanism; the lab lets you build and inspect it.

**Structure:**

```txt
chapters/
  01-preliminaries/
    learning-guide.md
    labs/
      toolchain-reporter/
        CMakeLists.txt
        include/
          chapter01/
            build_configuration_snapshot.hpp
            compiler_environment_report.hpp
        src/
          build_configuration_snapshot.cpp
          compiler_environment_report.cpp
          main.cpp
```

Use the root project files to understand the repository baseline:

- `CMakeLists.txt` defines project `cpp_fundamental`, requests C++20, disables extensions, creates `cpp_fundamental_app`, enables testing, and adds `tests`.
- `cmake/compiler-options.cmake` defines target-level compiler options through `cpp_fundamental_options`.
- `CMakePresets.json` defines `clion-msvc-debug` and `clion-msvc-release`.
- `tests/CMakeLists.txt` currently contains a placeholder comment only.

## 9. Build, Run, and Debug Methods

The Chapter 1 lab is independently buildable, so it does not require a root `CMakeLists.txt` edit.

**Terminal:**

```bash
cmake -S chapters/01-preliminaries/labs/toolchain-reporter -B out/build/chapter01-toolchain-reporter
cmake --build out/build/chapter01-toolchain-reporter
ctest --test-dir out/build/chapter01-toolchain-reporter --output-on-failure
```

If the CLion/MSVC environment is active and the root presets are usable, the root project can also be checked with:

**Terminal:**

```bash
cmake --preset clion-msvc-debug
cmake --build --preset clion-msvc-debug
ctest --preset clion-msvc-debug
```

The lab output should have this shape. Exact compiler-family text and macro numbers depend on compiler mode and flags.

**Output:**

```txt
Compiler environment report
__cplusplus: 202002
Standard interpretation: C++20 language mode is reported by __cplusplus.
Compiler family: MSVC family compiler detected through _MSC_VER.
Boundary: This report is compiled from predefined macros and target compile options.

Build configuration snapshot
CMake configuration: Debug
Configuration category: Debug-like
Boundary: This snapshot comes from CMake target_compile_definitions at compile time.
```

When debugging build failures, classify the first failing layer:

- CMake configuration: CMake cannot read project files, find a generator, or configure the build tree.
- CMake generation: CMake accepts configuration inputs but cannot generate build rules.
- CMake build: the native build tool runs and a compiler or linker step fails.
- Compile time: one translation unit fails parsing, name lookup, type checking, or code generation.
- Link time: compiled object files cannot be combined because symbols are missing or duplicated.
- Runtime: the executable starts but exits incorrectly, prints unexpected output, or fails during execution.

## 10. Section-Based Teaching and Practice

<a id="section-10-1"></a>

### 10.1 C++ source files and the build pipeline

**Concrete conclusion:** A C++ source file is not the final program; it is one build input that must pass preprocessing, compilation, object generation, linking, and runtime startup before you see output.

**Problem solved:** This section prevents treating a `.cpp` file as if it were interpreted directly.

**Technical significance:** C++ gives strong ahead-of-time checking and efficient native code, but that power comes with separate build stages and stage-specific diagnostics.

**Boundary classification:** syntax, preprocessing, compile time, translation unit, link time, runtime, object lifetime, standard library, build system, toolchain.

**Mechanism trace:** CMake lists `src/main.cpp` in `add_executable`. The preprocessor expands the included headers. The compiler parses the resulting translation unit, checks names and types, and emits object code. The linker combines that object file with the object files for the reporting functions. The executable starts and enters `main`.

**File:** `chapters/01-preliminaries/labs/toolchain-reporter/src/main.cpp`

```cpp
#include "chapter01/build_configuration_snapshot.hpp"
#include "chapter01/compiler_environment_report.hpp"

#include <iostream>

int main()
{
    const chapter01::CompilerEnvironmentReport environmentReport =
        chapter01::captureCompilerEnvironmentReport();
    const chapter01::BuildConfigurationSnapshot configurationSnapshot =
        chapter01::captureBuildConfigurationSnapshot();

    chapter01::writeCompilerEnvironmentReport(std::cout, environmentReport);
    std::cout << '\n';
    chapter01::writeBuildConfigurationSnapshot(std::cout, configurationSnapshot);

    return 0;
}
```

**Line-by-line explanation:** The first two includes bring declarations for the lab functions and structs into the translation unit. `<iostream>` declares `std::cout`. `int main()` defines the hosted program entry point. The two local `const` objects receive reports from functions defined in other source files. The write functions send text to `std::cout`. `return 0` reports successful completion to the environment.

**Compile-time process:** The compiler must see declarations for `chapter01::CompilerEnvironmentReport`, `chapter01::BuildConfigurationSnapshot`, and the four called functions. It does not need the function bodies while compiling `main.cpp`; declarations are enough for type checking calls.

**Link process:** The linker must later find definitions for `captureCompilerEnvironmentReport`, `captureBuildConfigurationSnapshot`, `writeCompilerEnvironmentReport`, and `writeBuildConfigurationSnapshot` in the object files built from the other source files.

**Runtime process:** The process enters `main`, constructs two automatic local objects from returned report values, writes two report sections to standard output, then returns success.

**Object lifetime and ownership:** `environmentReport` and `configurationSnapshot` have automatic storage duration. Their lifetimes begin after initialization and end when `main` returns. They own their contained `std::string` members; no raw resource ownership is exposed.

**Copying, moving, allocation, and destruction:** Return value optimization or move construction may be used for the returned structs. Their `std::string` members may allocate dynamically. Destructors run automatically at the end of `main`.

**Why this result occurs:** Runtime output exists only after the build pipeline creates an executable and the operating system starts it.

**Contrasting case:** A scripting workflow may parse and execute a file directly. This lab instead produces native object files and links them before any runtime output can occur.

**Common mistake, violated rule, and correction:** Compiling only `main.cpp` can produce link errors because declarations are present but definitions from the other source files are not linked. The correction is to build the CMake target, not a single source file by hand. Recognize this by messages such as `unresolved external symbol` or `undefined reference`.

**Relationship to real project work:** Multi-file C++ projects use build targets to ensure all required source files and include paths participate in the same build.

**Final local mental model:** A `.cpp` file is one contributor to a program; the executable appears only after all required translation units compile and link.

<a id="section-10-2"></a>

### 10.2 Preprocessing and why #include is not import

**Concrete conclusion:** `#include` is preprocessing-time source inclusion; it is not a JavaScript or TypeScript module import.

**Problem solved:** This section prevents expecting `#include` to load a compiled module, create a namespace object, or run code.

**Technical significance:** Header inclusion is the mechanism that lets separate translation units see the same declarations, but careless header contents can also duplicate definitions.

**Boundary classification:** syntax, preprocessing, translation unit, compile time, build system.

**Mechanism trace:** The preprocessor sees `#include "chapter01/compiler_environment_report.hpp"`, searches include directories supplied by CMake, and replaces the directive with the contents of the header. After that replacement, the compiler parses the translation unit.

**File:** `chapters/01-preliminaries/labs/toolchain-reporter/include/chapter01/compiler_environment_report.hpp`

```cpp
#pragma once

#include <iosfwd>
#include <string>

namespace chapter01 {

struct CompilerEnvironmentReport
{
    long long standardMacro;
    std::string standardInterpretation;
    std::string compilerFamily;
    std::string compileTimeBoundary;
};

CompilerEnvironmentReport captureCompilerEnvironmentReport();

void writeCompilerEnvironmentReport(
    std::ostream& outputStream,
    const CompilerEnvironmentReport& environmentReport
);

} // namespace chapter01
```

**Line-by-line explanation:** `#pragma once` prevents repeated inclusion of this header within one translation unit on supported compilers. `<iosfwd>` forward-declares stream types needed for declarations. `<string>` is required because the struct has `std::string` members. The namespace groups Chapter 1 names. The struct definition is needed by callers because callers create and pass complete report objects. The function declarations allow calls without putting function bodies in the header.

**Compile-time process:** After inclusion, `main.cpp` can parse the struct type and check function calls. The compiler still does not see the bodies of the declared functions in this header.

**Link process:** Linking becomes relevant later because a declaration without a matching linked definition is incomplete for the whole program.

**Runtime process:** Including a header has no runtime behavior by itself. It does not execute the header.

**Object lifetime and ownership:** The header declares object layout for `CompilerEnvironmentReport`. Actual object lifetimes begin only when code constructs objects at runtime.

**Copying, moving, allocation, and destruction:** No copy, move, allocation, or destruction happens during inclusion. Those operations occur when objects are created and used.

**Why this result occurs:** C++ preprocessing transforms the source text before ordinary compilation. A JS or TS `import` belongs to a different language and platform model.

**Snippet:** include is not import

```cpp
import "chapter01/compiler_environment_report.hpp";
```

**Contrasting case:** The snippet above is not a valid replacement for this repository's ordinary header inclusion workflow. C++20 has modules and header units, but this lab does not configure `compiler_environment_report.hpp` as an importable header unit. Therefore, this line belongs to a different language and build-system mechanism and should not be used as a substitute for `#include` here.

**Common mistake, violated rule, and correction:** Replacing `#include` with an unconfigured `import` statement crosses from ordinary preprocessing into the separate module and header-unit mechanism. Keep the header include and let CMake provide the include directory. Recognize this class of issue when the compiler rejects the line before any linking happens.

**Relationship to real project work:** Headers are interface surfaces. They should usually expose declarations and small type definitions, not arbitrary implementation bodies.

**Final local mental model:** `#include` pastes declarations into the current translation unit before compilation.

<a id="section-10-3"></a>

### 10.3 Translation units and separate compilation

**Concrete conclusion:** Each `.cpp` file listed in the target is compiled as its own translation unit, then linked with the others.

**Problem solved:** This section explains why one source file can compile without seeing another source file's body, while the final program still depends on that body existing somewhere in the target.

**Technical significance:** Separate compilation keeps builds scalable and lets headers define contracts between implementation files.

**Boundary classification:** preprocessing, translation unit, compile time, object file, link time, build system.

**Mechanism trace:** CMake gives the compiler three source files. Each file includes the headers it needs. Each preprocessed source becomes a translation unit. The compiler emits one object file per source. The linker combines all three object files into one executable.

**File:** `chapters/01-preliminaries/labs/toolchain-reporter/CMakeLists.txt`

```cmake
add_executable(chapter01_toolchain_reporter
    src/main.cpp
    src/compiler_environment_report.cpp
    src/build_configuration_snapshot.cpp
)
```

**Line-by-line explanation:** `add_executable` creates a logical executable target. The three listed source files are implementation inputs for the target. The header files are not listed here because they are reached through include directives.

**Compile-time process:** The compiler can compile `compiler_environment_report.cpp` without parsing `build_configuration_snapshot.cpp`. The declarations in headers are the shared contract.

**Link process:** The linker sees object files from all listed source files. Calls from `main.cpp` can bind to definitions emitted from the other two source files.

**Runtime process:** Runtime does not know about translation units. It runs the linked executable image.

**Object lifetime and ownership:** Translation units are compile-time units, not runtime objects. Object lifetimes belong to values created when the executable runs.

**Copying, moving, allocation, and destruction:** Separate compilation does not itself copy or destroy C++ objects. It produces object code.

**Why this result occurs:** C++ is designed so independently compiled units can be combined later, provided declarations and definitions obey the language and linkage rules.

**Contrasting case:** If `src/compiler_environment_report.cpp` is removed from the target, `main.cpp` can still compile, but the final link can fail because the function definitions are absent.

**Common mistake, violated rule, and correction:** Assuming an included header automatically builds its matching `.cpp` file violates the build-system boundary. Add the needed `.cpp` file to the CMake target. Recognize this when compilation succeeds but linking fails.

**Relationship to real project work:** Large C++ applications depend on headers to stabilize boundaries between independently compiled implementation files.

**Final local mental model:** Headers share declarations; CMake source lists decide which implementation files become object files.

<a id="section-10-4"></a>

### 10.4 Declarations, definitions, symbols, and link errors

**Concrete conclusion:** A declaration lets code compile; a definition lets linked code run.

**Problem solved:** This section separates "the compiler knows the name" from "the linker found the implementation."

**Technical significance:** Most early multi-file C++ errors become understandable once declarations, definitions, symbols, and object files are separated.

**Boundary classification:** compile time, translation unit, link time, symbol resolution, build system.

**Mechanism trace:** The header declares `captureCompilerEnvironmentReport`. The source file defines it. `main.cpp` calls it. The compiler accepts the call because the declaration is visible. The linker resolves the call because the definition is present in a linked object file.

**File:** `chapters/01-preliminaries/labs/toolchain-reporter/include/chapter01/compiler_environment_report.hpp`

```cpp
CompilerEnvironmentReport captureCompilerEnvironmentReport();
```

**File:** `chapters/01-preliminaries/labs/toolchain-reporter/src/compiler_environment_report.cpp`

```cpp
CompilerEnvironmentReport captureCompilerEnvironmentReport()
{
    const long long detectedStandardMacro = readStandardMacro();

    return CompilerEnvironmentReport{
        detectedStandardMacro,
        interpretStandardMacro(detectedStandardMacro),
        detectCompilerFamily(),
        "This report is compiled from predefined macros and target compile options."
    };
}
```

**Line-by-line explanation:** The header line declares the return type, name, and parameters. The source file repeats the same function signature and supplies the body. The local variable stores the `__cplusplus` macro read from the current compiler mode. The returned struct initializes all four members.

**Compile-time process:** A caller checks that the function exists as a declaration and that the returned type matches the local object being initialized.

**Link process:** The function definition produces a symbol in the object file for `compiler_environment_report.cpp`. A call from `main.cpp` produces a reference. The linker matches the reference to the definition.

**Runtime process:** At runtime, control transfers to the function body, builds the report object, and returns it to the caller.

**Object lifetime and ownership:** `detectedStandardMacro` is an automatic local object. The returned report owns its strings. Lifetimes are ordinary automatic and returned-object lifetimes; no manual resource release is present.

**Copying, moving, allocation, and destruction:** Returning the struct may use return value optimization. `std::string` construction may allocate. Destruction is automatic.

**Why this result occurs:** C++ separates type checking from final symbol resolution across translation units.

**Snippet:** duplicate definition in a header

```cpp
CompilerEnvironmentReport captureCompilerEnvironmentReport()
{
    return CompilerEnvironmentReport{};
}
```

**Contrasting case:** Putting a non-inline function body like the snippet above in a header included by multiple source files can create multiple external definitions. That is a link-time problem, not a preprocessing convenience.

**Error:** linker

```txt
error LNK2019: unresolved external symbol
```

**Common mistake, violated rule, and correction:** A declaration without any linked definition violates the whole-program requirement that referenced external functions must be defined. Add the defining `.cpp` file to the target or provide the missing definition. Recognize this by link diagnostics after successful compilation.

**Relationship to real project work:** Header/source separation lets project teams change implementation without forcing every caller to know the function body.

**Final local mental model:** The compiler needs declarations; the linker needs definitions.

<a id="section-10-5"></a>

### 10.5 main, process startup, return value, and observable output

**Concrete conclusion:** In a hosted C++ program, `main` is the designated entry point, and its returned `int` becomes the process success or failure signal.

**Problem solved:** This section explains where execution begins and why printed output belongs to runtime, not compile time.

**Technical significance:** Build success means the executable exists. Program success means the executable starts, runs `main`, and returns the intended code.

**Boundary classification:** runtime, process startup, standard library I/O, object lifetime, compile time for signature checking.

**Mechanism trace:** The operating system starts the executable. The C++ runtime enters `main`. `main` creates report objects, writes to `std::cout`, and returns `0`.

**File:** `chapters/01-preliminaries/labs/toolchain-reporter/src/main.cpp`

```cpp
int main()
{
    const chapter01::CompilerEnvironmentReport environmentReport =
        chapter01::captureCompilerEnvironmentReport();
    const chapter01::BuildConfigurationSnapshot configurationSnapshot =
        chapter01::captureBuildConfigurationSnapshot();

    chapter01::writeCompilerEnvironmentReport(std::cout, environmentReport);
    std::cout << '\n';
    chapter01::writeBuildConfigurationSnapshot(std::cout, configurationSnapshot);

    return 0;
}
```

**Line-by-line explanation:** `int main()` is the hosted entry function. The first local object captures compiler macro information. The second local object captures build-configuration information. The writer functions produce observable output. `return 0` communicates successful completion.

**Compile-time process:** The compiler checks that `main` returns `int`, called functions are declared, and `std::cout` can bind to the writer functions' `std::ostream&` parameter.

**Link process:** The call sites must resolve to definitions in linked object files. The standard library I/O support is linked according to the toolchain's normal runtime library model.

**Runtime process:** Output is written in call order. The newline separates report sections. After `return 0`, automatic local objects are destroyed and the process exits successfully.

**Object lifetime and ownership:** Both local report objects live until the end of `main`. The stream object `std::cout` is owned by the standard library runtime, not by this program.

**Copying, moving, allocation, and destruction:** The report objects may hold dynamically allocated string storage. They clean up automatically when their destructors run.

**Why this result occurs:** `main` is where runtime behavior begins for this hosted program. Build-time macros influence the report content, but printing happens only during execution.

**Contrasting case:** A compile-time error prevents `main` from ever running. A link-time error prevents the executable from being produced. A runtime error occurs after the executable starts.

**Common mistake, violated rule, and correction:** Writing `void main()` violates the portable hosted C++ requirement for `main` forms. Use `int main()` or `int main(int argc, char* argv[])`. Recognize this by compiler diagnostics about the entry point signature.

**Relationship to real project work:** Tests, command-line tools, and applications all need a clear entry point and meaningful exit codes.

**Final local mental model:** Build tools create the executable; `main` creates the program's first user-visible behavior.

<a id="section-10-6"></a>

### 10.6 CMake target model in this repository

**Concrete conclusion:** This repository uses CMake targets to attach sources, include paths, compile features, compile definitions, and compiler options to a logical build unit.

**Problem solved:** This section prevents editing compiler commands by hand or relying on global flags when the project already has target-based conventions.

**Technical significance:** Target-based CMake makes dependencies and requirements explicit and local to the program that needs them.

**Boundary classification:** build system, CMake configuration, CMake generation, compile time, link time, toolchain.

**Mechanism trace:** CMake reads `CMakeLists.txt`, creates a target, records its sources and usage requirements, generates native build rules, and then the native build tool invokes the compiler and linker.

**File:** `chapters/01-preliminaries/labs/toolchain-reporter/CMakeLists.txt`

```cmake
add_executable(chapter01_toolchain_reporter
    src/main.cpp
    src/compiler_environment_report.cpp
    src/build_configuration_snapshot.cpp
)

target_compile_features(chapter01_toolchain_reporter
    PRIVATE
        cxx_std_20
)

set_target_properties(chapter01_toolchain_reporter
    PROPERTIES
        CXX_EXTENSIONS OFF
)

target_include_directories(chapter01_toolchain_reporter
    PRIVATE
        include
)
```

**Line-by-line explanation:** `add_executable` defines the logical target and implementation files. `target_compile_features` requests C++20 features for this target. `CXX_EXTENSIONS OFF` asks CMake to avoid compiler extension modes where supported. `target_include_directories` lets includes such as `"chapter01/compiler_environment_report.hpp"` resolve through the lab's `include` directory.

**Compile-time process:** Generated build rules pass include paths, language-standard settings, and compile options to compiler invocations.

**Link process:** The target's compiled source files are linked into the executable associated with `chapter01_toolchain_reporter`.

**Runtime process:** CMake does not run the program during the build unless a test or custom command asks it to. CTest runs the program during testing.

**Object lifetime and ownership:** CMake targets are build-system objects, not C++ runtime objects. They have no C++ lifetime.

**Copying, moving, allocation, and destruction:** These are not CMake target concepts. They apply to C++ objects after compilation and execution.

**Why this result occurs:** CMake models build requirements declaratively. The native generator turns that model into compiler and linker invocations.

**Contrasting case:** Setting global compiler flags can affect unrelated targets. The lab uses target-local requirements so Chapter 1 does not silently change other repository builds.

**Common mistake, violated rule, and correction:** Adding a header directory to an IDE setting but not to CMake violates the repository's build-source-of-truth convention. Put include directories on the CMake target. Recognize this when the IDE can navigate a header but command-line CMake builds fail to find it.

**Relationship to real project work:** Modern C++ projects are maintained through build targets, not individual manual compiler invocations.

**Final local mental model:** In this repository, if a source, include path, compile feature, or definition matters to a program, attach it to the target that builds the program.

<a id="section-10-7"></a>

### 10.7 MSVC, standard mode, warnings, and portability boundaries

**Concrete conclusion:** Compiler mode and warning settings are toolchain controls; they influence diagnostics and macros, but they are not the same as the C++ standard itself.

**Problem solved:** This section prevents confusing "MSVC accepted it" with "portable C++20 guarantees it."

**Technical significance:** A learning repository should make compiler behavior visible enough to catch mistakes early and separate implementation behavior from portable rules.

**Boundary classification:** toolchain, compiler mode, compile time, diagnostics, portability, CMake target properties.

**Mechanism trace:** The lab requests C++20 through CMake. For MSVC, it also applies `/W4`, `/permissive-`, `/Zc:__cplusplus`, and `/EHsc` to the target. The source reads `__cplusplus` and compiler-family macros at compile time.

**File:** `chapters/01-preliminaries/labs/toolchain-reporter/CMakeLists.txt`

```cmake
if(MSVC)
    target_compile_options(chapter01_toolchain_reporter
        PRIVATE
            /W4
            /permissive-
            /Zc:__cplusplus
            /EHsc
    )
else()
    target_compile_options(chapter01_toolchain_reporter
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )
endif()
```

**Line-by-line explanation:** `if(MSVC)` selects MSVC-specific options. `/W4` increases warning coverage. `/permissive-` requests more conforming behavior. `/Zc:__cplusplus` asks MSVC to report a current `__cplusplus` macro. `/EHsc` selects standard C++ exception-handling assumptions. Non-MSVC compilers receive common warning options instead.

**Compile-time process:** Predefined macros such as `_MSC_VER`, `__clang__`, `__GNUC__`, and `__cplusplus` are available during preprocessing and compilation. The lab captures them into runtime strings.

**Link process:** Warning and conformance flags mostly affect compilation. Link behavior is affected indirectly only if compilation emits different object code or fails.

**Runtime process:** The program prints information derived from compile-time macros. It does not re-detect the compiler at runtime.

**Object lifetime and ownership:** The generated report strings are ordinary runtime objects, but their content was selected by compile-time preprocessor conditions.

**Copying, moving, allocation, and destruction:** The strings used for toolchain descriptions may allocate; normal automatic destruction handles cleanup.

**Why this result occurs:** MSVC keeps some behavior behind explicit compiler options. CMake and target options make those choices visible.

**Contrasting case:** Without `/Zc:__cplusplus`, MSVC may report the historical `199711L` macro even when a newer standard mode is in use. The `_MSVC_LANG` macro is another MSVC-specific way to inspect language mode, but this lab teaches portable `__cplusplus` plus the required MSVC flag.

**Common mistake, violated rule, and correction:** Treating `__cplusplus == 199711L` under MSVC as proof that the build is using old C++ can violate the toolchain-boundary rule. Check whether `/Zc:__cplusplus` is enabled and whether CMake generated the intended standard-mode flag.

**Relationship to real project work:** Warning levels and conformance switches are part of the engineering contract. They make mistakes visible earlier but do not replace reading standard or compiler documentation.

**Final local mental model:** The standard defines the language; the compiler mode selects which implemented language behavior and diagnostics are active.

<a id="section-10-8"></a>

### 10.8 Debug and Release presets as learning tools

**Concrete conclusion:** Debug and Release are build configurations selected before compilation; the running program can only report the configuration that was compiled into it.

**Problem solved:** This section prevents expecting a runtime argument or IDE run button to change compile-time definitions after the executable already exists.

**Technical significance:** Debug and Release settings affect optimization, diagnostics, assertions, generated symbols, and sometimes observable behavior.

**Boundary classification:** CMake configuration, generation, build system, compile time, runtime reporting, toolchain.

**Mechanism trace:** Root presets set `CMAKE_BUILD_TYPE` to `Debug` or `Release` for Ninja. The lab independently defines target compile definitions based on the active CMake configuration. The source prints the resulting category.

**File:** `chapters/01-preliminaries/labs/toolchain-reporter/CMakeLists.txt`

```cmake
target_compile_definitions(chapter01_toolchain_reporter
    PRIVATE
        CHAPTER01_BUILD_CONFIGURATION="$<CONFIG>"
        "$<$<CONFIG:Debug>:CHAPTER01_DEBUG_CONFIGURATION=1>"
        "$<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>,$<CONFIG:MinSizeRel>>:CHAPTER01_RELEASE_CONFIGURATION=1>"
)
```

**Line-by-line explanation:** `CHAPTER01_BUILD_CONFIGURATION` stores the active CMake configuration name as a string literal. The Debug generator expression defines `CHAPTER01_DEBUG_CONFIGURATION` only for Debug. The Release expression treats `Release`, `RelWithDebInfo`, and `MinSizeRel` as Release-like for this learning lab.

**Compile-time process:** The preprocessor sees whichever compile definitions the build system passed for the active configuration.

**Link process:** The linker combines object files compiled for that configuration. Mixing unrelated configurations manually can cause hard-to-diagnose toolchain issues.

**Runtime process:** The program prints strings selected from compile-time definitions. It does not query CMake at runtime.

**Object lifetime and ownership:** The configuration strings are stored in `std::string` members of `BuildConfigurationSnapshot`.

**Copying, moving, allocation, and destruction:** The returned snapshot may use return value optimization. String members clean themselves up at the end of their owning object's lifetime.

**Why this result occurs:** Build configuration is a compile-time input. Runtime reporting is only a snapshot of that earlier choice.

**Contrasting case:** Rebuilding with `-DCMAKE_BUILD_TYPE=Release` for a single-configuration generator changes compile definitions. Running the old executable again does not.

**Common mistake, violated rule, and correction:** Changing the IDE run configuration while reusing a stale executable violates the build/runtime boundary. Reconfigure and rebuild when build configuration changes. Recognize this when output still reports the previous configuration.

**Relationship to real project work:** Debug and Release builds are separate engineering artifacts. Treat them as separate evidence when diagnosing performance, assertions, and optimization-sensitive issues.

**Final local mental model:** Configuration is chosen before compilation; runtime can only reveal what was compiled in.

## 11. API, Syntax, Compiler Flag, or Tool Index

| Syntax, API, Flag, or Tool | Layer | Meaning | Common Mistake |
| --- | --- | --- | --- |
| `#include` | Preprocessing | Replaces the directive with the selected header or source contents. | Treating it like a runtime or module import. |
| `int main()` | Runtime entry contract | Defines the hosted program entry point. | Writing non-portable `void main()`. |
| Function declaration | Compile time | Introduces a function name and type without a body. | Expecting a declaration to satisfy the linker. |
| Function definition | Compile time and link time | Provides the function body and emitted symbol. | Defining non-inline functions in widely included headers. |
| `add_executable` | CMake build system | Creates an executable target from listed sources. | Forgetting to list a needed `.cpp` file. |
| `target_compile_features` | CMake build system | Requests compiler features for a target. | Setting global standard variables and forgetting target requirements. |
| `set_target_properties` | CMake build system | Sets named properties on an existing target. | Setting a property on the wrong target or before the target exists. |
| `CXX_EXTENSIONS` | CMake target property | Controls whether compiler-specific C++ extensions are allowed for the target. | Assuming C++20 mode automatically disables vendor extensions. |
| `target_include_directories` | CMake build system | Adds include search paths for a target. | Relying on IDE-only include paths. |
| `target_compile_definitions` | CMake build system and preprocessing | Adds preprocessor definitions for a target. | Expecting runtime changes to alter compile definitions. |
| `target_compile_options` | CMake build system and compiler invocation | Adds compiler options to a target. | Putting warning or conformance flags in source code instead of target configuration. |
| `enable_testing` | CMake testing setup | Enables CTest support for the current directory and below. | Expecting `ctest` to discover tests without testing being enabled and generated. |
| `add_test` | CMake testing setup | Registers a test command for CTest. | Expecting it to build the executable before the test is run. |
| `$<CONFIG>` | CMake generator expression | Evaluates to the active build configuration for generated build rules. | Treating it as a runtime environment variable. |
| `$<CONFIG:Debug>` | CMake generator expression | Evaluates to true when the active configuration is `Debug`. | Using it as ordinary C++ syntax instead of CMake-generated build logic. |
| `$<OR:...>` | CMake generator expression | Combines generator-expression conditions with logical OR. | Expecting the source file to evaluate the expression at runtime. |
| `CMAKE_BUILD_TYPE` | CMake variable | Selects the build type for single-configuration generators. | Assuming it controls Visual Studio-style multi-configuration generators. |
| `CMAKE_CONFIGURATION_TYPES` | CMake variable | Lists available configurations for multi-configuration generators. | Assuming it is set for Ninja single-configuration builds. |
| `/std:c++20` | MSVC compiler mode | Enables implemented C++20 language and library behavior for MSVC. | Assuming the switch means every current or future feature is available. |
| `/permissive-` | MSVC conformance mode | Disables many permissive behaviors and asks for stricter conformance. | Treating it as a replacement for selecting a standard mode. |
| `/Zc:__cplusplus` | MSVC macro behavior | Makes `__cplusplus` report a current standard macro value. | Reading stale `199711L` as a language-mode fact without checking the flag. |
| `/EHsc` | MSVC exception model | Selects standard C++ exception handling assumptions. | Treating it as general error handling. |
| `/W4` | MSVC warnings | Enables warning levels 1 through 4. | Confusing warnings with language rules. |
| `ctest` | Test runner | Runs tests registered by CMake. | Running it before configuring a build tree. |

## 12. Common Error and Diagnostic Table

| Wrong Code or Action | Error Type | Diagnostic or Symptom | Violated Rule | Correct Form | Recognition Method |
| --- | --- | --- | --- | --- | --- |
| Build only `src/main.cpp` by hand | Link-time error | `unresolved external symbol` or `undefined reference` | Referenced external definitions must be linked. | Build the CMake target with all source files. | Compile succeeds, link fails. |
| Replace `#include` with `import "chapter01/compiler_environment_report.hpp";` | Compile-time or build-configuration error | Syntax, module, or header-unit related diagnostic | This lab uses ordinary header inclusion and does not configure `compiler_environment_report.hpp` as an importable header unit. | Keep `#include "chapter01/compiler_environment_report.hpp"`. | Error points at `import` or the build has no header-unit configuration for that header. |
| Put non-inline function bodies in a header included by multiple `.cpp` files | Link-time error | Duplicate symbol or already defined diagnostic | One externally linked function definition cannot appear in multiple translation units. | Put the body in one `.cpp` file or use correct inline rules when appropriate. | Multiple object files name the same function. |
| Omit `target_include_directories` | Compile-time error | Header not found | The compiler needs an include search path for quoted includes outside the current directory. | Attach `include` to the CMake target. | Error names a header path. |
| Assume MSVC `__cplusplus` is current without `/Zc:__cplusplus` | Toolchain misdiagnosis | Program reports `199711L` | MSVC requires an explicit option for updated `__cplusplus`. | Use `/Zc:__cplusplus` and verify standard mode. | Macro value conflicts with expected CMake standard mode. |
| Run stale executable after switching configuration | Runtime observation mismatch | Output still reports the old configuration | Runtime cannot change compile-time definitions. | Reconfigure and rebuild. | Build output timestamp or build directory does not match selected configuration. |
| Run `ctest` before configuring | CMake or CTest error | Build tree or test file missing | Tests are generated during CMake configuration. | Run `cmake -S ... -B ...` first. | CTest cannot find configured test metadata. |

## 13. Final Mini Project

The final mini project is `toolchain-reporter`. It reports compiler and build-configuration facts that are known at compile time and then visible at runtime through ordinary output.

### Project Goal

The project demonstrates:

- Header/source separation.
- Declaration versus definition.
- Separate translation units.
- Linking multiple source files.
- Target-based CMake.
- Runtime output produced from compile-time configuration.

It reports:

- The detected `__cplusplus` macro.
- A human-readable interpretation for C++20 or later.
- Debug-like or Release-like build category using CMake compile definitions.
- Compiler family when detectable through predefined macros.
- A boundary note explaining that the information is compile-time and toolchain-dependent.

### Project Structure

**Structure:**

```txt
chapters/01-preliminaries/labs/toolchain-reporter/
  CMakeLists.txt
  include/
    chapter01/
      build_configuration_snapshot.hpp
      compiler_environment_report.hpp
  src/
    build_configuration_snapshot.cpp
    compiler_environment_report.cpp
    main.cpp
```

### Complete Code

**File:** `chapters/01-preliminaries/labs/toolchain-reporter/CMakeLists.txt`

```cmake
cmake_minimum_required(VERSION 3.25)

project(chapter01_toolchain_reporter LANGUAGES CXX)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type for single-configuration generators." FORCE)
endif()

add_executable(chapter01_toolchain_reporter
    src/main.cpp
    src/compiler_environment_report.cpp
    src/build_configuration_snapshot.cpp
)

target_compile_features(chapter01_toolchain_reporter
    PRIVATE
        cxx_std_20
)

set_target_properties(chapter01_toolchain_reporter
    PROPERTIES
        CXX_EXTENSIONS OFF
)

target_include_directories(chapter01_toolchain_reporter
    PRIVATE
        include
)

target_compile_definitions(chapter01_toolchain_reporter
    PRIVATE
        CHAPTER01_BUILD_CONFIGURATION="$<CONFIG>"
        "$<$<CONFIG:Debug>:CHAPTER01_DEBUG_CONFIGURATION=1>"
        "$<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>,$<CONFIG:MinSizeRel>>:CHAPTER01_RELEASE_CONFIGURATION=1>"
)

if(MSVC)
    target_compile_options(chapter01_toolchain_reporter
        PRIVATE
            /W4
            /permissive-
            /Zc:__cplusplus
            /EHsc
    )
else()
    target_compile_options(chapter01_toolchain_reporter
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )
endif()

enable_testing()

add_test(
    NAME chapter01_toolchain_reporter_runs
    COMMAND chapter01_toolchain_reporter
)
```

**File:** `chapters/01-preliminaries/labs/toolchain-reporter/include/chapter01/compiler_environment_report.hpp`

```cpp
#pragma once

#include <iosfwd>
#include <string>

namespace chapter01 {

struct CompilerEnvironmentReport
{
    long long standardMacro;
    std::string standardInterpretation;
    std::string compilerFamily;
    std::string compileTimeBoundary;
};

CompilerEnvironmentReport captureCompilerEnvironmentReport();

void writeCompilerEnvironmentReport(
    std::ostream& outputStream,
    const CompilerEnvironmentReport& environmentReport
);

} // namespace chapter01
```

**File:** `chapters/01-preliminaries/labs/toolchain-reporter/src/compiler_environment_report.cpp`

```cpp
#include "chapter01/compiler_environment_report.hpp"

#include <ostream>
#include <string>

namespace chapter01 {
namespace {

long long readStandardMacro()
{
    return __cplusplus;
}

std::string interpretStandardMacro(const long long standardMacro)
{
    if (standardMacro >= 202302L) {
        return "C++23 or later language mode is reported by __cplusplus.";
    }

    if (standardMacro >= 202002L) {
        return "C++20 language mode is reported by __cplusplus.";
    }

    if (standardMacro >= 201703L) {
        return "C++17 language mode is reported by __cplusplus.";
    }

    return "The reported language mode is earlier than C++17.";
}

std::string detectCompilerFamily()
{
#if defined(_MSC_VER)
    return "MSVC family compiler detected through _MSC_VER.";
#elif defined(__clang__)
    return "Clang family compiler detected through __clang__.";
#elif defined(__GNUC__)
    return "GCC family compiler detected through __GNUC__.";
#else
    return "Compiler family was not detected through the checked predefined macros.";
#endif
}

} // namespace

CompilerEnvironmentReport captureCompilerEnvironmentReport()
{
    const long long detectedStandardMacro = readStandardMacro();

    return CompilerEnvironmentReport{
        detectedStandardMacro,
        interpretStandardMacro(detectedStandardMacro),
        detectCompilerFamily(),
        "This report is compiled from predefined macros and target compile options."
    };
}

void writeCompilerEnvironmentReport(
    std::ostream& outputStream,
    const CompilerEnvironmentReport& environmentReport
)
{
    outputStream << "Compiler environment report\n";
    outputStream << "__cplusplus: " << environmentReport.standardMacro << '\n';
    outputStream << "Standard interpretation: " << environmentReport.standardInterpretation << '\n';
    outputStream << "Compiler family: " << environmentReport.compilerFamily << '\n';
    outputStream << "Boundary: " << environmentReport.compileTimeBoundary << '\n';
}

} // namespace chapter01
```

**File:** `chapters/01-preliminaries/labs/toolchain-reporter/include/chapter01/build_configuration_snapshot.hpp`

```cpp
#pragma once

#include <iosfwd>
#include <string>

namespace chapter01 {

struct BuildConfigurationSnapshot
{
    std::string configurationName;
    std::string configurationCategory;
    std::string configurationBoundary;
};

BuildConfigurationSnapshot captureBuildConfigurationSnapshot();

void writeBuildConfigurationSnapshot(
    std::ostream& outputStream,
    const BuildConfigurationSnapshot& configurationSnapshot
);

} // namespace chapter01
```

**File:** `chapters/01-preliminaries/labs/toolchain-reporter/src/build_configuration_snapshot.cpp`

```cpp
#include "chapter01/build_configuration_snapshot.hpp"

#include <ostream>
#include <string>

#ifndef CHAPTER01_BUILD_CONFIGURATION
#define CHAPTER01_BUILD_CONFIGURATION "Unknown"
#endif

namespace chapter01 {
namespace {

std::string readConfigurationName()
{
    const std::string cmakeConfigurationName = CHAPTER01_BUILD_CONFIGURATION;

    if (cmakeConfigurationName.empty()) {
        return "Unknown";
    }

    return cmakeConfigurationName;
}

std::string classifyConfiguration()
{
#if defined(CHAPTER01_DEBUG_CONFIGURATION)
    return "Debug-like";
#elif defined(CHAPTER01_RELEASE_CONFIGURATION)
    return "Release-like";
#else
    return "Custom or unspecified";
#endif
}

} // namespace

BuildConfigurationSnapshot captureBuildConfigurationSnapshot()
{
    return BuildConfigurationSnapshot{
        readConfigurationName(),
        classifyConfiguration(),
        "This snapshot comes from CMake target_compile_definitions at compile time."
    };
}

void writeBuildConfigurationSnapshot(
    std::ostream& outputStream,
    const BuildConfigurationSnapshot& configurationSnapshot
)
{
    outputStream << "Build configuration snapshot\n";
    outputStream << "CMake configuration: " << configurationSnapshot.configurationName << '\n';
    outputStream << "Configuration category: " << configurationSnapshot.configurationCategory << '\n';
    outputStream << "Boundary: " << configurationSnapshot.configurationBoundary << '\n';
}

} // namespace chapter01
```

**File:** `chapters/01-preliminaries/labs/toolchain-reporter/src/main.cpp`

```cpp
#include "chapter01/build_configuration_snapshot.hpp"
#include "chapter01/compiler_environment_report.hpp"

#include <iostream>

int main()
{
    const chapter01::CompilerEnvironmentReport environmentReport =
        chapter01::captureCompilerEnvironmentReport();
    const chapter01::BuildConfigurationSnapshot configurationSnapshot =
        chapter01::captureBuildConfigurationSnapshot();

    chapter01::writeCompilerEnvironmentReport(std::cout, environmentReport);
    std::cout << '\n';
    chapter01::writeBuildConfigurationSnapshot(std::cout, configurationSnapshot);

    return 0;
}
```

### Run and Verify

**Terminal:**

```bash
cmake -S chapters/01-preliminaries/labs/toolchain-reporter -B out/build/chapter01-toolchain-reporter
cmake --build out/build/chapter01-toolchain-reporter
ctest --test-dir out/build/chapter01-toolchain-reporter --output-on-failure
```

Expected result: configuration succeeds, the executable target builds, and CTest reports one passing test. If the default Windows shell lacks `cl.exe`, Ninja, MSBuild, or another selected generator, classify the result as `UNKNOWN` or `FAIL` according to the exact command output instead of changing the source files.

## 14. Retrieval Practice and Concept Compression

### Review Questions

1. Why can `main.cpp` compile when the body of `captureCompilerEnvironmentReport` is in another source file?
2. What does `#include "chapter01/compiler_environment_report.hpp"` do before ordinary compilation begins?
3. Why can a program have no compile error but still fail during linking?
4. Which part of the lab proves that build configuration is known at compile time?
5. Why is `/Zc:__cplusplus` relevant for MSVC but not a portable language rule?

### Concept Compression Prompts

- Compress the source-to-executable pipeline into one sentence that mentions preprocessing, translation units, object files, linking, and runtime.
- Compress declaration versus definition into one sentence that predicts compile-time and link-time behavior.
- Compress Debug versus Release into one sentence that separates configuration, compilation, and runtime output.

### Error-Recognition Prompts

- If the first error says a header cannot be opened, which layer failed?
- If all source files compile but the linker reports an unresolved symbol, what is the first CMake file to inspect?
- If the program reports an old `__cplusplus` number under MSVC, which compiler option should you verify?

### Prediction Tasks

- Predict what happens if `src/build_configuration_snapshot.cpp` is removed from `add_executable`.
- Predict what happens if `target_include_directories` is removed.
- Predict whether running the executable again can change `Debug-like` to `Release-like` without rebuilding.

## 15. Artifact Responsibility and Verification Matrix

| Artifact | Kind | Responsibility | Real or Conceptual | Validation Command | Expected Result |
| --- | --- | --- | --- | --- | --- |
| `chapters/01-preliminaries/learning-guide.md` | Real file | Teaching guide for Chapter 1 | Real path | `Test-Path chapters/01-preliminaries/learning-guide.md` | `True` |
| `chapters/01-preliminaries/labs/toolchain-reporter/CMakeLists.txt` | Real file | Independent lab build target | Real path | `Test-Path chapters/01-preliminaries/labs/toolchain-reporter/CMakeLists.txt` | `True` |
| `chapters/01-preliminaries/labs/toolchain-reporter/src/main.cpp` | Real file | Runtime entry point | Real path | `Test-Path chapters/01-preliminaries/labs/toolchain-reporter/src/main.cpp` | `True` |
| `chapters/01-preliminaries/labs/toolchain-reporter/src/compiler_environment_report.cpp` | Real file | Compiler macro report definition | Real path | `Test-Path chapters/01-preliminaries/labs/toolchain-reporter/src/compiler_environment_report.cpp` | `True` |
| `chapters/01-preliminaries/labs/toolchain-reporter/include/chapter01/compiler_environment_report.hpp` | Real file | Compiler report declarations | Real path | `Test-Path chapters/01-preliminaries/labs/toolchain-reporter/include/chapter01/compiler_environment_report.hpp` | `True` |
| `chapters/01-preliminaries/labs/toolchain-reporter/src/build_configuration_snapshot.cpp` | Real file | Build configuration report definition | Real path | `Test-Path chapters/01-preliminaries/labs/toolchain-reporter/src/build_configuration_snapshot.cpp` | `True` |
| `chapters/01-preliminaries/labs/toolchain-reporter/include/chapter01/build_configuration_snapshot.hpp` | Real file | Build configuration declarations | Real path | `Test-Path chapters/01-preliminaries/labs/toolchain-reporter/include/chapter01/build_configuration_snapshot.hpp` | `True` |
| `Snippet: translation pipeline` | Text snippet | Conceptual source-to-executable model | Conceptual snippet | Review against Section 7 explanation | Layers remain distinct |
| `Snippet: include is not import` | C++ snippet | Invalid substitution used for diagnosis | Conceptual snippet | Review against Section 10.2 explanation | Treated as incorrect code |
| `Snippet: duplicate definition in a header` | C++ snippet | Link-time failure pattern | Conceptual snippet | Review against Section 10.4 explanation | Treated as incorrect code |
| `Terminal` lab configure/build/test commands | Command | Validate Chapter 1 lab | Command | Run commands from repository root | Configure, build, and one CTest test pass when toolchain is available |
| `Terminal` root preset commands | Command | Validate root CLion/MSVC preset path when available | Command | Run commands from repository root | Root configure/build/test pass when MSVC/Ninja environment is available |
| `Output` report shape | Expected output | Show runtime visibility of compile-time facts | Expected output | Run built executable or CTest output | Same shape, with toolchain-specific values |
| `Error: linker` unresolved external symbol | Diagnostic | Classify missing definition failure | Diagnostic text | Reproduce only in a controlled broken build | Link-time category is correct |

## 16. Study Note Conversion Requirements

When converting this chapter into personal notes:

- Keep the pipeline order intact: source text, preprocessing, translation unit, object file, link, executable, runtime.
- Keep real paths separate from conceptual snippets.
- Store declarations and definitions as a paired idea, not as two unrelated terms.
- For every diagnostic, write the layer first: preprocessing, compile time, link time, runtime, CMake configuration, CMake generation, or CMake build.
- Mark MSVC-specific flags as toolchain behavior, not standard C++.
- Keep Debug and Release notes tied to build configuration and recompilation.

## 17. Final Assessment Questions

1. A source file includes a header that declares a function. The function body is in a `.cpp` file that is not listed in `add_executable`. Which stages pass, which stage fails, and why?
2. Explain why `#include <iostream>` can affect what names the compiler sees without running any code from the header at inclusion time.
3. In this lab, which files are translation-unit roots, and which files are included into those translation units?
4. Why does the lab use `target_compile_features` instead of assuming the compiler default standard mode?
5. If the program prints `Custom or unspecified` for configuration category, which build-system facts would you inspect first?
6. Why does `CompilerEnvironmentReport` have ordinary runtime object lifetime even though its content comes from compile-time macros?
7. What is the difference between a compiler warning from `/W4` and a language rule from the C++ standard?
8. Why does running CTest require a configured build tree?

## 18. Final Mental Model

C++ project work is predictable when you keep the layers separate. Source files and headers are edited as text. Preprocessing forms translation units. Compilation checks each translation unit and emits object files. Linking resolves references across object files and libraries. The executable starts at `main`, creates runtime objects, performs observable output, and returns a process code. CMake sits above the compiler and linker by describing targets, sources, include paths, compile features, compile definitions, and toolchain options. Debug, Release, MSVC flags, and warning levels are build inputs; runtime output can report them only because they were compiled into the program.

## 19. Official Documentation Reading List

| Source | Topic | Reason to Read |
| --- | --- | --- |
| `https://isocpp.org/std/the-standard` | Current published ISO C++ standard | Confirms the current published standard status used for this chapter's standard-status note. |
| `https://isocpp.org/std/status` | C++26 work status | Confirms that work continues beyond the current published standard. |
| `https://en.cppreference.com/cpp/language/translation_phases` | Translation phases and linking | Supports the source-to-translation-unit-to-linking model. |
| `https://en.cppreference.com/cpp/preprocessor/include` | Source file inclusion | Supports the explanation that `#include` replaces the directive with header contents. |
| `https://en.cppreference.com/cpp/language/main_function` | `main` function | Supports the hosted entry point discussion. |
| `https://en.cppreference.com/cpp/language/declarations` | Declarations | Supports declaration terminology. |
| `https://en.cppreference.com/cpp/language/definition` | Definitions and ODR | Supports declaration versus definition and link-error discussion. |
| `https://cmake.org/cmake/help/latest/command/target_compile_features.html` | Target compile features | Supports the target-local C++20 requirement. |
| `https://cmake.org/cmake/help/latest/command/set_target_properties.html` | Target properties | Supports the `set_target_properties` row in the tool index. |
| `https://cmake.org/cmake/help/latest/prop_tgt/CXX_EXTENSIONS.html` | C++ extension mode target property | Supports the `CXX_EXTENSIONS` row in the tool index. |
| `https://cmake.org/cmake/help/latest/prop_tgt/CXX_STANDARD.html` | C++ standard target property | Supports target-level standard behavior and extension notes. |
| `https://cmake.org/cmake/help/latest/variable/CMAKE_CXX_STANDARD.html` | Default C++ standard variable | Supports the distinction between target properties and defaults. |
| `https://cmake.org/cmake/help/latest/command/target_compile_options.html` | Target compile options | Supports target-local compiler option discussion. |
| `https://cmake.org/cmake/help/latest/command/enable_testing.html` | CTest enablement | Supports the testing setup discussion. |
| `https://cmake.org/cmake/help/latest/command/add_test.html` | CTest registration | Supports the test registration discussion. |
| `https://cmake.org/cmake/help/latest/manual/cmake-generator-expressions.7.html` | Generator expressions | Supports `$<CONFIG>`, `$<CONFIG:Debug>`, and `$<OR:...>`. |
| `https://cmake.org/cmake/help/latest/variable/CMAKE_BUILD_TYPE.html` | Single-configuration build type | Supports `CMAKE_BUILD_TYPE` discussion. |
| `https://cmake.org/cmake/help/latest/variable/CMAKE_CONFIGURATION_TYPES.html` | Multi-configuration build types | Supports `CMAKE_CONFIGURATION_TYPES` discussion. |
| `https://cmake.org/cmake/help/latest/manual/cmake-presets.7.html` | CMake presets | Supports root preset discussion. |
| `https://cmake.org/cmake/help/latest/manual/cmake-buildsystem.7.html` | CMake buildsystem target model | Supports target-based build explanation. |
| `https://learn.microsoft.com/en-us/cpp/build/reference/std-specify-language-standard-version?view=msvc-170` | MSVC `/std` | Supports MSVC standard-mode discussion. |
| `https://learn.microsoft.com/en-us/cpp/build/reference/permissive-standards-conformance?view=msvc-170` | MSVC `/permissive-` | Supports conformance-mode discussion. |
| `https://learn.microsoft.com/en-us/cpp/build/reference/zc-cplusplus?view=msvc-170` | MSVC `/Zc:__cplusplus` | Supports the `__cplusplus` macro discussion. |
| `https://learn.microsoft.com/en-us/cpp/build/reference/eh-exception-handling-model?view=msvc-170` | MSVC `/EHsc` | Supports exception-handling flag discussion. |
| `https://learn.microsoft.com/en-us/cpp/build/reference/compiler-option-warning-level?view=msvc-170` | MSVC `/W4` | Supports warning-level discussion. |

## Appendix: Coverage Boundary and Phase 0 Expansion Notes

This appendix preserves Chapter 1 as the existing Phase 0 baseline. It does not replace the chapter body, rename the lab target, or change the examples.

### What this chapter already covers

Chapter 1 already covers the build and toolchain foundation:

- source text and headers as project inputs;
- preprocessing and translation-unit formation;
- compilation and compiler diagnostics;
- object files and link-time symbol resolution;
- executable creation and runtime output;
- CMake target definition and root-visible target discovery;
- CLion, CMake, MSVC, Ninja, C++20, and CTest as the project workflow;
- Debug and Release configuration awareness;
- the difference between C++ language rules, CMake configuration/generation/build behavior, and MSVC toolchain behavior.

This makes Chapter 1 the correct Phase 0 build/toolchain baseline.

### What this chapter intentionally does not cover

Chapter 1 intentionally does not complete the Phase 1 language core. It should not be expanded into a full treatment of:

- fundamental type families;
- expression categories;
- operator precedence;
- control flow;
- function parameter and return mechanics;
- namespaces;
- references;
- pointers;
- arrays;
- lifetime hazards beyond introductory diagnostic classification.

Those topics require separate runnable chapters after the learner has a stable root-project workflow.

### Which later chapter will cover the missing topic

| Missing or underexpanded topic | Later chapter |
| --- | --- |
| Fundamental types, literals, `auto`, `const`, and deeper initialization details | Chapter 03 |
| Operators, conversions, narrowing, `sizeof`, and value categories | Chapter 04 |
| Statements, `if`, `switch`, loops, `std::cout`, and `std::cin` | Chapter 05 |
| Functions, parameters, return values, and call stack | Chapter 06 |
| Scope, namespaces, includes, translation units, and header/source preparation | Chapter 07 |
| Arrays, references, pointers, `nullptr`, const pointer boundaries, and lifetime risks | Chapter 08 |

### How to build, run, and debug the current lab

Open the repository root in CLion:

```text
D:/Cpp-fundamental
```

Configure from the root project with the CLion/MSVC preset:

```bash
cmake --preset clion-msvc-debug
```

Build from the root project:

```bash
cmake --build --preset clion-msvc-debug
```

Run tests from the root project:

```bash
ctest --preset clion-msvc-debug --output-on-failure
```

In CLion, select the Chapter 1 target from the root CMake project. Do not open the Chapter 1 lab folder as a separate project. Set breakpoints in the Chapter 1 lab source files, then use the debugger to inspect the program state while preserving the distinction between compile-time facts, link-time symbol resolution, and runtime objects.

If configure fails because the MSVC environment, Ninja, Windows SDK, or linker cannot be found, classify that as an environment/toolchain result until source or CMake evidence proves otherwise.

### How this chapter connects to the corrected Phase 0 / Phase 1 sequence

Chapter 1 answers this question:

```text
Can the learner open the root project, configure it, build a root-visible target, run it, debug it, and classify diagnostics by build stage?
```

Chapter 2 begins the Phase 1 language model after that workflow exists. Chapter 3 through Chapter 8 complete the missing Phase 1 language foundation.

The corrected sequence is:

| Chapter | Role |
| --- | --- |
| Chapter 01: Preliminaries: From Source Text to Executable Program | Preserve as Phase 0 build/toolchain baseline. |
| Chapter 02: Objects, Types, Initialization, and Expressions | Preserve as first Phase 1 language-mechanism baseline. |
| Chapter 03 through Chapter 08 | Add missing Phase 1 language coverage without deleting Chapter 1. |
