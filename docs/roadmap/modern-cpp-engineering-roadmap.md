# Modern C++ Engineering Roadmap

Version: 2026-07-17  
Target learner: Front-end / JavaScript learner moving into modern C++ engineering  
Target environment: Windows + CLion + CMake + MSVC, with cross-compiler awareness for GCC and Clang  
Primary language standard for practice: C++20  
Awareness track: C++23 now, C++26 later  
Roadmap style: mechanism-first, project-oriented, toolchain-aware, not algorithm-only

---

## Table of Contents

- [1. Roadmap Goal](#roadmap-goal)
- [2. Learning Principles](#learning-principles)
  - [2.1 Mechanism before syntax](#mechanism-before-syntax)
  - [2.2 Compile-time and runtime must be separated](#compile-time-and-runtime-must-be-separated)
  - [2.3 Standard library first, framework later](#standard-library-first-framework-later)
  - [2.4 Toolchain is part of the language experience](#toolchain-is-part-of-the-language-experience)
- [3. Baseline Toolchain](#baseline-toolchain)
- [4. Phase Overview](#phase-overview)
- [5. Detailed Phase Roadmap](#detailed-phase-roadmap)
  - [Phase 0: Environment and Build Mental Model](#phase-0-environment-and-build-mental-model)
  - [Phase 1: Basic Language Core](#phase-1-basic-language-core)
  - [Phase 2: Compilation Model](#phase-2-compilation-model)
  - [Phase 3: Ownership and Lifetime](#phase-3-ownership-and-lifetime)
  - [Phase 4: Classes and Value Semantics](#phase-4-classes-and-value-semantics)
  - [Phase 5: Standard Library Core](#phase-5-standard-library-core)
  - [Phase 6: Error Handling and Diagnostics](#phase-6-error-handling-and-diagnostics)
  - [Phase 7: Generic Programming](#phase-7-generic-programming)
  - [Phase 8: Runtime Polymorphism](#phase-8-runtime-polymorphism)
  - [Phase 9: Build and Package Engineering](#phase-9-build-and-package-engineering)
  - [Phase 10: Testing, Debugging, and Quality](#phase-10-testing-debugging-and-quality)
  - [Phase 11: Concurrency and Memory Model](#phase-11-concurrency-and-memory-model)
- [12. Framework and Domain Roadmap](#framework-and-domain-roadmap)
  - [12.1 Qt Track: Desktop and Cross-Platform GUI](#qt-track-desktop-and-cross-platform-gui)
  - [12.2 Boost Track: Advanced Libraries and Portable Infrastructure](#boost-track-advanced-libraries-and-portable-infrastructure)
  - [12.3 Unreal Engine Track: Game Development](#unreal-engine-track-game-development)
  - [12.4 ROS 2 Track: Robotics](#ros-2-track-robotics)
  - [12.5 Systems Tooling Track: CLI, Files, Processes, and Performance](#systems-tooling-track-cli-files-processes-and-performance)
- [13. Project Roadmap](#project-roadmap)
  - [Project 1: CMake Console Starter](#project-1-cmake-console-starter)
  - [Project 2: File-Based CLI Utility](#project-2-file-based-cli-utility)
  - [Project 3: Tested Library plus Executable](#project-3-tested-library-plus-executable)
  - [Project 4: Generic Data Processing Engine](#project-4-generic-data-processing-engine)
  - [Project 5: Concurrent Work Queue](#project-5-concurrent-work-queue)
  - [Project 6: Domain Capstone](#project-6-domain-capstone)
- [14. Weekly Study Rhythm](#weekly-study-rhythm)
- [15. Folder Structure for Learning](#folder-structure-for-learning)
- [16. Official Documentation Reading Map](#official-documentation-reading-map)
  - [16.1 Standard C++ and language references](#standard-cpp-and-language-references)
  - [16.2 Build, package, and test tools](#build-package-and-test-tools)
  - [16.3 Debugging and runtime diagnostics](#debugging-and-runtime-diagnostics)
  - [16.4 Frameworks and domains](#frameworks-and-domains)
- [17. Skill Assessment Matrix](#skill-assessment-matrix)
- [18. Common Wrong Learning Paths](#common-wrong-learning-paths)
  - [18.1 Memorizing syntax without build knowledge](#memorizing-syntax-without-build-knowledge)
  - [18.2 Learning raw pointers before ownership](#learning-raw-pointers-before-ownership)
  - [18.3 Learning frameworks too early](#learning-frameworks-too-early)
  - [18.4 Treating C++ as algorithm practice only](#treating-cpp-as-algorithm-practice-only)
  - [18.5 Trusting AI output without toolchain verification](#trusting-ai-output-without-toolchain-verification)
- [19. How to Use Codex Safely](#how-to-use-codex-safely)
- [20. Final Target State](#final-target-state)
- [21. Recommended First Next Step](#recommended-first-next-step)
- [22. Confirmed Phase 0 and Phase 1 Chapter Expansion](#confirmed-phase-0-and-phase-1-chapter-expansion)

---

<a id="roadmap-goal"></a>
## 1. Roadmap Goal

The goal is not to memorize C++ syntax.

The goal is to become able to design, build, debug, test, package, and maintain real C++ projects.

By the end of this roadmap, you should be able to:

- Explain how a C++ program moves from source files to an executable.
- Distinguish preprocessing, compilation, assembly, linking, loading, and execution.
- Write safe code using RAII, value semantics, move semantics, and standard library containers.
- Understand object lifetime, storage duration, ownership, references, pointers, and undefined behavior.
- Use CMake as a target-based build system, not as a command memorization tool.
- Use tests, debuggers, sanitizers, compiler warnings, and static analysis as part of normal development.
- Read official documentation and compiler diagnostics instead of relying only on tutorials.
- Choose a domain track such as desktop GUI, systems tools, game development, robotics, libraries, or performance-oriented backend tooling.
- Build at least one complete, resume-quality C++ project.

---

<a id="learning-principles"></a>
## 2. Learning Principles

<a id="mechanism-before-syntax"></a>
### 2.1 Mechanism before syntax

Every topic must be learned through three layers:

1. Surface syntax
2. Language mechanism
3. Engineering consequence

Example:

- Syntax: `std::move(value)`
- Mechanism: casts an expression to an xvalue; it does not move anything by itself.
- Engineering consequence: move happens only if a move constructor or move assignment operator is selected.

<a id="compile-time-and-runtime-must-be-separated"></a>
### 2.2 Compile-time and runtime must be separated

For every topic, ask:

- What does the compiler check?
- What symbols does the linker need?
- What objects exist at runtime?
- Where is storage located?
- When does lifetime begin?
- When does lifetime end?
- Which operations are undefined behavior?

<a id="standard-library-first-framework-later"></a>
### 2.3 Standard library first, framework later

Do not rush into Qt, Unreal Engine, Boost, or ROS 2 before mastering:

- `std::string`
- `std::vector`
- `std::array`
- `std::span`
- `std::map`
- `std::unordered_map`
- iterators
- algorithms
- ranges
- smart pointers
- RAII
- error handling
- file I/O
- threading basics

Frameworks become easier when the C++ object model is already clear.

<a id="toolchain-is-part-of-the-language-experience"></a>
### 2.4 Toolchain is part of the language experience

C++ is not just source code.

A real C++ workflow includes:

- compiler
- standard library implementation
- build system
- linker
- debugger
- package manager
- test framework
- formatter
- static analyzer
- sanitizer
- CI environment

The roadmap treats tooling as a first-class learning topic.

---

<a id="baseline-toolchain"></a>
## 3. Baseline Toolchain

Use this as the primary local environment:

```text
OS: Windows
IDE: CLion
Build system: CMake
Compiler: MSVC
Generator: Ninja or Visual Studio through CMake presets
Language standard: C++20
Testing: GoogleTest first, Catch2 optional later
Package manager: vcpkg first, Conan later
Debugger: CLion debugger with MSVC toolchain
```

Recommended compiler warning policy:

```text
MSVC:
  /W4
  /permissive-
  /Zc:__cplusplus
  /EHsc

GCC / Clang:
  -Wall
  -Wextra
  -Wpedantic
  -Wconversion
  -Wshadow
```

Recommended CMake baseline:

```cmake
cmake_minimum_required(VERSION 3.25)

project(cpp_learning LANGUAGES CXX)

add_executable(app src/main.cpp)

target_compile_features(app PRIVATE cxx_std_20)
```

---

<a id="phase-overview"></a>
## 4. Phase Overview

| Phase | Name | Main Goal | Output |
|---|---|---|---|
| 0 | Environment and Build Mental Model | Understand how C++ code becomes an executable | Minimal CMake project |
| 1 | Basic Language Core | Learn objects, types, expressions, functions, control flow | Small console programs |
| 2 | Compilation Model | Learn translation units, headers, declarations, definitions, ODR, linking | Multi-file project |
| 3 | Ownership and Lifetime | Learn stack, heap, references, pointers, RAII, destructors | Resource-safe examples |
| 4 | Classes and Value Semantics | Learn constructors, special member functions, copy/move, operators | Value-type library |
| 5 | Standard Library Core | Learn containers, iterators, algorithms, strings, utilities | Data-processing tools |
| 6 | Error Handling and Diagnostics | Learn exceptions, error codes, optional values, assertions, compiler diagnostics | Robust CLI program |
| 7 | Generic Programming | Learn templates, concepts, type traits, constexpr | Generic utility library |
| 8 | Runtime Polymorphism | Learn inheritance, virtual functions, interfaces, object slicing | Plugin-style architecture |
| 9 | Build and Package Engineering | Learn modern CMake, CTest, packages, install/export concepts | Reusable library package |
| 10 | Testing and Debugging | Learn unit tests, debugging, sanitizers, static analysis | Tested project |
| 11 | Concurrency and Memory Model | Learn threads, mutexes, atomics, futures, data races | Concurrent simulation |
| 12 | Framework Track | Choose Qt, Unreal, ROS 2, Boost, or systems tooling | Domain project |
| 13 | Capstone | Build a complete engineering-grade project | Resume project |

---

<a id="detailed-phase-roadmap"></a>
## 5. Detailed Phase Roadmap

<a id="phase-0-environment-and-build-mental-model"></a>
### Phase 0: Environment and Build Mental Model

#### Goal

Understand what happens when a C++ project is configured, built, linked, and executed.

#### Topics

- Source tree vs build tree
- CMake configure step
- CMake generate step
- Compiler invocation
- Object files
- Linker
- Executable
- Debug vs release
- Compiler warnings
- CMake presets

#### Required skills

You must be able to explain:

- Why C++ needs a build system.
- Why C++ projects usually have multiple build directories.
- Why deleting a build directory does not delete source code.
- Why a compiler error is different from a linker error.
- Why an IDE action such as "Reload CMake Project" is not the same as compiling.

#### Practice tasks

1. Create a minimal `main.cpp`.
2. Configure with CMake.
3. Build the executable.
4. Run the executable.
5. Intentionally create a syntax error.
6. Intentionally create a linker error.
7. Explain the difference.

#### Exit criteria

You can read and explain:

```text
The CXX compiler identification is MSVC
Configuring done
Generating done
Build files have been written to ...
```

You can explain why these messages happen before the program runs.

---

<a id="phase-1-basic-language-core"></a>
### Phase 1: Basic Language Core

#### Goal

Learn the basic grammar of C++ while connecting it to type checking, object creation, storage, and runtime behavior.

#### Topics

- `main`
- statements
- expressions
- fundamental types
- initialization
- `auto`
- `const`
- control flow
- functions
- parameter passing
- scope
- namespaces
- basic I/O
- arrays
- references
- pointers

#### Mechanisms to master

- Declaration vs definition
- Initialization vs assignment
- Object vs value
- Type vs storage
- Scope vs lifetime
- Reference binding
- Pointer value vs pointed-to object
- `const` object vs pointer-to-const vs const pointer

#### Practice projects

1. Unit converter CLI
2. Grade calculator
3. Simple inventory counter
4. Text statistics program

#### Exit criteria

You can explain the difference between:

```cpp
int value = 10;
int& reference = value;
int* pointer = &value;
const int constant_value = 20;
```

You can explain:

- Which names exist.
- Which objects exist.
- Which expressions are lvalues.
- Which variables can be reassigned.
- Which object each reference or pointer refers to.

---

<a id="phase-2-compilation-model"></a>
### Phase 2: Compilation Model

#### Goal

Understand the C++ source organization model.

#### Topics

- Preprocessor
- `#include`
- Header files
- Source files
- Translation units
- Declarations
- Definitions
- Internal linkage
- External linkage
- `inline`
- `static`
- anonymous namespaces
- One Definition Rule
- header guards
- `#pragma once`

#### Mechanisms to master

- `#include` performs textual inclusion.
- Each `.cpp` file is compiled separately.
- The linker resolves symbols across object files.
- Header files usually contain declarations, not duplicated definitions.
- Templates are special because definitions usually need to be visible at the point of instantiation.

#### Practice projects

1. Split a calculator into headers and source files.
2. Create and fix a duplicate symbol error.
3. Create and fix an unresolved external symbol error.
4. Create a header-only template utility.

#### Exit criteria

You can explain why this causes a linker problem when included in multiple `.cpp` files:

```cpp
int global_counter = 0;
```

You can explain why this is safer in a header:

```cpp
extern int global_counter;
```

---

<a id="phase-3-ownership-and-lifetime"></a>
### Phase 3: Ownership and Lifetime

#### Goal

Understand the rules that make C++ powerful and dangerous.

#### Topics

- automatic storage duration
- dynamic storage duration
- static storage duration
- object lifetime
- constructors
- destructors
- RAII
- raw pointers
- references
- `new` and `delete`
- `std::unique_ptr`
- `std::shared_ptr`
- `std::weak_ptr`
- dangling references
- memory leaks
- double delete
- use-after-free
- undefined behavior

#### Mechanisms to master

- Storage is memory.
- Lifetime is the period when an object is valid.
- Ownership is the responsibility to release a resource.
- RAII binds resource lifetime to object lifetime.
- Smart pointers represent ownership policies.
- Raw pointers do not imply ownership by default.

#### Practice projects

1. File wrapper with RAII.
2. Dynamic task list using `std::unique_ptr`.
3. Shared resource graph using `std::shared_ptr` and `std::weak_ptr`.
4. Broken lifetime examples diagnosed with debugger and sanitizer.

#### Exit criteria

You can explain why this is wrong:

```cpp
int& get_value() {
    int value = 42;
    return value;
}
```

You can explain:

- Where `value` is stored.
- When its lifetime ends.
- Why the returned reference dangles.
- Why this is undefined behavior.

---

<a id="phase-4-classes-and-value-semantics"></a>
### Phase 4: Classes and Value Semantics

#### Goal

Learn how to design C++ types that behave correctly.

#### Topics

- class
- struct
- access control
- constructors
- destructors
- member initialization list
- copy constructor
- copy assignment
- move constructor
- move assignment
- rule of zero
- rule of five
- operator overloads
- `explicit`
- `friend`
- `const` member functions
- invariants

#### Mechanisms to master

- A class defines object layout and behavior.
- Constructors establish invariants.
- Destructors release resources.
- Copy operations duplicate state.
- Move operations transfer resources.
- `const` member functions promise not to modify observable state.
- Rule of zero is preferred when standard library members manage resources.

#### Practice projects

1. `Money` value type.
2. `Date` value type.
3. `StringView`-like non-owning view.
4. Small RAII handle wrapper.

#### Exit criteria

You can decide whether a type should be:

- copyable
- movable
- non-copyable
- non-movable
- owning
- non-owning
- value-like
- polymorphic

---

<a id="phase-5-standard-library-core"></a>
### Phase 5: Standard Library Core

#### Goal

Use standard library components as primary building blocks.

#### Topics

- `std::string`
- `std::string_view`
- `std::array`
- `std::vector`
- `std::deque`
- `std::list`
- `std::map`
- `std::unordered_map`
- `std::set`
- `std::unordered_set`
- iterators
- iterator invalidation
- algorithms
- lambdas
- ranges
- `std::span`
- `std::optional`
- `std::variant`
- `std::any`
- `std::tuple`
- `std::chrono`
- `std::filesystem`

#### Mechanisms to master

- Containers own elements.
- Iterators are generalized positions into ranges.
- Algorithms operate through iterator/range abstractions.
- Iterator invalidation is a real correctness problem.
- `string_view` and `span` are non-owning views.
- `optional` expresses absence.
- `variant` models a closed set of possible types.

#### Practice projects

1. CSV parser.
2. Log analyzer.
3. Todo storage engine.
4. File indexer.
5. Command-line search tool.

#### Exit criteria

You can explain when to use:

| Need | Preferred Tool |
|---|---|
| Dynamic contiguous sequence | `std::vector` |
| Fixed-size sequence | `std::array` |
| Non-owning contiguous view | `std::span` |
| Text ownership | `std::string` |
| Non-owning text view | `std::string_view` |
| Key-value lookup by ordering | `std::map` |
| Key-value lookup by hash | `std::unordered_map` |
| Maybe value | `std::optional` |
| One of several known alternatives | `std::variant` |

---

<a id="phase-6-error-handling-and-diagnostics"></a>
### Phase 6: Error Handling and Diagnostics

#### Goal

Learn how C++ code reports failure and how developers diagnose failure.

#### Topics

- compiler diagnostics
- linker diagnostics
- runtime errors
- undefined behavior
- assertions
- exceptions
- `noexcept`
- `std::optional`
- `std::expected`
- `std::error_code`
- logging
- input validation
- boundary checks
- defensive API design

#### Mechanisms to master

- A compiler diagnostic reports violation of language or toolchain rules.
- A linker diagnostic reports unresolved or duplicated symbols.
- A thrown exception transfers control to a matching handler.
- `noexcept` participates in optimization and API contract design.
- `optional` expresses absence.
- `expected` expresses value-or-error.
- Undefined behavior is not a recoverable error model.

#### Practice projects

1. Robust config parser.
2. CLI validator.
3. File loading API with `std::expected`.
4. Error-reporting layer with user-friendly messages.

#### Exit criteria

You can classify errors as:

- compile-time error
- link-time error
- runtime exception
- failed assertion
- undefined behavior
- logic error
- invalid input

---

<a id="phase-7-generic-programming"></a>
### Phase 7: Generic Programming

#### Goal

Learn how C++ expresses reusable code at compile time.

#### Topics

- function templates
- class templates
- template argument deduction
- explicit specialization
- partial specialization
- non-type template parameters
- `typename`
- dependent names
- SFINAE awareness
- concepts
- requires expressions
- type traits
- `constexpr`
- `consteval`
- `if constexpr`

#### Mechanisms to master

- Templates are patterns for generating code.
- Instantiation happens when a concrete use requires generated code.
- Concepts constrain templates and improve diagnostics.
- `constexpr` allows computation during compilation when conditions are met.
- Type traits expose compile-time facts about types.

#### Practice projects

1. Generic `max_value`.
2. Type-safe numeric wrapper.
3. Constrained serialization utility.
4. Compile-time configuration table.
5. Small generic algorithm library.

#### Exit criteria

You can explain why this template fails only when instantiated:

```cpp
template <typename T>
void print_size(const T& value) {
    std::cout << value.size() << '\n';
}
```

---

<a id="phase-8-runtime-polymorphism"></a>
### Phase 8: Runtime Polymorphism

#### Goal

Understand object-oriented C++ as a runtime dispatch mechanism, not just a class syntax.

#### Topics

- inheritance
- virtual functions
- abstract classes
- interfaces
- override
- final
- virtual destructors
- object slicing
- dynamic dispatch
- vtable mental model
- composition vs inheritance
- type erasure awareness

#### Mechanisms to master

- Inheritance creates an is-a relationship only when substitutability is valid.
- Virtual dispatch selects an override at runtime through dynamic type.
- Base classes used polymorphically need virtual destructors.
- Passing derived objects by value to base parameters slices the object.
- Composition is often safer than inheritance.

#### Practice projects

1. Shape renderer.
2. Payment strategy interface.
3. Plugin-style command system.
4. Logger interface with multiple sinks.

#### Exit criteria

You can explain why this is dangerous:

```cpp
struct Base {
    ~Base() = default;
};

struct Derived : Base {
    std::vector<int> values;
};

Base* object = new Derived{};
delete object;
```

---

<a id="phase-9-build-and-package-engineering"></a>
### Phase 9: Build and Package Engineering

#### Goal

Use CMake and package managers like an engineer.

#### Topics

- target-based CMake
- `target_sources`
- `target_include_directories`
- `target_compile_features`
- `target_compile_options`
- `target_link_libraries`
- interface libraries
- static libraries
- shared libraries
- object libraries
- CMake presets
- CTest
- install rules
- export targets
- `find_package`
- vcpkg
- Conan
- dependency versioning

#### Mechanisms to master

- CMake targets model buildable or linkable units.
- Usage requirements propagate through linked targets.
- Include paths and compile definitions should belong to targets.
- Package managers integrate dependencies into the build graph.
- Install/export rules are needed for reusable libraries.

#### Practice projects

1. Convert one-file project into a library plus executable.
2. Add GoogleTest through CMake.
3. Add a dependency through vcpkg.
4. Package a small library with install/export targets.
5. Build the same project in debug and release presets.

#### Exit criteria

You can explain why this is better:

```cmake
target_link_libraries(app PRIVATE my_library)
```

than manually copying include paths and library paths into multiple places.

---

<a id="phase-10-testing-debugging-and-quality"></a>
### Phase 10: Testing, Debugging, and Quality

#### Goal

Make correctness observable.

#### Topics

- GoogleTest
- Catch2
- CTest
- test fixture
- assertions
- unit tests
- integration tests
- regression tests
- debugger breakpoints
- watches
- call stack
- stepping
- AddressSanitizer
- UndefinedBehaviorSanitizer
- ThreadSanitizer
- clang-tidy
- clang-format
- MSVC warnings
- static analysis

#### Mechanisms to master

- Tests encode expected behavior.
- Debuggers observe execution state.
- Sanitizers instrument compiled code to detect runtime bugs.
- Static analysis detects suspicious code before execution.
- Formatters reduce style noise.

#### Practice projects

1. Test a parser.
2. Test a value type.
3. Test error paths.
4. Debug a dangling reference.
5. Detect out-of-bounds access with a sanitizer.
6. Run CTest from command line.

#### Exit criteria

You can create a bug, reproduce it, isolate it, test the fix, and explain the failure mechanism.

---

<a id="phase-11-concurrency-and-memory-model"></a>
### Phase 11: Concurrency and Memory Model

#### Goal

Learn C++ concurrency without treating it as magic.

#### Topics

- `std::thread`
- `std::jthread`
- mutex
- lock guard
- scoped lock
- condition variable
- future
- promise
- async
- atomics
- memory order
- data race
- deadlock
- thread safety
- task-based design
- coroutine awareness

#### Mechanisms to master

- A data race is undefined behavior.
- Mutexes protect shared mutable state.
- Atomics provide operations with memory ordering rules.
- `std::jthread` improves thread lifetime management.
- Condition variables coordinate state changes.
- Coroutines are not threads.

#### Practice projects

1. Concurrent task queue.
2. Producer-consumer simulation.
3. Thread-safe logger.
4. File processing pipeline.
5. Race-condition demonstration detected with ThreadSanitizer when available.

#### Exit criteria

You can explain why this is unsafe:

```cpp
int counter = 0;

void increment() {
    ++counter;
}
```

when called from multiple threads without synchronization.

---

<a id="framework-and-domain-roadmap"></a>
## 12. Framework and Domain Roadmap

Do not learn all frameworks at once.

Pick one primary track after finishing the core language, standard library, build, and testing phases.

<a id="qt-track-desktop-and-cross-platform-gui"></a>
### 12.1 Qt Track: Desktop and Cross-Platform GUI

#### Learn when

Choose this if you want desktop apps, tools, internal software, cross-platform UI, or embedded GUI.

#### Required C++ base

- classes
- RAII
- signals and slots concept
- event loop
- object ownership
- CMake
- model/view basics

#### Learn

- Qt Core
- QObject ownership
- signals and slots
- Qt Widgets
- Qt Quick and QML
- resources
- deployment
- model/view architecture
- threading in Qt

#### Project idea

Build a desktop project manager with:

- local file storage
- searchable task list
- timeline view
- settings
- export feature
- tests for the non-UI core

---

<a id="boost-track-advanced-libraries-and-portable-infrastructure"></a>
### 12.2 Boost Track: Advanced Libraries and Portable Infrastructure

#### Learn when

Choose this if you want stronger library engineering, networking, parsing, async I/O, or portable utilities.

#### Required C++ base

- templates
- standard library
- RAII
- CMake
- error handling
- concurrency

#### Learn

- Boost.Asio
- Boost.Program_options
- Boost.Filesystem awareness
- Boost.Beast
- Boost.Container
- Boost.Serialization
- Boost.Test awareness

#### Project idea

Build a local HTTP service or async network tool with:

- command-line options
- async I/O
- structured logging
- test coverage
- package-managed dependencies

---

<a id="unreal-engine-track-game-development"></a>
### 12.3 Unreal Engine Track: Game Development

#### Learn when

Choose this if you want gameplay programming, interactive simulations, or engine-based real-time applications.

#### Required C++ base

- classes
- inheritance
- virtual dispatch
- memory/lifetime
- templates awareness
- build system awareness
- debugging

#### Learn

- Unreal object model
- reflection macros
- Actors and Components
- gameplay framework
- delegates
- containers
- asset pipeline
- editor workflow
- Blueprints and C++ boundary

#### Project idea

Build a small gameplay prototype with:

- C++ gameplay classes
- components
- input
- UI
- save/load
- performance profiling

---

<a id="ros-2-track-robotics"></a>
### 12.4 ROS 2 Track: Robotics

#### Learn when

Choose this if you want robotics, autonomous systems, sensors, simulation, or distributed real-time-ish systems.

#### Required C++ base

- classes
- RAII
- concurrency
- CMake
- package structure
- messages and serialization awareness
- Linux awareness

#### Learn

- nodes
- topics
- services
- actions
- parameters
- launch files
- rclcpp
- executors
- QoS
- simulation integration
- testing nodes

#### Project idea

Build a simulated robot data pipeline with:

- sensor publisher
- processing node
- command service
- logging
- replayable test data
- deterministic test cases

---

<a id="systems-tooling-track-cli-files-processes-and-performance"></a>
### 12.5 Systems Tooling Track: CLI, Files, Processes, and Performance

#### Learn when

Choose this if you want tools, backend-adjacent native utilities, compilers, build tools, developer tools, or performance-sensitive systems.

#### Required C++ base

- standard library
- file I/O
- error handling
- CMake
- testing
- profiling
- memory model

#### Learn

- CLI parsing
- filesystem
- process model
- logging
- serialization
- benchmarking
- profiling
- static and dynamic libraries

#### Project idea

Build a high-performance local code indexer with:

- directory scanning
- incremental indexing
- query mode
- JSON output
- tests
- benchmark suite
- CI

---

<a id="project-roadmap"></a>
## 13. Project Roadmap

<a id="project-1-cmake-console-starter"></a>
### Project 1: CMake Console Starter

#### Goal

Create confidence in the build pipeline.

#### Features

- `src/main.cpp`
- CMake target
- debug and release presets
- compiler warnings
- README
- run command

#### Skills

- configure
- build
- run
- diagnose compile error
- diagnose linker error

---

<a id="project-2-file-based-cli-utility"></a>
### Project 2: File-Based CLI Utility

#### Goal

Practice standard library and error handling.

#### Features

- input file
- output report
- command-line arguments
- error messages
- tests

#### Skills

- `std::filesystem`
- `std::string`
- `std::vector`
- `std::unordered_map`
- `std::optional`
- exceptions or `std::expected`

---

<a id="project-3-tested-library-plus-executable"></a>
### Project 3: Tested Library plus Executable

#### Goal

Learn reusable project organization.

#### Features

- `include/`
- `src/`
- `tests/`
- library target
- executable target
- GoogleTest
- CTest

#### Skills

- target-based CMake
- headers and source files
- library boundaries
- testing

---

<a id="project-4-generic-data-processing-engine"></a>
### Project 4: Generic Data Processing Engine

#### Goal

Practice templates, concepts, algorithms, and clean APIs.

#### Features

- generic pipeline
- constrained templates
- multiple input formats
- test suite
- benchmark

#### Skills

- templates
- concepts
- iterators
- ranges
- value semantics

---

<a id="project-5-concurrent-work-queue"></a>
### Project 5: Concurrent Work Queue

#### Goal

Practice concurrency safely.

#### Features

- task queue
- worker threads
- graceful shutdown
- logging
- tests
- stress test

#### Skills

- `std::jthread`
- mutex
- condition variable
- atomics awareness
- thread-safe design

---

<a id="project-6-domain-capstone"></a>
### Project 6: Domain Capstone

Choose one:

| Track | Capstone |
|---|---|
| Qt | Desktop productivity app |
| Boost | Async network service |
| Unreal | Gameplay prototype |
| ROS 2 | Simulated robot pipeline |
| Systems | Code indexer or build tool |
| Library | Header-only or compiled utility library |

A resume-quality capstone should include:

- clear problem statement
- architecture diagram
- source/test separation
- build instructions
- dependency management
- tests
- CI
- debugging notes
- performance or correctness discussion
- documentation
- release artifact or demo

---

<a id="weekly-study-rhythm"></a>
## 14. Weekly Study Rhythm

Use a 5-day cycle.

### Day 1: Concept and mechanism

- Read one official documentation section.
- Write a short mechanism note.
- Identify compile-time and runtime behavior.

### Day 2: Small code examples

- Write 3 to 5 small examples.
- Predict output before running.
- Trigger at least one error intentionally.

### Day 3: Multi-file practice

- Move code into headers and source files.
- Build with CMake.
- Explain symbols and dependencies.

### Day 4: Tests and diagnostics

- Add tests.
- Run warnings.
- Debug one failure.
- Record error messages and fixes.

### Day 5: Mini project integration

- Build a small feature.
- Refactor safely.
- Write study notes.
- Update checklist.

---

<a id="folder-structure-for-learning"></a>
## 15. Folder Structure for Learning

Recommended repository organization:

```text
cpp-learning/
  AGENTS.MD
  CMakeLists.txt
  CMakePresets.json
  cmake/
    compiler-options.cmake
  docs/
    roadmap/
      modern-cpp-engineering-roadmap.md
    chapters/
    cheatsheets/
  examples/
    phase-01-language-core/
    phase-02-compilation-model/
    phase-03-lifetime/
    phase-04-classes/
    phase-05-standard-library/
  include/
    cpp_learning/
  src/
    main.cpp
  tests/
    CMakeLists.txt
  projects/
    cli-file-tool/
    tested-library/
    concurrent-work-queue/
    capstone/
```

Rule:

- `examples/` is for small learning examples.
- `projects/` is for integrated projects.
- `docs/chapters/` is for full teaching guides.
- `docs/cheatsheets/` is for standalone quick references.
- Do not merge guides and cheatsheets unless explicitly requested.

---

<a id="official-documentation-reading-map"></a>
## 16. Official Documentation Reading Map

<a id="standard-cpp-and-language-references"></a>
## 16.1 Standard C++ and language references

| Source | Use For |
|---|---|
| ISO C++ Foundation | Modern C++ direction, standards context, official community material |
| A Tour of C++ | Big-picture modern C++ overview |
| C++ Core Guidelines | Safety, resource management, interfaces, lifetime, concurrency, style |
| cppreference | Language and standard library reference |
| MSVC language conformance | Windows/MSVC standard support |
| GCC C++ standards support | Cross-compiler standard support |
| Clang C++ status | Cross-compiler standard support |

Primary links:

- https://isocpp.org/
- https://isocpp.org/tour
- https://isocpp.org/guidelines
- https://en.cppreference.com/w/cpp
- https://learn.microsoft.com/en-us/cpp/overview/visual-cpp-language-conformance
- https://www.gnu.org/software/gcc/projects/cxx-status.html
- https://clang.llvm.org/cxx_status.html

<a id="build-package-and-test-tools"></a>
## 16.2 Build, package, and test tools

| Source | Use For |
|---|---|
| CMake documentation | Build system, targets, presets, testing, install/export |
| GoogleTest documentation | Unit testing and mocking |
| Catch2 documentation | Lightweight testing alternative |
| vcpkg documentation | Dependency management on Windows and CMake integration |
| Conan documentation | Cross-platform and decentralized package management |

Primary links:

- https://cmake.org/cmake/help/latest/
- https://cmake.org/cmake/help/latest/guide/tutorial/index.html
- https://google.github.io/googletest/
- https://github.com/catchorg/Catch2
- https://vcpkg.io/en/docs/README.html
- https://docs.conan.io/2/

<a id="debugging-and-runtime-diagnostics"></a>
## 16.3 Debugging and runtime diagnostics

| Source | Use For |
|---|---|
| MSVC debugger documentation | Windows debugging workflow |
| AddressSanitizer documentation | Memory error detection |
| MemorySanitizer documentation | Uninitialized memory detection |
| ThreadSanitizer documentation | Data race detection |
| clang-tidy documentation | Static analysis |
| clang-format documentation | Formatting |

Primary links:

- https://learn.microsoft.com/en-us/visualstudio/debugger/
- https://clang.llvm.org/docs/AddressSanitizer.html
- https://clang.llvm.org/docs/MemorySanitizer.html
- https://clang.llvm.org/docs/ThreadSanitizer.html
- https://clang.llvm.org/extra/clang-tidy/
- https://clang.llvm.org/docs/ClangFormat.html

<a id="frameworks-and-domains"></a>
## 16.4 Frameworks and domains

| Source | Use For |
|---|---|
| Qt documentation | Desktop GUI and cross-platform application development |
| Boost documentation | Advanced libraries, networking, utilities, portable infrastructure |
| Unreal Engine C++ documentation | Game engine C++ and reflection-driven architecture |
| ROS 2 documentation | Robotics, distributed nodes, rclcpp |

Primary links:

- https://doc.qt.io/qt-6/
- https://doc.qt.io/qt-6/gettingstarted.html
- https://doc.qt.io/qt-6/classes.html
- https://www.boost.org/doc/libs/latest/
- https://dev.epicgames.com/documentation/unreal-engine/programming-with-cplusplus-in-unreal-engine
- https://docs.ros.org/en/ros2_documentation/rolling/Concepts/Basic/About-Client-Libraries.html

---

<a id="skill-assessment-matrix"></a>
## 17. Skill Assessment Matrix

| Skill | Beginner Signal | Intermediate Signal | Strong Signal |
|---|---|---|---|
| Build model | Can run CMake | Can explain configure/generate/build | Can debug link errors |
| Lifetime | Knows stack vs heap | Explains dangling references | Designs RAII types |
| Classes | Writes classes | Implements copy/move | Applies rule of zero |
| STL | Uses vector/map | Understands iterator invalidation | Chooses containers by workload |
| Error handling | Uses exceptions | Designs error APIs | Distinguishes UB from recoverable errors |
| Templates | Writes simple templates | Uses concepts | Designs generic libraries |
| CMake | Builds executable | Builds library and tests | Exports reusable package |
| Testing | Writes simple tests | Tests edge cases | Designs testable architecture |
| Debugging | Uses breakpoints | Reads call stack and memory | Reproduces and isolates bugs |
| Concurrency | Starts threads | Synchronizes state | Explains data races and memory order |
| Frameworks | Follows tutorials | Understands framework object model | Builds domain project |

---

<a id="common-wrong-learning-paths"></a>
## 18. Common Wrong Learning Paths

<a id="memorizing-syntax-without-build-knowledge"></a>
## 18.1 Memorizing syntax without build knowledge

Wrong path:

```text
Learn variables, loops, classes, templates, STL, and then suddenly fail when a linker error appears.
```

Correct path:

```text
Learn syntax together with translation units, headers, object files, and linking.
```

<a id="learning-raw-pointers-before-ownership"></a>
## 18.2 Learning raw pointers before ownership

Wrong path:

```text
Treat pointers as "just addresses" and use new/delete everywhere.
```

Correct path:

```text
Learn ownership, lifetime, RAII, smart pointers, and non-owning raw pointers.
```

<a id="learning-frameworks-too-early"></a>
## 18.3 Learning frameworks too early

Wrong path:

```text
Start with Unreal or Qt before understanding constructors, destructors, references, virtual functions, and CMake.
```

Correct path:

```text
Master core C++ mechanisms first, then learn the framework object model.
```

<a id="treating-cpp-as-algorithm-practice-only"></a>
## 18.4 Treating C++ as algorithm practice only

Wrong path:

```text
Only solve LeetCode-style problems.
```

Correct path:

```text
Build projects with files, libraries, tests, packages, errors, debugging, and documentation.
```

<a id="trusting-ai-output-without-toolchain-verification"></a>
## 18.5 Trusting AI output without toolchain verification

Wrong path:

```text
Accept generated code because it looks plausible.
```

Correct path:

```text
Build it, test it, read diagnostics, verify with official docs, and explain the mechanism.
```

---

<a id="how-to-use-codex-safely"></a>
## 19. How to Use Codex Safely

When asking Codex to modify files, always specify:

- repository root
- exact files allowed to change
- files forbidden to change
- whether tests should be added
- whether CMake may be edited
- whether dependencies may be installed
- commands to run
- validation criteria
- final report format

Safe prompt pattern:

```text
You are working in this repository:

D:\Cpp-fundamental

Modify only these files:

<exact file list>

Do not modify:

<protected file list>

Before editing, inspect the relevant files and report the plan.

After editing, run:

<commands>

Final response must include:

- files changed
- validation commands
- command results
- remaining risks

Do not commit.
Do not run git reset.
Do not run git clean.
```

Use Codex to accelerate:

- boilerplate setup
- CMake wiring
- test scaffolding
- refactoring with clear scope
- diagnostics investigation
- documentation generation

Do not use Codex to skip:

- understanding compiler errors
- reading official docs
- explaining lifetime and ownership
- verifying generated code
- running tests
- reviewing diffs

---

<a id="final-target-state"></a>
## 20. Final Target State

At the end of the roadmap, you should be able to create a project like this:

```text
capstone-project/
  CMakeLists.txt
  CMakePresets.json
  cmake/
    compiler-options.cmake
  include/
    project_name/
      public_api.hpp
  src/
    public_api.cpp
    internal_module.cpp
  app/
    main.cpp
  tests/
    CMakeLists.txt
    public_api_tests.cpp
  docs/
    architecture.md
    build-and-run.md
  README.md
```

The project should support:

- CMake configure/build/test
- debug and release builds
- warnings enabled
- tests through CTest
- documented public API
- clear ownership model
- robust error handling
- reproducible setup
- one domain-specific feature set
- clean Git history

Final standard:

You are not just able to write C++ snippets.

You are able to build, reason about, test, debug, and maintain a real C++ system.

---

<a id="recommended-first-next-step"></a>
## 21. Recommended First Next Step

Start with Phase 0 and Phase 1.

Immediate task:

1. Confirm CLion uses MSVC.
2. Confirm CMake configures successfully.
3. Build and run `cpp_fundamental_app`.
4. Create the first guide: `C++ Chapter 01: Toolchain, Build Pipeline, and Program Execution`.
5. Create small examples for:
   - compiler error
   - linker error
   - runtime output
   - debug vs release build
6. Write a short note explaining the path from `main.cpp` to `.exe`.

Do not begin Qt, Unreal, Boost, or ROS 2 before this foundation is stable.

---

<a id="confirmed-phase-0-and-phase-1-chapter-expansion"></a>
## 22. Confirmed Phase 0 and Phase 1 Chapter Expansion

This section preserves the existing Chapter 1 and Chapter 2 materials as baseline chapters and corrects the early roadmap by adding the missing Phase 1 language coverage through later chapters instead of replacing existing work.

### 22.1 Why the early chapters need expansion

Chapter 1 and Chapter 2 are useful baseline chapters, but they do not exhaust the early learning foundation for a JavaScript, TypeScript, Python, and React learner moving into modern C++ engineering.

Chapter 1 establishes the Phase 0 build and toolchain baseline: source text, translation, executable output, root CMake integration, compiler diagnostics, linker diagnostics, runtime output, and CLion-oriented workflow.

Chapter 2 establishes the first Phase 1 language-mechanism baseline: objects, values, variables, types, initialization, assignment, expressions, scope, and automatic lifetime at an introductory level.

The correction is not to delete or rewrite Chapter 1 or Chapter 2. The correction is to preserve them and add Chapter 3 through Chapter 8 to cover the remaining Phase 1 material with the same mechanism-first, runnable, root-visible CMake discipline.

### 22.2 Official-source-backed topic basis

The early-stage sequence is grounded in these authoritative topic families:

- cppreference basic concepts, language overview, declarations, definitions and ODR, objects, fundamental types, initialization, expressions, statements, operators, implicit conversions, value categories, scope, namespaces, functions, references, pointers, arrays, object lifetime, and storage duration.
- C++ Core Guidelines ES.20, ES.23, and ES.46 for initialization and narrowing guidance.
- CMake documentation for `add_subdirectory`, `add_executable`, `target_compile_features`, `target_include_directories`, `target_compile_options`, `enable_testing`, `add_test`, and CTest.
- Microsoft Learn documentation for `/W4`, `/permissive-`, `/Zc:__cplusplus`, and `/EHsc`.

If a future prompt asks for a version-sensitive claim that is not checked against those sources, the claim must be marked `Verification Needed`.

### 22.3 Preserve existing chapters

Preserve these baseline chapters:

| Existing chapter | Preserve as | Reason |
| --- | --- | --- |
| Chapter 01: Preliminaries: From Source Text to Executable Program | Phase 0 build and toolchain baseline | It already anchors the learner in source files, CMake, MSVC, CLion, compile/link/runtime boundaries, and a runnable lab target. |
| Chapter 02: Objects, Types, Initialization, and Expressions | First Phase 1 language-mechanism baseline | It already introduces the object/type/value/initialization/expression model and a root-visible lab target. |

Do not mark either chapter as a failed draft. Do not rename their targets. Do not remove their examples. Add clarification appendices when their boundaries need to be made explicit.

### 22.4 Corrected Phase 0 + Phase 1 chapter sequence

Use this corrected early-stage sequence:

| Chapter | Title | Phase role |
| --- | --- | --- |
| Chapter 01 | Preliminaries: From Source Text to Executable Program | Phase 0 build/toolchain baseline. |
| Chapter 02 | Objects, Types, Initialization, and Expressions | Phase 1 language-mechanism baseline. |
| Chapter 03 | Fundamental Types, Literals, auto, const, and Initialization Details | Complete early type and initialization depth not covered by Chapter 2. |
| Chapter 04 | Operators, Expressions, Conversions, and Value Categories | Expand operators, precedence, conversions, and value categories. |
| Chapter 05 | Statements, Control Flow, and Basic I/O | Cover statements, conditions, loops, `std::cout`, and `std::cin`. |
| Chapter 06 | Functions, Parameters, Return Values, and Call Stack | Cover function declarations, definitions, parameters, returns, and stack reasoning. |
| Chapter 07 | Scope, Namespaces, and Multi-File Preparation | Prepare for headers, source files, namespaces, declarations, definitions, and translation units. |
| Chapter 08 | Arrays, References, Pointers, const, and Lifetime Boundaries | Introduce arrays, references, pointers, address-of, dereference, `nullptr`, const boundaries, and lifetime risks. |

Chapter 1 and Chapter 2 remain baseline chapters. Chapter 3 onward fills the missing Phase 1 coverage.

### 22.5 Topic-to-chapter coverage matrix

The detailed required topic-to-chapter matrix is maintained in `docs/roadmap/phase-0-phase-1-coverage-expansion.md`. The planning summary is:

| Topic group | Official basis | Current status | Target chapter | Action | Reason |
| --- | --- | --- | --- | --- | --- |
| Build, configure, target visibility, diagnostics, executable output, and CTest basics | CMake and Microsoft Learn | covered but needs appendix | Chapter 01 | append clarification | Chapter 1 is the correct Phase 0 baseline but should explicitly state its boundary and root-visible workflow. |
| Objects, values, variables, types, initialization, assignment, expressions, scope, and automatic lifetime | cppreference basic concepts and object model | covered but needs appendix | Chapter 02 | append clarification | Chapter 2 is the correct first Phase 1 baseline but should explicitly say it is not all of Phase 1. |
| Fundamental types, literals, `auto`, `const`, and initialization details | cppreference fundamental types and initialization pages | partially covered | Chapter 03 | add new chapter coverage | Chapter 2 introduces these topics, while Chapter 3 should deepen them. |
| Operators, precedence, implicit conversions, `static_cast`, narrowing, `sizeof`, and value categories | cppreference operators, conversions, and value categories; C++ Core Guidelines ES.46 | partially covered | Chapter 04 | add new chapter coverage | Chapter 2 introduces expressions, while Chapter 4 should make operator and conversion reasoning systematic. |
| Statements, `if`, `switch`, loops, and basic I/O | cppreference statements and language overview | missing | Chapter 05 | add new chapter coverage | Control flow and input need their own runnable lab. |
| Functions, declarations, definitions, parameters, returns, and call stack | cppreference functions, declarations, definitions, and ODR | missing | Chapter 06 | add new chapter coverage | Function mechanics should appear before multi-file ownership and lifetime topics deepen. |
| Scope, namespaces, translation units, includes, and header/source preparation | cppreference scope, namespaces, declarations, definitions, and basic concepts | partially covered | Chapter 07 | add new chapter coverage | Chapter 1 and Chapter 2 preview these boundaries; Chapter 7 should make them explicit. |
| Arrays, references, pointers, address-of, dereference, `nullptr`, const pointer boundaries, and lifetime risk awareness | cppreference arrays, references, pointers, lifetime, and storage duration | missing | Chapter 08 | add new chapter coverage | These are necessary Phase 1 boundaries but should be taught as awareness and safe use, not deep manual memory management. |
| Constructors, destructors, RAII in depth, templates, STL containers in depth, exceptions in depth, inheritance, virtual dispatch, concurrency, frameworks, package managers, and install/export packaging | Later official documentation families | delay intentionally | Later phases | delay to later phase | These topics depend on the early object, expression, scope, function, and lifetime model. |

### 22.6 What should not be taught too early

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

### 22.7 Build / Run / Debug requirement for every chapter

Every future chapter must have:

- one root-visible CMake target;
- one main runnable lab;
- clear Build / Run / Debug instructions;
- CTest registration when appropriate;
- no requirement to open a chapter folder separately in CLion.

The learner should open:

```text
D:/Cpp-fundamental
```

Then select the chapter target from the root CMake project.

### 22.8 Prompt-writing rule for future chapter generation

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

### 22.9 Final corrected early-stage learning model

The corrected early-stage model is:

```text
Phase 0 proves the toolchain and project workflow.
Phase 1 builds the language mechanism foundation through small runnable labs.
Chapter 1 and Chapter 2 are preserved baselines.
Chapter 3 through Chapter 8 fill the missing early language coverage.
Every chapter must remain buildable, runnable, debuggable, and visible from the root CMake project.
```
