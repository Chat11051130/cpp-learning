# Chapter 2: Objects, Types, Initialization, and Expressions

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
  - [10.1 Object, value, variable, and type](#section-10-1)
  - [10.2 Declarations, definitions, and initialization](#section-10-2)
  - [10.3 Default, copy, direct, and list initialization](#section-10-3)
  - [10.4 Assignment is not initialization](#section-10-4)
  - [10.5 Fundamental types and literal values](#section-10-5)
  - [10.6 Expressions, operators, and result values](#section-10-6)
  - [10.7 Basic implicit conversions and narrowing risk](#section-10-7)
  - [10.8 Scope and automatic storage duration](#section-10-8)
  - [10.9 Observing values with output and the debugger](#section-10-9)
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

| Artifact | Kind | Role in this chapter | Verification method |
| --- | --- | --- | --- |
| `chapters/02-objects-types-initialization/learning-guide.md` | Real file | This teaching guide for Chapter 2. | Confirm the file exists and has the required section structure. |
| `chapters/02-objects-types-initialization/CMakeLists.txt` | Real file | Connects Chapter 2 to the root-managed chapter tree. | Confirm it contains `add_subdirectory(labs)`. |
| `chapters/02-objects-types-initialization/labs/CMakeLists.txt` | Real file | Connects Chapter 2 labs to the object/type lab. | Confirm it contains `add_subdirectory(object-type-inspector)`. |
| `chapters/02-objects-types-initialization/labs/object-type-inspector/CMakeLists.txt` | Real file | Defines the `chapter02_object_type_inspector` executable and test. | Configure the root CMake preset or inspect the target definition. |
| `chapters/02-objects-types-initialization/labs/object-type-inspector/include/chapter02/object_report.hpp` | Real file | Declares the report data object and lab functions. | Build the target or inspect the include path and declarations. |
| `chapters/02-objects-types-initialization/labs/object-type-inspector/src/object_report.cpp` | Real file | Implements the Chapter 2 object, type, initialization, expression, scope, and output observations. | Build and run `chapter02_object_type_inspector`. |
| `chapters/02-objects-types-initialization/labs/object-type-inspector/src/main.cpp` | Real file | Provides the program entry point for the lab. | Build and run `chapter02_object_type_inspector`. |
| `chapters/CMakeLists.txt` | Real file | Makes Chapter 2 reachable from the repository root. | Confirm it contains `add_subdirectory(02-objects-types-initialization)`. |
| `Snippet: initialization forms` | Conceptual snippet | Demonstrates default, copy, direct, and list initialization without pretending to be a real file. | Read the snippet and predict compile-time behavior. |
| `Snippet: assignment after initialization` | Conceptual snippet | Separates initialization from assignment. | Read the snippet and predict object state changes. |
| `Terminal: root configure/build/test commands` | Terminal commands | Shows the intended CLion-compatible validation path. | Run the commands from `D:/Cpp-fundamental`. |
| `Output: object/type report` | Expected output | Shows the lab output shape for beginner inspection. | Compare with the executable output when the toolchain is available. |

## 1. Chapter Scope and Technical Boundaries

This chapter teaches the first C++ model that every later chapter depends on: a program manipulates objects, each object has a type, initialization creates an initial state, expressions compute result values, and block scope controls which names and automatic objects are available.

The chapter covers:

- local objects with fundamental types and `std::string`;
- variables as names introduced by declarations;
- definitions that create objects;
- default, copy, direct, and list initialization;
- assignment after initialization;
- `const` local objects;
- arithmetic, comparison, conversion, and `sizeof` expressions;
- block scope and automatic storage duration;
- observation through `std::cout`, CTest, and debugger inspection;
- root-managed CMake integration for the Chapter 2 lab.

The chapter excludes:

- classes with user-defined constructors or destructors;
- dynamic allocation with `new` or `delete`;
- smart pointers;
- templates;
- STL containers beyond a small use of `std::string`;
- advanced formatting libraries;
- undefined-behavior experiments that require reading uninitialized values;
- build-system redesign outside the Chapter 2 subdirectory chain.

The C++ standard baseline is C++20. The project context is CLion on Windows with CMake and the MSVC compiler toolchain, while the lab keeps warning options for non-MSVC compilers so the source remains portable enough for later cross-compiler checks.

## 2. Why This Chapter Matters

Most beginner C++ bugs come from losing track of a simple question: which object exists, what type does it have, when did its lifetime begin, what value does it currently hold, and which expression changed or observed it?

If those questions are unclear, later topics become confusing. References look mysterious, constructors feel magical, containers seem unpredictable, and compiler diagnostics appear disconnected from the source code. This chapter builds the vocabulary and evidence habit needed before those later topics arrive.

The lab is intentionally small. It does not try to be a useful application. Its job is to make local objects observable:

- an `int` score is initialized and then assigned a new value;
- a `const int` limit is initialized once and only read afterward;
- `double` values show arithmetic expressions and conversion boundaries;
- `sizeof` shows that a type affects object representation size;
- an inner block shows scope and automatic lifetime boundaries;
- CMake exposes the target from the repository root so CLion treats the source files as part of the project.

## 3. Prerequisite Contract

Before starting this chapter, you should already be able to:

- open `D:/Cpp-fundamental` as the root project in CLion;
- identify `CMakeLists.txt` files and understand that `add_subdirectory` connects subprojects;
- build and run a simple executable target;
- read a small `main.cpp` file;
- recognize `#include`, `int main()`, function calls, and `std::cout` output from Chapter 1.

You do not need to understand classes, constructors, references, templates, or heap allocation yet. This chapter deliberately avoids them except where the compiler and standard library require basic vocabulary.

## 4. Learning Objectives

After finishing this chapter, you should be able to:

1. Explain the difference between an object, a value, a variable, and a type.
2. Identify which declarations are also definitions.
3. Explain why initialization is not the same operation as assignment.
4. Choose list initialization when you want the compiler to reject narrowing.
5. Predict the result type and value category of simple arithmetic and comparison expressions at a beginner level.
6. Recognize basic implicit conversions and describe why narrowing can lose information.
7. Explain when block-scope automatic objects begin and end their lifetime.
8. Use output and the debugger to inspect object values without confusing observation with the language rule itself.
9. Build and run `chapter02_object_type_inspector` from the root CMake project.

## 5. Learning Sequence

Study this chapter in this order:

1. Start with object, value, variable, and type. These words appear everywhere in C++ diagnostics.
2. Separate declarations from definitions. This tells you whether a statement merely introduces a name or creates storage.
3. Compare initialization forms. This gives you control over the first value of an object.
4. Separate assignment from initialization. This prevents a common beginner mistake.
5. Study fundamental types and literals. This explains why `37`, `37.0`, and `"text"` are not the same kind of source expression.
6. Study expressions and operators. This connects source syntax to computed result values.
7. Study conversions and narrowing. This explains why a result can change type before you store it.
8. Study scope and automatic storage duration. This tells you where names and local objects stop being usable.
9. Observe values through output and debugging. This turns the model into an inspection habit.

## 6. Core Terminology and Mechanism Layers

| Term | Layer | Working definition for this chapter |
| --- | --- | --- |
| Object | Object model | A region of storage with a type, lifetime, and value representation. |
| Value | Runtime and type system | The information represented by an object or produced by an expression. |
| Variable | Name binding | A named object or reference introduced by a declaration. This chapter uses named local objects. |
| Type | Type system | A compile-time classification that controls valid operations, object size rules, conversions, and interpretation of stored bits. |
| Declaration | Translation-unit structure | A source construct that introduces a name and its type information. |
| Definition | Translation-unit and object model | A declaration that also creates an entity such as an object or function body. |
| Initialization | Object lifetime | The process that gives an object its initial state when it is created. |
| Assignment | Runtime operation | An operation that changes the value of an already-existing object. |
| Expression | Compile-time and runtime | Source syntax that is type-checked and produces a result value or designates an entity. |
| Scope | Name lookup | The region of source code where a name can be found. |
| Automatic storage duration | Storage duration | Storage for a block-scope local object that is obtained on entry to its block and released when the block exits. |

## 7. Underlying Execution Model

For this chapter, use this model:

1. CMake configures a build tree from the root `CMakeLists.txt`.
2. `add_subdirectory(chapters)` enters the chapter tree.
3. `add_subdirectory(02-objects-types-initialization)` enters the Chapter 2 directory.
4. The lab CMake file defines the executable target `chapter02_object_type_inspector`.
5. The compiler compiles `src/main.cpp` and `src/object_report.cpp` as separate translation units.
6. The header `include/chapter02/object_report.hpp` is included into both translation units where declarations are needed.
7. The linker combines the compiled object files into one executable.
8. At runtime, `main` calls `buildObjectReport`, local automatic objects are created and initialized, expressions compute values, the function returns an `ObjectReport`, and `printObjectReport` observes the result through `std::cout`.

Terminal:

```bash
cmake --preset clion-msvc-debug
cmake --build --preset clion-msvc-debug
ctest --preset clion-msvc-debug --output-on-failure
```

## 8. Recommended Practice Structure

Use the lab in short passes:

1. Build the target without editing it.
2. Run the executable and read each output line as evidence of one mechanism.
3. Set a breakpoint at the start of `buildObjectReport`.
4. Step over each statement and watch the local variables.
5. Predict each output line before it is printed.
6. Make one temporary local edit at a time in your own experiment branch or scratch copy.
7. Revert temporary experiments after observing the result.

Do not start by memorizing terminology. Start by pointing to a concrete object in the source code, then attach the correct term to what you can observe.

## 9. Build, Run, and Debug Methods

The Chapter 2 lab is root-managed. Open `D:/Cpp-fundamental` in CLion, not the lab folder as a separate project. CLion should load the root CMake project, follow the chapter subdirectory chain, and show `chapter02_object_type_inspector` as a target.

Terminal:

```bash
cmake --preset clion-msvc-debug
```

Terminal:

```bash
cmake --build --preset clion-msvc-debug
```

Terminal:

```bash
ctest --preset clion-msvc-debug --output-on-failure
```

Expected output shape from the executable:

Output:

```txt
Chapter 2 object/type report
initial score: 80
adjusted score after assignment: 87
maximum score: 100
temperature celsius: 37
temperature fahrenheit: 98.6
item count: 4
distance total: 42
average distance: 10.5
converted distance: 10
score is in expected range: true
sizeof int object: 4
sizeof double object: 8
scope note: blockScopedCounter value while alive: 1
automatic lifetime note: local automatic objects in buildObjectReport end when the function returns
```

The exact byte counts from `sizeof` are implementation-dependent for the target platform and compiler. The lab prints them as observations rather than assuming a universal size.

## 10. Section-Based Teaching and Practice

<a id="section-10-1"></a>

### 10.1 Object, value, variable, and type

#### Concrete conclusion

An object is the storage-backed thing in the program, a value is what the object or expression represents, a variable is a name for an object or reference, and a type tells the compiler how the program may use the object or expression.

#### Problem solved

This distinction prevents statements such as "the variable is an integer" from hiding the real mechanics. More precisely, the variable name denotes an object whose type is `int` and whose current value may be `80`.

#### Technical significance

Compiler diagnostics, debugger watches, `sizeof`, overload resolution, conversions, and lifetime rules all depend on whether you are talking about a name, an object, a type, or a value.

#### Boundary classification

- Type system: `int`, `double`, `bool`, and `std::string`.
- Object model: storage, lifetime, and value representation.
- Runtime: actual values such as `80`, `37.0`, and `true`.
- Name lookup: the variable name used in source code.

#### Mechanism trace

The declaration `int initialScore = 80;` introduces the name `initialScore`, defines an automatic object, gives that object type `int`, and initializes its value from the literal `80`. The compiler type-checks later uses of `initialScore` according to `int`. At runtime, the function creates storage for the object before the statement completes, then the object holds the initialized value.

Snippet:

```cpp
int initialScore = 80;
double temperatureCelsius{37.0};
bool scoreIsInExpectedRange = initialScore <= 100;
```

#### Line-by-line explanation

- `int initialScore = 80;` defines a named automatic object of type `int` and initializes it with the value `80`.
- `double temperatureCelsius{37.0};` defines a named automatic object of type `double` and initializes it with the floating-point value `37.0`.
- `bool scoreIsInExpectedRange = initialScore <= 100;` defines a named automatic object of type `bool`; the initializer is a comparison expression that produces `true` or `false`.

#### Compile-time process

The compiler parses each declaration, records the variable names and types in the current scope, checks that the initializer expression can initialize the target type, and rejects uses that are not valid for that type.

#### Link process when relevant

Local object declarations do not create linkable symbols that other translation units need. Link behavior matters here only because the function containing these local objects must be linked into the executable.

#### Runtime process

When control reaches each definition inside `buildObjectReport`, the corresponding automatic object begins its lifetime and receives its initial value. Later expressions read those values to compute other values.

#### Object lifetime and ownership

The local objects are automatic objects owned by the executing function activation. Their lifetimes end when the function returns. They do not own external resources in this chapter.

#### Copying, moving, allocation, and destruction

The fundamental local objects do not allocate dynamic memory. Copying an `int`, `double`, or `bool` copies the stored value. Destruction of these fundamental objects has no user-visible work. The `std::string` objects in the lab may manage memory internally, but the chapter does not depend on those implementation details.

#### Why the result occurs

The output line `initial score: 80` occurs because the object named `initialScore` was initialized with `80`, stored in the returned report, and later streamed to `std::cout`.

#### Contrasting case

Snippet:

```cpp
int initialScore = 80;
initialScore = 81;
```

The first line creates and initializes the object. The second line does not create another object; it changes the value of the existing object.

#### Common mistake, violated rule, and correction

Common mistake: treating the type name, object, variable name, and value as interchangeable.

Violated rule: a type is not an object, and a variable name is not the same thing as the value currently stored in the object it denotes.

Correction:

Snippet:

```cpp
int adjustedScore{87};
```

Say: "`adjustedScore` is a variable name that denotes an automatic object of type `int` whose initial value is `87`."

#### Relationship to real project work

Every source file in the repository eventually depends on this vocabulary. When CLion shows a watch value, it is showing the value of an object or expression, not redefining what the type means.

#### Final mental model

First ask: what named object exists? Then ask: what type controls it? Then ask: what value does it currently hold?

<a id="section-10-2"></a>

### 10.2 Declarations, definitions, and initialization

#### Concrete conclusion

A declaration introduces a name to the compiler; a definition creates the entity or provides the function body. A local object definition also initializes the object unless no initializer is provided.

#### Problem solved

This distinction explains why headers usually contain declarations and source files usually contain definitions. It also explains how separate translation units can compile independently and link later.

#### Technical significance

The Chapter 2 header declares functions and a struct so that `main.cpp` can call functions implemented in `object_report.cpp`. Without the declarations, `main.cpp` cannot type-check those calls.

#### Boundary classification

- Translation unit boundary: `main.cpp` and `object_report.cpp` compile separately.
- Name lookup and type checking: declarations tell each translation unit what names mean.
- Link boundary: function definitions must be found when object files are linked.

#### Mechanism trace

`main.cpp` includes `chapter02/object_report.hpp`. The preprocessor makes declarations visible in the `main.cpp` translation unit. The compiler checks that `chapter02::buildObjectReport()` returns `chapter02::ObjectReport` and that `chapter02::printObjectReport` can accept the returned object by `const` reference. The linker later resolves those function calls to definitions in `object_report.cpp`.

chapters/02-objects-types-initialization/labs/object-type-inspector/include/chapter02/object_report.hpp:

```cpp
ObjectReport buildObjectReport();
void printObjectReport(const ObjectReport& objectReport);
```

Snippet:

```cpp
ObjectReport buildObjectReport()
{
    int initialScore = 80;
    return ObjectReport{initialScore, initialScore, 100, 37.0, 98.6, 4, 42.0, 10.5, 10, true, sizeof(initialScore), sizeof(double), "", ""};
}
```

#### Line-by-line explanation

- The header line `ObjectReport buildObjectReport();` is a function declaration. It does not contain the function body.
- The source line `ObjectReport buildObjectReport()` followed by a body is a function definition.
- The local line `int initialScore = 80;` is a declaration and a definition of an object. It also performs initialization.

#### Compile-time process

The compiler needs a declaration before it can type-check a use of a function or type. It does not need the complete function body in every translation unit that calls the function.

#### Link process when relevant

The object file from `main.cpp` contains a reference to `chapter02::buildObjectReport` and `chapter02::printObjectReport`. The object file from `object_report.cpp` provides those function definitions. The linker connects the references to the definitions.

#### Runtime process

No runtime behavior occurs merely because a function is declared. Runtime behavior occurs when `main` calls the linked function definition.

#### Object lifetime and ownership

The header declaration does not create runtime local objects. The local object `initialScore` is created only when `buildObjectReport` runs.

#### Copying, moving, allocation, and destruction

Declarations alone do not copy, move, allocate, or destroy runtime objects. The function call and return may copy or move values conceptually, but modern compilers can elide some return object movement. The learner does not need to rely on that optimization in this chapter.

#### Why the result occurs

The program links because the declarations in the header match the definitions in the source file, and the target compiles both `main.cpp` and `object_report.cpp`.

#### Contrasting case

Error:

```txt
unresolved external symbol
```

This kind of link-time error can happen when a function is declared and called but no matching definition is linked into the target.

#### Common mistake, violated rule, and correction

Common mistake: adding a declaration to the header and assuming it creates executable behavior.

Violated rule: a function declaration does not provide the function body needed by the linker.

Correction:

Snippet:

```cpp
int addBonusPoints(int currentScore, int bonusPoints);

int addBonusPoints(int currentScore, int bonusPoints)
{
    return currentScore + bonusPoints;
}
```

#### Relationship to real project work

CMake target source lists matter because the linker only sees object files from source files that belong to the target. This is why the Chapter 2 CMake file lists both `src/main.cpp` and `src/object_report.cpp`.

#### Final mental model

A declaration lets the compiler understand a name; a definition gives the program the entity that must actually exist.

<a id="section-10-3"></a>

### 10.3 Default, copy, direct, and list initialization

#### Concrete conclusion

Initialization is the creation-time process that gives an object its first state. C++ offers several syntax forms, and list initialization is especially useful for beginners because it rejects many narrowing conversions.

#### Problem solved

Different initialization syntax appears throughout real C++ code. You need to recognize each form without assuming it means assignment.

#### Technical significance

The Chapter 2 lab intentionally uses several forms so you can identify them in the debugger and in code reviews.

#### Boundary classification

- Syntax boundary: different source forms.
- Type-checking boundary: initializer compatibility is checked before code generation.
- Runtime boundary: the object receives its initial state when execution reaches the definition.

#### Mechanism trace

The source text determines the initialization form. The compiler checks whether the initializer can create a value for the target type. For simple local fundamental objects, runtime storage is prepared and the initial value is placed into the object when control reaches the definition.

Snippet:

```cpp
int initialScore = 80;
int bonusPoints(7);
const int maximumScore{100};
int adjustedScore;
```

#### Line-by-line explanation

- `int initialScore = 80;` uses copy initialization syntax for a local `int`.
- `int bonusPoints(7);` uses direct initialization syntax.
- `const int maximumScore{100};` uses list initialization syntax.
- `int adjustedScore;` default-initializes a local fundamental object; for this C++20 beginner rule, do not read it before assigning a known value.

#### Compile-time process

The compiler parses each declaration, identifies the initialization form, checks the initializer expression, and applies the language rules for that form. List initialization rejects many narrowing conversions at compile time.

#### Link process when relevant

Initialization of local fundamental objects has no separate link requirement. Link behavior matters only because the function containing the definitions must be part of the executable.

#### Runtime process

When execution reaches the declarations with initializers, each object receives a value. For `adjustedScore`, the object exists after the declaration, but the lab assigns a value before reading it.

#### Object lifetime and ownership

All four objects have automatic storage duration. Their lifetimes are tied to the execution of the enclosing block. None of them owns external resources.

#### Copying, moving, allocation, and destruction

For these fundamental types, initialization stores values directly. No dynamic allocation is performed by `int`. There is no user-defined construction or destruction.

#### Why the result occurs

The lab prints `adjusted score after assignment: 87` because `adjustedScore` exists after its declaration and later receives the result of `addBonusPoints(initialScore, bonusPoints)`.

#### Contrasting case

Snippet:

```cpp
int narrowedValue{10.5};
```

This list-initialization form is rejected because it attempts a narrowing conversion from `double` to `int`.

#### Common mistake, violated rule, and correction

Common mistake: reading a default-initialized local fundamental object before assigning to it.

Violated rule: a default-initialized local fundamental object does not automatically receive a useful value.

Correction:

Snippet:

```cpp
int adjustedScore{0};
adjustedScore = 87;
```

#### Relationship to real project work

Prefer an explicit initializer for local objects when you already know the intended value. It makes the object state obvious to the compiler, debugger, and reader.

#### Final mental model

Initialization answers: what value does this object have at the moment its lifetime begins?

<a id="section-10-4"></a>

### 10.4 Assignment is not initialization

#### Concrete conclusion

Initialization happens when an object is created. Assignment happens later and changes an object that already exists.

#### Problem solved

This prevents the common misunderstanding that `=` always means initialization. In a definition it can be initialization syntax; in a later statement it is assignment.

#### Technical significance

`adjustedScore = addBonusPoints(initialScore, bonusPoints);` in the lab changes an existing object. It does not create a second `adjustedScore`.

#### Boundary classification

- Object lifetime boundary: initialization begins an object lifetime.
- Runtime operation boundary: assignment modifies an existing object.
- Type-checking boundary: the right-hand expression must be assignable to the left-hand object type.

#### Mechanism trace

The source line `int adjustedScore;` creates the object. The later assignment expression finds the already-declared name `adjustedScore`, computes the right-hand expression, and stores the result in that object.

Snippet:

```cpp
int adjustedScore;
adjustedScore = addBonusPoints(initialScore, bonusPoints);
```

#### Line-by-line explanation

- `int adjustedScore;` defines the object and starts its lifetime.
- `addBonusPoints(initialScore, bonusPoints)` reads two existing `int` objects and returns an `int` result.
- `adjustedScore = ...;` stores the returned value into the existing `adjustedScore` object.

#### Compile-time process

The compiler checks that `adjustedScore` is a modifiable lvalue of type `int` and that the function call result can be assigned to `int`.

#### Link process when relevant

The assignment itself has no link requirement, but the call to `addBonusPoints` must resolve to a linked function definition.

#### Runtime process

At runtime, the function call computes `80 + 7`, returns `87`, and the assignment stores `87` in `adjustedScore`.

#### Object lifetime and ownership

The `adjustedScore` object exists before the assignment and remains the same object after the assignment. The value changes; the object identity and storage do not.

#### Copying, moving, allocation, and destruction

Assigning an `int` copies the result value into existing storage. No dynamic allocation, move operation, or user-defined destructor participates.

#### Why the result occurs

The output line reports `87` because assignment updates the existing object after the addition expression produces its result.

#### Contrasting case

Snippet:

```cpp
int adjustedScore = addBonusPoints(initialScore, bonusPoints);
```

This single statement defines and initializes `adjustedScore`. There is no separate earlier object state.

#### Common mistake, violated rule, and correction

Common mistake: trying to assign to a `const` object after initialization.

Violated rule: a `const` object cannot be modified after it has been initialized.

Correction:

Snippet:

```cpp
const int maximumScore{100};
int currentMaximum{maximumScore};
currentMaximum = 95;
```

Use a non-`const` object only when later assignment is part of the intended behavior.

#### Relationship to real project work

Many real bugs occur when a variable is default-initialized, then assigned much later. Prefer direct initialization when possible, and use later assignment only when a separate state change is intentional.

#### Final mental model

Initialization creates the first state; assignment changes a later state.

<a id="section-10-5"></a>

### 10.5 Fundamental types and literal values

#### Concrete conclusion

Fundamental types such as `int`, `double`, and `bool` give the compiler different rules for representation and operations. Literal values in source code also have types.

#### Problem solved

This explains why `37`, `37.0`, and `true` do not behave the same way in expressions and output.

#### Technical significance

The type of an object affects valid operators, conversions, `sizeof`, and how output displays the value.

#### Boundary classification

- Type system: chooses operations and conversions.
- Object representation: affects `sizeof`.
- Runtime: stores and reads concrete values.
- Implementation boundary: exact byte sizes can vary by implementation.

#### Mechanism trace

The compiler sees literal tokens such as `80`, `37.0`, and `true`. It assigns types to those literals, checks whether they can initialize the target objects, and generates code that stores the chosen representations.

Snippet:

```cpp
int itemCount{4};
double distanceTotal = 42.0;
bool scoreIsInExpectedRange = true;
```

#### Line-by-line explanation

- `4` is an integer literal used to initialize an `int`.
- `42.0` is a floating-point literal used to initialize a `double`.
- `true` is a Boolean literal used to initialize a `bool`.

#### Compile-time process

The compiler checks literal types and target object types. If the literal cannot safely initialize the target in the chosen syntax, compilation can fail.

#### Link process when relevant

Literal initialization of local fundamental objects has no independent link behavior.

#### Runtime process

At runtime, each object stores a representation appropriate for its type. The stream output operation reads those values and formats them as text.

#### Object lifetime and ownership

The local fundamental objects are automatic. They do not manage external ownership. Their lifetimes end when the block exits.

#### Copying, moving, allocation, and destruction

Fundamental values are copied by value. They do not allocate dynamic storage and do not run user-defined destructors.

#### Why the result occurs

The lab prints `temperature fahrenheit: 98.6` because `temperatureCelsius` is a `double`, so the arithmetic keeps fractional information.

#### Contrasting case

Snippet:

```cpp
int wholeTemperature{37};
double preciseTemperature{37.0};
```

The first object is intended for whole-number quantities. The second object can represent a fractional quantity.

#### Common mistake, violated rule, and correction

Common mistake: choosing `int` for a value that must preserve fractional information.

Violated rule: the chosen type must be able to represent the values the program intends to preserve.

Correction:

Snippet:

```cpp
double averageDistance{42.0 / 4};
```

#### Relationship to real project work

Type choice is not cosmetic. It communicates intent to the compiler, to the reader, and to future tests.

#### Final mental model

A literal enters the program with a type, and the destination object type determines what kind of value can be stored.

<a id="section-10-6"></a>

### 10.6 Expressions, operators, and result values

#### Concrete conclusion

An expression is source syntax that the compiler type-checks and that can produce a result value or designate an entity. Operators such as `+`, `/`, and `<=` define how operand values are combined.

#### Problem solved

This explains why one statement can compute a value without naming a new object, and why the result type matters before storage occurs.

#### Technical significance

The lab uses arithmetic expressions for score and distance, a comparison expression for a `bool`, and `sizeof` expressions for object-size observations.

#### Boundary classification

- Parsing: recognizes expression structure.
- Type checking: determines operand and result types.
- Runtime: computes values for non-constant runtime expressions.
- Output observation: streams the computed or stored values as text.

#### Mechanism trace

For `distanceTotal / itemCount`, the compiler sees a division expression. Because one operand is `double`, the arithmetic result is a `double`. That result initializes `averageDistance`.

Snippet:

```cpp
double averageDistance{distanceTotal / itemCount};
bool scoreIsInExpectedRange = adjustedScore <= maximumScore;
```

#### Line-by-line explanation

- `distanceTotal / itemCount` reads two objects and computes a division result.
- `averageDistance{...}` initializes a `double` object from that result.
- `adjustedScore <= maximumScore` compares two `int` values and produces a `bool`.
- `scoreIsInExpectedRange = ...` initializes a `bool` object from the comparison result.

#### Compile-time process

The compiler checks whether `/` is valid for the operand types, determines the arithmetic conversion, checks whether `<=` is valid, and records the result types.

#### Link process when relevant

These built-in operators do not require separately linked user functions. The surrounding function still needs to be compiled and linked into the executable.

#### Runtime process

The program reads `distanceTotal` and `itemCount`, computes `10.5`, stores it in `averageDistance`, compares `87` with `100`, and stores `true`.

#### Object lifetime and ownership

Temporary expression results are not named local objects in this beginner model. The named objects that store the results have automatic storage duration.

#### Copying, moving, allocation, and destruction

For fundamental operands and results, expression evaluation copies values into CPU registers or equivalent generated-code storage. There is no dynamic allocation.

#### Why the result occurs

`distanceTotal` is `42.0` and `itemCount` is `4`, so the division result is `10.5`. `adjustedScore` is `87`, so `87 <= 100` is `true`.

#### Contrasting case

Snippet:

```cpp
int distanceTotal{42};
int itemCount{4};
int averageDistance{distanceTotal / itemCount};
```

Here both operands are `int`, so integer division produces `10`, not `10.5`.

#### Common mistake, violated rule, and correction

Common mistake: expecting integer division to keep a fractional part.

Violated rule: built-in arithmetic result rules depend on operand types before assignment to the destination.

Correction:

Snippet:

```cpp
double averageDistance{42.0 / 4};
```

#### Relationship to real project work

When a computed value looks wrong, inspect the expression operands first. The destination variable type may be less important than the types used during the computation.

#### Final mental model

An expression computes under its own type rules before its result is stored anywhere.

<a id="section-10-7"></a>

### 10.7 Basic implicit conversions and narrowing risk

#### Concrete conclusion

C++ can convert values between types in many expressions, but conversions that lose information are narrowing risks. List initialization helps expose many narrowing attempts at compile time.

#### Problem solved

This explains why a program can compile while quietly changing a value, and why some initialization forms are safer for beginners.

#### Technical significance

The lab uses an explicit `static_cast<int>` for `convertedDistance` so the loss of the fractional part is visible instead of accidental.

#### Boundary classification

- Type system: determines whether a conversion is allowed.
- Compile-time diagnostics: list initialization can reject narrowing.
- Runtime value behavior: converting `10.5` to `10` loses the fractional part.

#### Mechanism trace

The expression `static_cast<int>(averageDistance)` tells the compiler that the programmer intentionally wants an `int` result. Because `averageDistance` is `10.5`, the stored `int` value becomes `10`.

Snippet:

```cpp
double averageDistance{10.5};
int convertedDistance = static_cast<int>(averageDistance);
```

#### Line-by-line explanation

- `averageDistance` is a `double` object that can represent fractional information.
- `static_cast<int>(averageDistance)` creates an `int` result from the `double` value.
- `convertedDistance` stores that integer result.

#### Compile-time process

The compiler checks that the cast syntax is valid and that a conversion from `double` to `int` is allowed. In contrast, list-initializing an `int` directly from a `double` value that may narrow is rejected.

#### Link process when relevant

The built-in conversion itself has no separate link step.

#### Runtime process

The runtime conversion discards the fractional part for this positive value, so `10.5` becomes `10`.

#### Object lifetime and ownership

The converted result is a value used to initialize or assign an automatic `int` object. No ownership transfer occurs.

#### Copying, moving, allocation, and destruction

No dynamic allocation occurs. The conversion creates a fundamental result value, and storing it copies that value into the destination object.

#### Why the result occurs

The result occurs because the destination type `int` cannot represent the fractional part. The explicit cast documents that the program accepts the loss.

#### Contrasting case

Snippet:

```cpp
int convertedDistance{averageDistance};
```

This form is rejected because list initialization does not allow this narrowing conversion.

#### Common mistake, violated rule, and correction

Common mistake: relying on an implicit narrowing conversion and missing the lost information.

Violated rule: do not hide information-losing conversions in ordinary-looking initialization or assignment.

Correction:

Snippet:

```cpp
int convertedDistance = static_cast<int>(averageDistance);
```

Use an explicit cast only when the loss is intentional and reviewed.

#### Relationship to real project work

Real applications often convert between sizes, counts, durations, and numeric units. Make narrowing conversions visible so code reviews can check whether the loss is acceptable.

#### Final mental model

Conversions happen at type boundaries; narrowing means the destination cannot preserve everything the source value represents.

<a id="section-10-8"></a>

### 10.8 Scope and automatic storage duration

#### Concrete conclusion

Scope controls where a name can be used. Automatic storage duration controls how long a block-scope local object exists during execution.

#### Problem solved

This explains why a variable declared inside `{ ... }` cannot be used after the closing brace and why local objects do not survive forever.

#### Technical significance

The lab uses an inner block to show that `blockScopedCounter` is available only inside that block, while the string built from its value can be stored in an outer object.

#### Boundary classification

- Name lookup: scope controls where names are visible.
- Storage duration: automatic storage is tied to block execution.
- Lifetime: the object begins and ends during runtime.

#### Mechanism trace

When control enters the inner block, the declaration `const int blockScopedCounter{1};` creates a local automatic object. The assignment to `scopeNote` reads it while it is alive. After the block ends, the name can no longer be found and the object lifetime has ended.

Snippet:

```cpp
std::string scopeNote;
{
    const int blockScopedCounter{1};
    scopeNote = "blockScopedCounter value while alive: " + std::to_string(blockScopedCounter);
}
```

#### Line-by-line explanation

- `std::string scopeNote;` defines an outer block object.
- `{` starts an inner block.
- `const int blockScopedCounter{1};` defines an inner block object.
- The assignment reads `blockScopedCounter` while it is still in scope.
- `}` ends the inner scope; `blockScopedCounter` cannot be named afterward.

#### Compile-time process

The compiler builds scopes from the braces and performs name lookup inside those scopes. A use of `blockScopedCounter` after the closing brace would fail during compilation.

#### Link process when relevant

Scope rules for local variables have no direct link step.

#### Runtime process

When execution enters the inner block, `blockScopedCounter` is initialized. Before leaving the block, the program builds a string. On leaving the block, the inner automatic object's lifetime ends.

#### Object lifetime and ownership

`blockScopedCounter` is owned by the inner block execution. `scopeNote` is owned by the outer function block and remains alive after the inner block ends.

#### Copying, moving, allocation, and destruction

The `int` object has no dynamic allocation. The `std::string` assignment may allocate internally, but that resource is managed by `std::string`, not manually by this program.

#### Why the result occurs

The output keeps the text containing `1` because the value was converted to text and stored in `scopeNote` before `blockScopedCounter` went out of scope.

#### Contrasting case

Error:

```txt
error: use of undeclared identifier 'blockScopedCounter'
```

This diagnostic shape occurs if code tries to name the inner variable after its scope has ended. MSVC wording differs, but the category is still compile-time name lookup failure.

#### Common mistake, violated rule, and correction

Common mistake: returning or using a local name outside the scope where it was declared.

Violated rule: a block-scope name is visible only within its scope.

Correction:

Snippet:

```cpp
int visibleCounter{0};
{
    const int blockScopedCounter{1};
    visibleCounter = blockScopedCounter;
}
```

Store the needed value in an object whose scope covers the later use.

#### Relationship to real project work

Small scopes make code easier to inspect. They reduce accidental reuse of old local objects and make debugger watch windows easier to understand.

#### Final mental model

Names live in source-code regions; automatic objects live during block execution.

<a id="section-10-9"></a>

### 10.9 Observing values with output and the debugger

#### Concrete conclusion

Output and debugger watches are observation tools. They help confirm object values at runtime, but the language rules come from the source code and the C++ model, not from the observation tool.

#### Problem solved

This prevents confusing "what the debugger currently shows" with "what the program is guaranteed to do." Observation is evidence, not a substitute for understanding initialization, expression, and lifetime rules.

#### Technical significance

The lab prints a structured report so each line can be connected to one source mechanism.

#### Boundary classification

- Runtime observation: `std::cout` output and debugger watches.
- Standard library behavior: stream insertion formats values as text.
- Tool behavior: CLion debugger displays current values from a running process.
- Language rules: object lifetime and type checking remain independent of the observation tool.

#### Mechanism trace

`printObjectReport` receives a `const ObjectReport&`, reads each report member, and sends text to `std::cout`. The debugger can show the same member values while execution is paused.

chapters/02-objects-types-initialization/labs/object-type-inspector/src/main.cpp:

```cpp
int main()
{
    const chapter02::ObjectReport objectReport = chapter02::buildObjectReport();
    chapter02::printObjectReport(objectReport);

    return 0;
}
```

#### Line-by-line explanation

- The first statement calls `buildObjectReport` and initializes `objectReport`.
- `const` means this local report object is not modified after initialization in `main`.
- The second statement passes the report to `printObjectReport`.
- `return 0;` reports successful program completion to the operating system.

#### Compile-time process

The compiler checks that the header declaration is visible, that `buildObjectReport` returns `chapter02::ObjectReport`, and that `printObjectReport` can be called with `objectReport`.

#### Link process when relevant

The linker connects the calls in `main.cpp` to the definitions in `object_report.cpp`. If `object_report.cpp` were removed from the target source list, this would become a link-time problem.

#### Runtime process

The program enters `main`, initializes the report, prints each member, and exits with status code `0`.

#### Object lifetime and ownership

The `objectReport` object in `main` has automatic storage duration. It owns its member values. The `const` reference parameter in `printObjectReport` observes the object without taking ownership.

#### Copying, moving, allocation, and destruction

The report object is returned from `buildObjectReport` and used to initialize `objectReport`. Modern compilers may elide a temporary return object, but the source-level guarantee you need here is that `objectReport` is initialized before it is printed. The contained `std::string` members manage their own resources.

#### Why the result occurs

The output appears because `printObjectReport` streams each member in a fixed order. The observed text is a runtime consequence of the initialized member values.

#### Contrasting case

Snippet:

```cpp
chapter02::printObjectReport(chapter02::buildObjectReport());
```

This avoids naming `objectReport` in `main`, but it also gives the debugger less local state to inspect. For learning, the named local object is clearer.

#### Common mistake, violated rule, and correction

Common mistake: using output to hide unclear object state instead of making initialization explicit.

Violated rule: observation should confirm object state; it should not compensate for ambiguous object creation.

Correction:

Snippet:

```cpp
const chapter02::ObjectReport objectReport = chapter02::buildObjectReport();
chapter02::printObjectReport(objectReport);
```

Name the object when that improves inspection and learning.

#### Relationship to real project work

Production debugging often starts from the same habit: identify the object, check its type, find where its lifetime began, inspect the expression that changed it, and confirm the observed result.

#### Final mental model

Use output and debugger watches as evidence, then explain that evidence with type, initialization, expression, and lifetime rules.

## 11. API, Syntax, Compiler Flag, or Tool Index

| Item | Category | Role in Chapter 2 |
| --- | --- | --- |
| `int`, `double`, `bool` | C++ fundamental types | Store beginner numeric and Boolean values. |
| `std::string` | Standard library type | Stores explanatory output text in the report. |
| `const` | C++ qualifier | Prevents later modification after initialization. |
| `static_cast<int>(...)` | C++ explicit conversion syntax | Makes an information-losing conversion visible. |
| `sizeof(...)` | C++ operator | Observes object or type size in bytes as `std::size_t`. |
| `std::cout` | Standard library output stream | Prints the report for runtime observation. |
| `std::boolalpha` | Standard library stream manipulator | Prints `true` and `false` as words. |
| `add_executable` | CMake command | Creates the lab executable target. |
| `target_compile_features` | CMake command | Requests C++20 for the target. |
| `set_target_properties` | CMake command | Disables compiler extensions for the target. |
| `target_include_directories` | CMake command | Makes the lab header directory available to the target. |
| `target_compile_definitions` | CMake command | Adds build-configuration macros for future observation. |
| `target_compile_options` | CMake command | Applies target-local warning and conformance options. |
| `enable_testing` | CMake command | Enables CTest registration. |
| `add_test` | CMake command | Registers the executable as a CTest test. |
| `/W4` | MSVC compiler option | Uses a high warning level. |
| `/permissive-` | MSVC compiler option | Requests stricter standards conformance. |
| `/Zc:__cplusplus` | MSVC compiler option | Reports a standard-conforming `__cplusplus` value. |
| `/EHsc` | MSVC compiler option | Uses the standard C++ exception handling model expected by MSVC C++ projects. |
| `-Wall -Wextra -Wpedantic` | Non-MSVC compiler options | Enables common warnings for GCC-like and Clang-like compilers. |

## 12. Common Error and Diagnostic Table

| Symptom | Category | Likely cause | Rule boundary | Correction |
| --- | --- | --- | --- | --- |
| Use of a variable name after its block ends | Compile-time error | The name is out of scope. | Scope and name lookup | Move the needed value to an object whose scope covers the later use. |
| Linker reports an unresolved external symbol for a Chapter 2 function | Link-time error | The function was declared but its source file was not linked into the target. | Declaration, definition, and CMake target source list | Keep `src/object_report.cpp` in the `add_executable` source list. |
| A fractional value becomes a whole number | Runtime value surprise | A conversion from `double` to `int` discarded the fractional part. | Conversion and narrowing | Use `double` if the fraction matters, or use an explicit cast when the loss is intentional. |
| Reading a local `int` gives unpredictable output | Undefined behavior risk in C++20 beginner model | A default-initialized local fundamental object was read before receiving a value. | Initialization and lifetime | Initialize the object or assign before every read. |
| CLion says a source file does not belong to a target | CMake configuration problem | The lab directory is not connected from the root CMake project. | CMake project graph | Keep the `add_subdirectory` chain from root to the lab. |
| `int value{10.5};` does not compile | Compile-time error | List initialization rejects narrowing. | Initialization and conversion | Use a `double`, change the value, or write an explicit reviewed conversion. |

## 13. Final Mini Project

The final mini project is the root-visible lab target `chapter02_object_type_inspector`. It integrates the chapter mechanisms without adding advanced features.

File tree:

```txt
chapters/02-objects-types-initialization/
  CMakeLists.txt
  learning-guide.md
  labs/
    CMakeLists.txt
    object-type-inspector/
      CMakeLists.txt
      include/
        chapter02/
          object_report.hpp
      src/
        main.cpp
        object_report.cpp
```

chapters/CMakeLists.txt:

```cmake
add_subdirectory(01-preliminaries)
add_subdirectory(02-objects-types-initialization)
```

chapters/02-objects-types-initialization/CMakeLists.txt:

```cmake
add_subdirectory(labs)
```

chapters/02-objects-types-initialization/labs/CMakeLists.txt:

```cmake
add_subdirectory(object-type-inspector)
```

chapters/02-objects-types-initialization/labs/object-type-inspector/CMakeLists.txt:

```cmake
cmake_minimum_required(VERSION 3.25)

project(chapter02_object_type_inspector LANGUAGES CXX)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type for single-configuration generators." FORCE)
endif()

add_executable(chapter02_object_type_inspector
    src/main.cpp
    src/object_report.cpp
)

target_compile_features(chapter02_object_type_inspector
    PRIVATE
        cxx_std_20
)

set_target_properties(chapter02_object_type_inspector
    PROPERTIES
        CXX_EXTENSIONS OFF
)

target_include_directories(chapter02_object_type_inspector
    PRIVATE
        include
)

target_compile_definitions(chapter02_object_type_inspector
    PRIVATE
        CHAPTER02_BUILD_CONFIGURATION="$<CONFIG>"
        "$<$<CONFIG:Debug>:CHAPTER02_DEBUG_CONFIGURATION=1>"
        "$<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>,$<CONFIG:MinSizeRel>>:CHAPTER02_RELEASE_CONFIGURATION=1>"
)

if(MSVC)
    target_compile_options(chapter02_object_type_inspector
        PRIVATE
            /W4
            /permissive-
            /Zc:__cplusplus
            /EHsc
    )
else()
    target_compile_options(chapter02_object_type_inspector
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )
endif()

enable_testing()

add_test(
    NAME chapter02_object_type_inspector_runs
    COMMAND chapter02_object_type_inspector
)
```

chapters/02-objects-types-initialization/labs/object-type-inspector/include/chapter02/object_report.hpp:

```cpp
#ifndef CHAPTER02_OBJECT_REPORT_HPP
#define CHAPTER02_OBJECT_REPORT_HPP

#include <cstddef>
#include <string>

namespace chapter02 {

struct ObjectReport {
    int initialScore;
    int adjustedScore;
    int maximumScore;
    double temperatureCelsius;
    double temperatureFahrenheit;
    int itemCount;
    double distanceTotal;
    double averageDistance;
    int convertedDistance;
    bool scoreIsInExpectedRange;
    std::size_t integerSize;
    std::size_t doubleSize;
    std::string scopeNote;
    std::string automaticLifetimeNote;
};

int addBonusPoints(int currentScore, int bonusPoints);
ObjectReport buildObjectReport();
void printObjectReport(const ObjectReport& objectReport);

} // namespace chapter02

#endif // CHAPTER02_OBJECT_REPORT_HPP
```

chapters/02-objects-types-initialization/labs/object-type-inspector/src/main.cpp:

```cpp
#include "chapter02/object_report.hpp"

int main()
{
    const chapter02::ObjectReport objectReport = chapter02::buildObjectReport();
    chapter02::printObjectReport(objectReport);

    return 0;
}
```

The source file `object_report.cpp` contains the runtime demonstration. Read it beside the debugger rather than copying it from the guide; the real file is the source of truth for the lab.

Terminal:

```bash
cmake --preset clion-msvc-debug
cmake --build --preset clion-msvc-debug
ctest --preset clion-msvc-debug --output-on-failure
```

## 14. Retrieval Practice and Concept Compression

Review questions:

1. In `int initialScore = 80;`, which word names the type, which token names the variable, and which token provides the initial value?
2. Why is `int adjustedScore; adjustedScore = 87;` not the same sequence as `int adjustedScore{87};`?
3. Which part of the lab demonstrates that assignment changes an existing object?
4. Why does `double averageDistance{distanceTotal / itemCount};` preserve `10.5`?
5. Why is `static_cast<int>(averageDistance)` easier to review than an implicit narrowing conversion?
6. Why can `blockScopedCounter` be used inside its block but not after the block?
7. What does `sizeof(initialScore)` observe, and why should you avoid assuming the same byte count on every platform?
8. Why does `printObjectReport` take `const ObjectReport&` instead of modifying the report?

Concept compression prompts:

- Compress "object, value, variable, type" into one sentence that includes all four words.
- Compress "initialization versus assignment" into a two-step timeline.
- Compress "scope and automatic storage duration" into a rule you can apply while debugging.

Error-recognition prompts:

- If a linker error names `buildObjectReport`, which file list should you inspect first?
- If a variable cannot be found after a closing brace, which rule boundary did you cross?
- If a decimal value becomes a whole number, which conversion boundary should you inspect?

Prediction tasks:

- Predict the output if `bonusPoints` changes from `7` to `10`.
- Predict whether `const int maximumScore{100}; maximumScore = 90;` compiles.
- Predict the result of changing `42.0` to `42` while keeping `distanceTotal` as `double`.
- Predict whether CLion can show the target if `chapters/CMakeLists.txt` removes the Chapter 2 `add_subdirectory` line.

## 15. Artifact Responsibility and Verification Matrix

| Artifact | Responsibility | Real or conceptual | Validation command or inspection | Expected result |
| --- | --- | --- | --- | --- |
| `chapters/CMakeLists.txt` | Connects Chapter 2 to the root chapter tree. | Real file | Search for `add_subdirectory(02-objects-types-initialization)`. | The line exists exactly once. |
| `chapters/02-objects-types-initialization/CMakeLists.txt` | Connects Chapter 2 labs. | Real file | Read the file. | Contains `add_subdirectory(labs)`. |
| `chapters/02-objects-types-initialization/labs/CMakeLists.txt` | Connects the object/type inspector lab. | Real file | Read the file. | Contains `add_subdirectory(object-type-inspector)`. |
| `chapters/02-objects-types-initialization/labs/object-type-inspector/CMakeLists.txt` | Defines target-local CMake behavior. | Real file | Search for target name and target-local commands. | `chapter02_object_type_inspector` is defined once and has compile features, includes, definitions, options, and test. |
| `chapters/02-objects-types-initialization/labs/object-type-inspector/include/chapter02/object_report.hpp` | Declares the report object and functions. | Real file | Build target or inspect declarations. | Header declares `ObjectReport`, `addBonusPoints`, `buildObjectReport`, and `printObjectReport`. |
| `chapters/02-objects-types-initialization/labs/object-type-inspector/src/object_report.cpp` | Implements chapter observations. | Real file | Build and run target. | Program prints the object/type report. |
| `chapters/02-objects-types-initialization/labs/object-type-inspector/src/main.cpp` | Owns the entry point. | Real file | Build target. | `main` initializes a report, prints it, and returns `0`. |
| `Snippet: initialization forms` | Explains initialization syntax. | Conceptual snippet | Read and compare to Section 10.3. | Snippet does not pretend to be a real file. |
| `Snippet: assignment after initialization` | Explains assignment timing. | Conceptual snippet | Read and compare to Section 10.4. | Snippet separates creation from later mutation. |
| `Terminal: root configure/build/test commands` | Validates root-visible target behavior. | Terminal commands | Run from `D:/Cpp-fundamental`. | Passes when the MSVC/Ninja/Windows SDK environment is available. |
| `Output: object/type report` | Documents expected runtime observation. | Expected output | Run the executable or CTest. | Output lines match the report values, except implementation-dependent byte sizes may vary. |

## 16. Study Note Conversion Requirements

When converting this chapter into personal notes:

- Keep examples tied to the real Chapter 2 lab path.
- Preserve the distinction between object, value, variable, and type.
- Preserve the timeline distinction between initialization and assignment.
- Preserve the boundary labels: compile time, link time, runtime, lifetime, ownership, and CMake configuration.
- Do not convert this guide into a standalone cheatsheet.
- Do not remove the warning that reading a default-initialized local fundamental object before assignment is unsafe.
- Do not present implementation-dependent `sizeof` observations as universal constants.
- Keep all code examples in plain Markdown fenced code blocks.

## 17. Final Assessment Questions

1. Explain how `main.cpp` can call `buildObjectReport` even though the function body is in `object_report.cpp`.
2. Explain the compile-time, link-time, and runtime roles of `object_report.hpp`.
3. In the lab, identify one object initialized by copy initialization, one by direct initialization, and one by list initialization.
4. Explain why `adjustedScore = addBonusPoints(initialScore, bonusPoints);` is assignment, not initialization.
5. Explain why `averageDistance` becomes `10.5`.
6. Explain why `convertedDistance` becomes `10`.
7. Explain what would happen if `blockScopedCounter` were printed after its closing brace.
8. Explain why `chapter02_object_type_inspector` should appear in CLion when opening the repository root.
9. Explain which target-local CMake command makes the `include` directory visible to this target.
10. Explain why the lab does not use `new`, `delete`, smart pointers, templates, or STL containers.

## 18. Final Mental Model

Read beginner C++ source in this order:

1. Find the declaration.
2. Decide whether it is also a definition.
3. Identify the object, variable name, type, and initializer.
4. Mark when the object lifetime begins.
5. Follow expressions that compute new values.
6. Separate conversions from storage.
7. Separate assignment from initialization.
8. Mark where scope ends.
9. Use output or the debugger only after you can explain what value you expect.

For this chapter, the shortest useful model is:

```txt
An object exists in storage, a variable names it, a type controls it, initialization gives it the first value, expressions compute later values, assignment changes an existing object, and scope limits where the name can be used.
```

## 19. Official Documentation Reading List

Use these sources for the rules behind this chapter:

- C++ object model: [cppreference, Object](https://en.cppreference.com/w/cpp/language/object)
- C++ type system: [cppreference, Type](https://en.cppreference.com/w/cpp/language/type)
- C++ declarations: [cppreference, Declarations](https://en.cppreference.com/w/cpp/language/declarations)
- C++ definitions and one-definition rule context: [cppreference, Definitions and ODR](https://en.cppreference.com/w/cpp/language/definition)
- C++ initialization overview: [cppreference, Initialization](https://en.cppreference.com/w/cpp/language/initialization)
- C++ default initialization: [cppreference, Default-initialization](https://en.cppreference.com/w/cpp/language/default_initialization)
- C++ copy initialization: [cppreference, Copy-initialization](https://en.cppreference.com/w/cpp/language/copy_initialization)
- C++ direct initialization: [cppreference, Direct-initialization](https://en.cppreference.com/w/cpp/language/direct_initialization)
- C++ list initialization and narrowing: [cppreference, List-initialization](https://en.cppreference.com/w/cpp/language/list_initialization)
- C++ expressions: [cppreference, Expressions](https://en.cppreference.com/w/cpp/language/expressions)
- C++ implicit conversions: [cppreference, Implicit conversions](https://en.cppreference.com/w/cpp/language/implicit_conversion)
- C++ value categories: [cppreference, Value categories](https://en.cppreference.com/w/cpp/language/value_category)
- C++ assignment operators: [cppreference, Assignment operators](https://en.cppreference.com/w/cpp/language/operator_assignment)
- C++ arithmetic operators: [cppreference, Arithmetic operators](https://en.cppreference.com/w/cpp/language/operator_arithmetic)
- C++ comparison operators: [cppreference, Comparison operators](https://en.cppreference.com/w/cpp/language/operator_comparison)
- C++ scope: [cppreference, Scope](https://en.cppreference.com/w/cpp/language/scope)
- C++ storage duration: [cppreference, Storage duration](https://en.cppreference.com/w/cpp/language/storage_duration)
- C++ `sizeof`: [cppreference, sizeof operator](https://en.cppreference.com/w/cpp/language/sizeof)
- C++ `main` function: [cppreference, main function](https://en.cppreference.com/w/cpp/language/main_function)
- C++ Core Guidelines, initialize objects: [ES.20](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#es20-always-initialize-an-object)
- C++ Core Guidelines, prefer brace initialization: [ES.23](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#es23-prefer-the--initializer-syntax)
- C++ Core Guidelines, avoid narrowing conversions: [ES.46](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#es46-avoid-lossy-narrowing-truncating-arithmetic-conversions)
- CMake `add_subdirectory`: [CMake documentation](https://cmake.org/cmake/help/latest/command/add_subdirectory.html)
- CMake `add_executable`: [CMake documentation](https://cmake.org/cmake/help/latest/command/add_executable.html)
- CMake `target_compile_features`: [CMake documentation](https://cmake.org/cmake/help/latest/command/target_compile_features.html)
- CMake `target_include_directories`: [CMake documentation](https://cmake.org/cmake/help/latest/command/target_include_directories.html)
- CMake `target_compile_options`: [CMake documentation](https://cmake.org/cmake/help/latest/command/target_compile_options.html)
- CMake `enable_testing`: [CMake documentation](https://cmake.org/cmake/help/latest/command/enable_testing.html)
- CMake `add_test`: [CMake documentation](https://cmake.org/cmake/help/latest/command/add_test.html)
- MSVC warning levels: [Microsoft `/W0`, `/W1`, `/W2`, `/W3`, `/W4`, `/Wall`, `/w`, `/v`, `/WX`](https://learn.microsoft.com/en-us/cpp/build/reference/compiler-option-warning-level)
- MSVC standards conformance: [Microsoft `/permissive-`](https://learn.microsoft.com/en-us/cpp/build/reference/permissive-standards-conformance)
- MSVC `__cplusplus` reporting: [Microsoft `/Zc:__cplusplus`](https://learn.microsoft.com/en-us/cpp/build/reference/zc-cplusplus)
- MSVC exception handling model: [Microsoft `/EH`](https://learn.microsoft.com/en-us/cpp/build/reference/eh-exception-handling-model)

## Appendix: Coverage Boundary and Phase 1 Expansion Notes

This appendix preserves Chapter 2 as the existing first Phase 1 language-mechanism baseline. It does not replace the chapter body, rename the `chapter02_object_type_inspector` target, or change the lab source behavior.

### What this chapter already covers

Chapter 2 already covers:

- objects, values, variables, and types;
- declarations and definitions at an introductory level;
- default, copy, direct, and list initialization;
- assignment after initialization;
- fundamental type examples with `int`, `double`, and `bool`;
- `const` local objects at an introductory level;
- arithmetic and comparison expressions;
- basic implicit conversion and narrowing-risk awareness;
- `static_cast<int>` as an explicit conversion marker;
- `sizeof` as an observation tool;
- block scope and automatic storage duration;
- output and debugger observation as evidence;
- the root-visible lab target `chapter02_object_type_inspector`.

This makes Chapter 2 the correct first Phase 1 language-mechanism baseline.

### What this chapter intentionally does not cover

Chapter 2 intentionally does not complete all of Phase 1. It should not be forced to carry the entire early language sequence.

It does not fully cover:

- integer, floating-point, Boolean, and character type families;
- literal classification in depth;
- `auto` deduction;
- deeper `const` rules;
- operator precedence;
- logical operators;
- compound assignment;
- increment and decrement;
- detailed implicit conversion categories;
- value categories in depth;
- statements and control flow;
- basic input with `std::cin`;
- function declarations, definitions, parameters, return values, and call stack;
- namespaces and multi-file preparation;
- arrays, references, pointers, `nullptr`, address-of, dereference, and const pointer boundaries;
- static and dynamic storage duration awareness;
- dangling reference awareness.

### Which later chapter will cover the missing topic

| Missing or underexpanded topic | Later chapter |
| --- | --- |
| Fundamental types, literals, `auto`, `const`, and initialization details | Chapter 03 |
| Operators, expressions, conversions, narrowing, `sizeof`, and value categories | Chapter 04 |
| Statements, control flow, and basic I/O | Chapter 05 |
| Functions, parameters, return values, and call stack | Chapter 06 |
| Scope, namespaces, and multi-file preparation | Chapter 07 |
| Arrays, references, pointers, const pointer boundaries, and lifetime risks | Chapter 08 |

### How to build, run, and debug the current lab

Open the repository root in CLion:

```text
D:/Cpp-fundamental
```

Configure from the root project:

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

In CLion, select the `chapter02_object_type_inspector` target from the root CMake project. Do not open `chapters/02-objects-types-initialization/labs/object-type-inspector` as a separate CLion project.

For debugging practice:

1. Set a breakpoint in `buildObjectReport`.
2. Step through each local object definition.
3. Observe when the object receives its initial value.
4. Step over the assignment to `adjustedScore`.
5. Watch how expression results become stored object values.
6. Step into `printObjectReport` and connect each output line to a report member.

### How this chapter connects to the corrected Phase 0 / Phase 1 sequence

Chapter 2 answers this question:

```text
Can the learner explain local objects, their types, their first values, later assignments, simple expression results, scope boundaries, and automatic lifetime while running and debugging a root-visible CMake target?
```

The answer is the start of Phase 1, not the end of Phase 1.

The corrected sequence is:

| Chapter | Role |
| --- | --- |
| Chapter 01: Preliminaries: From Source Text to Executable Program | Preserved Phase 0 build/toolchain baseline. |
| Chapter 02: Objects, Types, Initialization, and Expressions | Preserved first Phase 1 language-mechanism baseline. |
| Chapter 03 through Chapter 08 | Add the missing Phase 1 coverage without deleting Chapter 2. |
