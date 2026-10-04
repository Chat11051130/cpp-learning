# Chapter 03: Fundamental Types, Literals, auto, const, and Initialization Details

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

| Artifact | Responsibility |
| --- | --- |
| `chapters/03-fundamental-types-literals-auto-const/CMakeLists.txt` | Connects Chapter 3 to its labs directory. |
| `chapters/03-fundamental-types-literals-auto-const/labs/CMakeLists.txt` | Connects Chapter 3 labs to the `type-literal-inspector` lab. |
| `chapters/03-fundamental-types-literals-auto-const/labs/type-literal-inspector/CMakeLists.txt` | Defines the standalone and root-managed `chapter03_type_literal_inspector` target. |
| `chapters/03-fundamental-types-literals-auto-const/labs/type-literal-inspector/include/chapter03/type_literal_report.hpp` | Declares the report data shape and public lab functions. |
| `chapters/03-fundamental-types-literals-auto-const/labs/type-literal-inspector/src/type_literal_report.cpp` | Builds and prints the type, literal, initialization, and numeric-limit report. |
| `chapters/03-fundamental-types-literals-auto-const/labs/type-literal-inspector/src/main.cpp` | Runs the lab by creating and printing the report. |

## 1. Chapter Scope and Technical Boundaries

This chapter teaches how ordinary local C++ objects receive their types and initial values. It focuses on fundamental types, literal tokens, `auto`, `const`, brace initialization, `static_cast`, `sizeof`, and `std::numeric_limits`.

Included topics:

- Fundamental type families, especially integer, floating-point, `bool`, and `char`.
- Literal tokens and the types they suggest to the compiler.
- Local `auto` deduction from simple initializers.
- Local `const` objects as a way to express intent and prevent accidental mutation.
- Initialization forms: default, copy, direct, list, and value initialization.
- Brace initialization as a narrowing-prevention tool.
- Implementation observations through `sizeof` and `std::numeric_limits`.
- CLion debugger inspection of type, value, and const state.

Excluded topics:

- Constructors and destructors beyond simple aggregate behavior already visible in earlier chapters.
- `new`, `delete`, smart pointers, manual resource management, or heap ownership.
- Templates beyond using standard library facilities such as `std::numeric_limits`.
- STL containers beyond `std::string`.
- Operator overloading, inheritance, virtual dispatch, concurrency, frameworks, and formatting libraries.
- Raw arrays and pointer mechanics behind string literals. This chapter observes a string literal but does not teach raw array behavior in depth.

## 2. Why This Chapter Matters

Most beginner C++ bugs start before a loop, class, or algorithm appears. They start at the declaration:

- The programmer thought a number had a different range.
- The programmer assumed `char` signedness or `int` size was universal.
- The programmer expected integer division to preserve fractions.
- The programmer used `auto` without checking the deduced type.
- The programmer read a local fundamental object that had never been initialized.
- The programmer used `static_cast` as if it made every conversion safe.

This chapter builds the habit of asking three questions at each local declaration:

1. What is the exact type?
2. What value is placed into the object?
3. Is the compiler allowed to reject the initializer before runtime?

## 3. Prerequisite Contract

Before starting this chapter, you should already be comfortable with:

- Opening the repository root in CLion.
- Reloading CMake.
- Selecting and running a CMake target.
- Reading one header file, one implementation file, and one `main.cpp`.
- Understanding that a declaration can introduce a name, a type, and sometimes an initializer.
- Understanding the Chapter 2 difference between initialization and assignment.

You do not need to know templates, pointers, arrays, object-oriented programming, or memory allocation for this chapter.

## 4. Learning Objectives

After completing this chapter, you should be able to:

- Explain why C++ groups certain built-in types as fundamental types.
- Choose between `int`, `long long`, `unsigned int`, `double`, `bool`, and `char` in small local examples.
- Identify integer, floating-point, character, boolean, and string literals in source code.
- Predict simple `auto` deduction from local initializers.
- Use `const` for local values that should not change after initialization.
- Prefer brace initialization when narrowing would be a bug.
- Explain why `int bad{36.6};` is rejected while `int truncated = 36.6;` may compile.
- Use `static_cast` only when the conversion is intentional and reviewed.
- Inspect `sizeof` and `std::numeric_limits` output without assuming all platforms match.
- Debug a local function and verify type, value, const state, and implementation-dependent facts.

## 5. Learning Sequence

Recommended order:

1. Read Sections 1 through 9 once without running code.
2. Build the root project from `D:/Cpp-fundamental`.
3. Run `chapter03_type_literal_inspector`.
4. Debug `buildTypeLiteralReport`.
5. Read Section 10 with the debugger open.
6. Answer the retrieval questions in Section 14.
7. Check the common error table in Section 12 against your own code habits.

The chapter is designed to be read beside the lab source files, not as a standalone essay disconnected from code.

## 6. Core Terminology and Mechanism Layers

| Term | Local meaning in this chapter |
| --- | --- |
| Fundamental type | A built-in C++ type category such as integral and floating-point types. |
| Object | A region of storage with a type and lifetime. |
| Variable | A named object or reference introduced by a declaration. |
| Literal | A source token such as `42`, `36.6`, `'A'`, `true`, or `"text"`. |
| Initializer | The syntax that gives an object its initial value. |
| Narrowing | A conversion that may lose range or precision, such as `double` to `int`. |
| `auto` | A placeholder type specifier that asks the compiler to deduce the type from an initializer. |
| `const` | A qualifier that prevents mutation through that name after initialization. |
| `sizeof` | An operator that reports object or type size in bytes. |
| `std::numeric_limits` | A standard library facility for querying numeric type properties. |

Mechanism layers:

- Source layer: tokens, declarations, initializers, and expressions.
- Compile-time layer: parsing, type checking, overload-free simple conversions, and diagnostics.
- Link layer: the lab functions are connected into one executable target.
- Runtime layer: local objects are created, used, printed, and destroyed automatically.
- Debugger layer: CLion presents values, types, and const-qualified names while stepping.

## 7. Underlying Execution Model

The lab program starts in `main`, calls `buildTypeLiteralReport`, receives a `TypeLiteralReport` value, and prints it.

Execution flow:

```txt
main
  buildTypeLiteralReport
    create local fundamental objects
    create a std::string from a string literal
    query sizeof and std::numeric_limits
    return TypeLiteralReport
  printTypeLiteralReport
    print each stored observation
  return 0
```

The important local model is that each declaration is processed before runtime in a compile-time type-checking step. Runtime only happens after the compiler has accepted the source and the linker has produced an executable.

## 8. Recommended Practice Structure

Use this pattern while learning:

1. Predict the type and value on paper.
2. Read the declaration carefully.
3. Build the lab.
4. Run the lab.
5. Debug the declaration.
6. Compare your prediction with the debugger and output.
7. Update your mental model.

Do not memorize platform-specific output such as the exact byte size of `int`. Learn how to ask the program and the implementation for the answer.

## 9. Build, Run, and Debug Methods

Root build commands:

```bash
cmake --preset clion-msvc-debug
```

Root build command:

```bash
cmake --build --preset clion-msvc-debug
```

Root test command:

```bash
ctest --preset clion-msvc-debug --output-on-failure
```

Standalone lab build commands:

```bash
cmake -S chapters/03-fundamental-types-literals-auto-const/labs/type-literal-inspector -B out/chapter03-type-literal-inspector
cmake --build out/chapter03-type-literal-inspector
ctest --test-dir out/chapter03-type-literal-inspector --output-on-failure
```

CLion debugging steps:

1. Open `D:/Cpp-fundamental` as the project root.
2. Reload CMake.
3. Select the `chapter03_type_literal_inspector` target.
4. Open `chapters/03-fundamental-types-literals-auto-const/labs/type-literal-inspector/src/type_literal_report.cpp`.
5. Put a breakpoint inside `buildTypeLiteralReport`.
6. Start the debugger.
7. Step through the local definitions.
8. Observe each local object's type, value, and const state.
9. Compare `sizeof` and `std::numeric_limits` values with the printed report.

Expected output shape:

```txt
Chapter 3 type/literal report
signed count: 42
large count: 9000000000
unsigned capacity example: 120
temperature reading: 36.6
truth value: true
grade letter: A
auto deduced integer value: 17
auto deduced floating value: 17.5
const maximum retry count: 3
intentional converted value: 36
integer division result: 3
precise division result: 3.5
string literal observation: fundamental types
sizeof int: implementation-dependent value
sizeof long long: implementation-dependent value
sizeof double: implementation-dependent value
int min: implementation-dependent value
int max: implementation-dependent value
long long max: implementation-dependent value
double lowest: implementation-dependent value
double max: implementation-dependent value
```

## 10. Section-Based Teaching and Practice

### 10.1 Fundamental type families and why C++ says "fundamental types"

#### Concrete conclusion

Fundamental types are the built-in type families that the language defines directly. They include integral types and floating-point types, and they are the base vocabulary for local values before user-defined classes enter the picture.

#### Problem solved

This solves the beginner confusion that every type must come from a header or library. `int`, `double`, `bool`, and `char` are language-level building blocks.

#### Technical significance

Fundamental types define storage size constraints, value categories, arithmetic behavior, conversion rules, and ABI-level expectations that later library and project code rely on.

#### Boundary classification

- Language: fundamental type categories and declaration grammar.
- Library: `std::numeric_limits` reports properties for arithmetic fundamental types.
- Tooling: the debugger displays concrete implementation values.
- Project: the lab stores observations in `TypeLiteralReport`.

#### Mechanism trace

1. The compiler reads a declaration such as `int signedCount{42};`.
2. It recognizes `int` as a fundamental type.
3. It checks whether the initializer can initialize that type.
4. It reserves automatic storage for the local object at runtime.
5. It gives the object the value from the initializer.

#### Example code

Snippet:

```cpp
int signedCount{42};
double temperatureReading{36.6};
bool truthValue{true};
char gradeLetter{'A'};
```

#### Line-by-line explanation

- `int signedCount{42};` creates a signed integer object.
- `double temperatureReading{36.6};` creates a floating-point object.
- `bool truthValue{true};` stores one of the two boolean values.
- `char gradeLetter{'A'};` stores one character code unit.

#### Compile-time process

The compiler resolves each keyword as a type specifier, checks each initializer, and emits code to create the local object when execution reaches the declaration.

#### Link process when relevant

No external symbol is needed for these fundamental declarations. Linking becomes relevant when `buildTypeLiteralReport` is called from `main` and when output uses the standard library.

#### Runtime process

When the function runs, automatic local objects are created in sequence and receive their initial values before later statements read them.

#### Object lifetime and ownership

Each local fundamental object has automatic storage duration. It is owned by the function activation, not by manual memory-management code.

#### Copying, moving, allocation, and destruction

Copying a fundamental value copies the value representation. There is no dynamic allocation, no user-defined move operation, and no destructor work for these local fundamental objects.

#### Why result occurs

The result occurs because the language gives these built-in type names direct meaning. No header is needed for `int`, `double`, `bool`, or `char`.

#### Contrasting case

Snippet:

```cpp
std::string label{"fundamental types"};
```

`std::string` is not a fundamental type. It is a standard library class type, so it requires a header and has class behavior beyond this chapter's core focus.

#### Common mistake, violated rule, and correction

Mistake: assume every type behaves like `int`.

Violated rule: distinguish type families before reasoning about values.

Correction:

```cpp
int itemCount{4};
double averageDistance{42.0 / itemCount};
```

Use an appropriate type for the value category you need.

#### Relationship to real project work

Configuration flags, counters, measurements, status booleans, and single-character codes are common in real C++ projects. Choosing a type carelessly can make later validation and debugging unreliable.

#### Final local mental model

A fundamental type is a built-in contract between your source code and the C++ implementation: it tells the compiler what kind of value can exist, how operations are checked, and what kind of storage is needed.

### 10.2 Integer types, signedness awareness, and range

#### Concrete conclusion

Integer types represent whole numbers, but their signedness and range matter. `int`, `long long`, and `unsigned int` are not interchangeable habits.

#### Problem solved

This solves the assumption that "integer" means one universal type with unlimited range and harmless conversions.

#### Technical significance

Integer range affects overflow risk, comparison behavior, file sizes, counts, protocol values, and API compatibility. Signedness affects how arithmetic and comparisons are interpreted.

#### Boundary classification

- Language: signed and unsigned integer types.
- Library: `std::numeric_limits<int>::min()` and `std::numeric_limits<int>::max()`.
- Tooling: debugger watch windows reveal concrete local values.
- Project: the lab separates signed count, large count, and unsigned capacity example.

#### Mechanism trace

1. The compiler sees the declared integer type.
2. It checks whether the literal fits the type.
3. It stores the selected value in the local object.
4. Arithmetic later follows the usual arithmetic rules for the involved types.

#### Example code

Snippet:

```cpp
int signedCount{42};
long long largeCount{9'000'000'000LL};
unsigned int capacityExample{120U};
```

#### Line-by-line explanation

- `signedCount` uses `int` for an ordinary signed local count.
- `largeCount` uses `long long` because the literal is intentionally large.
- `capacityExample` uses `unsigned int` only for a non-negative capacity-style example, not as a default habit.

#### Compile-time process

The compiler validates each braced initializer. A literal that cannot fit safely in the target type should be caught earlier when list initialization prevents narrowing.

#### Link process when relevant

The integer declarations do not add link dependencies. The link step only needs the object files containing `buildTypeLiteralReport`, `printTypeLiteralReport`, and `main`.

#### Runtime process

At runtime, the objects hold the exact values that passed compile-time checks, and the report prints those values.

#### Object lifetime and ownership

The integer objects live only while `buildTypeLiteralReport` is active. The returned report stores copies of their values.

#### Copying, moving, allocation, and destruction

Returning the report copies or elides the stored integer values as part of returning an aggregate object. The integer members themselves do not allocate memory.

#### Why result occurs

`long long` can represent at least 64 bits, so it is suitable for the sample `9'000'000'000LL` value. `unsigned int` has no negative values, so it must not be used to hide signedness problems.

#### Contrasting case

Snippet:

```cpp
int tooSmall{9'000'000'000LL};
```

This should be rejected because the large literal cannot be safely represented as an `int` on ordinary implementations.

#### Common mistake, violated rule, and correction

Mistake: assume `int` size is universal.

Violated rule: do not write code that depends on a guessed implementation range.

Correction:

```cpp
int intMaximum{std::numeric_limits<int>::max()};
```

Ask the implementation for the range when range matters.

#### Relationship to real project work

Integer choices appear in serialization, database IDs, file offsets, buffer sizes, and counters. A wrong integer type can pass small tests and fail on realistic data.

#### Final local mental model

An integer declaration is a range decision. Pick signedness and size intentionally, then verify the implementation when the range matters.

### 10.3 Floating-point types, precision, and decimal assumptions

#### Concrete conclusion

Floating-point types such as `double` represent approximate real-number values, not exact decimal arithmetic.

#### Problem solved

This solves the assumption that `36.6`, `0.1`, or `7.0 / 2.0` are stored exactly like decimal text.

#### Technical significance

Floating-point approximation affects measurements, money-like calculations, physics, graphics, data processing, tolerance checks, and tests.

#### Boundary classification

- Language: floating-point literal and `double` type.
- Library: `std::numeric_limits<double>::lowest()` and `std::numeric_limits<double>::max()`.
- Tooling: debugger displays approximate values.
- Project: the lab prints temperature and double range observations.

#### Mechanism trace

1. The compiler reads a floating-point literal such as `36.6`.
2. It assigns the literal a floating-point type, commonly `double` for unsuffixed decimal literals.
3. The initializer creates a `double` object.
4. Output prints a formatted view of the stored value.

#### Example code

Snippet:

```cpp
double temperatureReading{36.6};
double preciseDivisionResult{7.0 / 2.0};
```

#### Line-by-line explanation

- `temperatureReading` stores an approximate representation of the decimal source token.
- `preciseDivisionResult` uses floating-point operands, so the result preserves the fractional part.

#### Compile-time process

The compiler classifies the literals and checks that the expressions can initialize `double` objects.

#### Link process when relevant

No special link step is caused by declaring `double`; the executable link still connects the lab object files and standard output machinery.

#### Runtime process

The program performs floating-point operations using the implementation's floating-point representation and then prints the observed values.

#### Object lifetime and ownership

The `double` locals are automatic objects. The returned report stores copied floating-point values.

#### Copying, moving, allocation, and destruction

Copying a `double` copies its value representation. No dynamic allocation or destructor behavior is involved.

#### Why result occurs

Binary floating-point can represent many fractions efficiently but cannot represent every decimal fraction exactly.

#### Contrasting case

Snippet:

```cpp
int integerDivisionResult{7 / 2};
double preciseDivisionResult{7.0 / 2.0};
```

The first expression uses integer division and produces `3`. The second uses floating-point division and produces `3.5`.

#### Common mistake, violated rule, and correction

Mistake: assume double arithmetic is exact decimal arithmetic.

Violated rule: do not compare measured floating-point results as if every decimal fraction is exact.

Correction:

```cpp
double average{7.0 / 2.0};
```

Use floating-point operands when a fractional result is required, and use tolerances when comparing computed measurements.

#### Relationship to real project work

Sensor data, timers, graphics coordinates, and scientific values often need floating-point types. Correct code treats them as approximations, not as exact decimal strings.

#### Final local mental model

`double` is a practical measurement type. It is usually the right beginner default for fractional values, but it is not a promise of exact decimal storage.

### 10.4 bool, char, and character literals

#### Concrete conclusion

`bool` stores `true` or `false`, and `char` stores a character code unit. A character literal such as `'A'` is not the same as a string literal such as `"A"`.

#### Problem solved

This solves the confusion between boolean states, single characters, and short text.

#### Technical significance

Boolean and character values appear in flags, parsers, command-line tools, file formats, text handling, and validation code.

#### Boundary classification

- Language: `bool`, `char`, boolean literals, and character literals.
- Library: `std::cout << std::boolalpha` prints booleans as words.
- Tooling: debugger shows character values and sometimes numeric code units.
- Project: the lab prints a truth value and a grade letter.

#### Mechanism trace

1. The compiler reads `true` as a boolean literal.
2. The compiler reads `'A'` as a character literal.
3. Local objects store those values.
4. Output formatting decides how the values are displayed.

#### Example code

Snippet:

```cpp
bool truthValue{true};
char gradeLetter{'A'};
std::string stringLiteralObservation{"fundamental types"};
```

#### Line-by-line explanation

- `truthValue` stores a boolean state.
- `gradeLetter` stores one character literal.
- `stringLiteralObservation` observes a string literal through `std::string` without teaching raw arrays yet.

#### Compile-time process

The compiler checks that `true` initializes `bool`, that `'A'` initializes `char`, and that the string literal can initialize a `std::string`.

#### Link process when relevant

Using `std::string` and output streams may require standard library symbols during linking, but the fundamental `bool` and `char` objects themselves do not.

#### Runtime process

The program sets `std::cout` to `std::boolalpha`, so the boolean prints as `true` or `false` instead of `1` or `0`.

#### Object lifetime and ownership

The boolean and character locals live inside `buildTypeLiteralReport`. The `std::string` object owns its copied text while it is alive.

#### Copying, moving, allocation, and destruction

Copying `bool` and `char` is simple value copying. The `std::string` may manage storage internally, but this chapter treats it only as a safe text observation object.

#### Why result occurs

`std::boolalpha` changes stream formatting, while `char` output displays a character representation rather than an integer by default.

#### Contrasting case

Snippet:

```cpp
char oneCharacter{'A'};
std::string oneCharacterText{"A"};
```

The first object stores one `char`. The second object stores text managed by `std::string`.

#### Common mistake, violated rule, and correction

Mistake: assume `char` signedness is universal.

Violated rule: do not rely on implementation-defined character signedness for numeric logic.

Correction:

```cpp
char gradeLetter{'A'};
```

Use `char` for character data here, not for signed numeric range decisions.

#### Relationship to real project work

Booleans communicate state clearly. Characters are common in text parsing, but serious text processing requires later chapters on encodings and strings.

#### Final local mental model

Use `bool` for yes-or-no state, `char` for one character code unit, and `std::string` for beginner-safe text storage.

### 10.5 Literal types and how source tokens get types

#### Concrete conclusion

Literals are source-code tokens that already carry type information before they initialize objects.

#### Problem solved

This solves the belief that literals are untyped text until assigned to a variable.

#### Technical significance

Literal type affects overload selection, arithmetic, narrowing diagnostics, `auto` deduction, and whether the code communicates intent.

#### Boundary classification

- Language: integer, floating-point, character, boolean, and string literals.
- Library: `std::string` can be initialized from a string literal.
- Tooling: debugger shows the resulting object types, not just the source tokens.
- Project: the lab uses representative literal forms.

#### Mechanism trace

1. The compiler tokenizes `42`, `9'000'000'000LL`, `120U`, `36.6`, `true`, `'A'`, and `"fundamental types"`.
2. Each token receives literal rules from the language.
3. Declarations combine those literal values with target object types.
4. Invalid or narrowing combinations may be rejected.

#### Example code

Snippet:

```cpp
int signedCount{42};
long long largeCount{9'000'000'000LL};
unsigned int capacityExample{120U};
double temperatureReading{36.6};
char gradeLetter{'A'};
std::string stringLiteralObservation{"fundamental types"};
```

#### Line-by-line explanation

- `42` is an integer literal suitable for `int`.
- `9'000'000'000LL` uses a suffix to communicate `long long`.
- `120U` uses a suffix to communicate unsigned intent.
- `36.6` is a floating-point literal.
- `'A'` is a character literal.
- `"fundamental types"` is a string literal observed through `std::string`.

#### Compile-time process

The compiler assigns token categories and checks whether the target object can be initialized from each literal.

#### Link process when relevant

Literal processing is compile-time work. Linking is only affected by the functions and library facilities that use the initialized objects.

#### Runtime process

At runtime, the program uses objects that have already been type-checked and initialized from accepted literal tokens.

#### Object lifetime and ownership

Literal tokens are source constructs. The objects initialized from them have lifetimes determined by their declarations.

#### Copying, moving, allocation, and destruction

Fundamental literal-initialized objects copy as values. The `std::string` object may allocate, but string storage mechanics are not the focus of this chapter.

#### Why result occurs

The result occurs because C++ has literal rules before assignment or initialization rules are applied.

#### Contrasting case

Snippet:

```cpp
auto wholeNumber = 42;
auto measurement = 42.0;
```

The first `auto` object is deduced from an integer literal. The second is deduced from a floating-point literal.

#### Common mistake, violated rule, and correction

Mistake: write numeric suffixes casually or ignore them completely.

Violated rule: literal spelling is part of type communication.

Correction:

```cpp
long long largeCount{9'000'000'000LL};
unsigned int capacityExample{120U};
```

Use suffixes only when they clarify a real type decision.

#### Relationship to real project work

Magic constants, protocol constants, sizes, IDs, and thresholds often start as literals. Their spelling can either document intent or hide a bug.

#### Final local mental model

A literal is not just text. It is a typed source value that enters the compiler's type system before your program runs.

### 10.6 auto deduction for local variables

#### Concrete conclusion

`auto` asks the compiler to deduce a local variable's type from its initializer. It does not mean "dynamic type" or "unknown type".

#### Problem solved

This solves the misconception that `auto` postpones type decisions until runtime.

#### Technical significance

`auto` can reduce repetition and improve readability, but it can also hide an unintended type when the initializer is not obvious.

#### Boundary classification

- Language: placeholder type specifier and deduction from initializer.
- Library: no library dependency is required for simple local `auto`.
- Tooling: CLion can show the deduced type in hints and debugger views.
- Project: the lab uses simple integer and floating-point `auto` declarations.

#### Mechanism trace

1. The compiler sees `auto`.
2. It reads the initializer expression.
3. It applies deduction rules.
4. It replaces `auto` with the deduced type for that declaration.

#### Example code

Snippet:

```cpp
auto autoDeducedIntegerValue = 17;
auto autoDeducedFloatingValue = 17.5;
```

#### Line-by-line explanation

- `autoDeducedIntegerValue` is deduced as `int`.
- `autoDeducedFloatingValue` is deduced as `double`.

#### Compile-time process

The compiler must know the type before generating code. If there is no initializer for a local `auto` variable, deduction cannot happen.

#### Link process when relevant

`auto` itself has no link-time meaning. The compiled object file contains the chosen concrete type.

#### Runtime process

Runtime sees only ordinary local objects with concrete types. There is no runtime `auto` object category.

#### Object lifetime and ownership

The deduced objects have ordinary automatic lifetime just like explicitly typed local variables.

#### Copying, moving, allocation, and destruction

These two deduced objects are fundamental values. Copying them copies values, and no allocation occurs.

#### Why result occurs

The result occurs because unsuffixed `17` is an integer literal and unsuffixed `17.5` is a floating-point literal commonly deduced as `double`.

#### Contrasting case

Snippet:

```cpp
auto value = 17;
double explicitMeasurement{17};
```

The first line deduces `int`; the second line explicitly requests `double`.

#### Common mistake, violated rule, and correction

Mistake: use `auto` without checking the deduced type.

Violated rule: do not hide a type decision that is important to correctness.

Correction:

```cpp
auto count = 17;
double measurement{17.0};
```

Use `auto` when the initializer makes the type obvious or when the exact type is intentionally derived from an expression.

#### Relationship to real project work

`auto` is common in modern C++ projects, especially with iterators and factory functions. This chapter limits it to simple local values so you can build a correct mental model first.

#### Final local mental model

`auto` is compile-time type deduction from an initializer. Always inspect the initializer before trusting the deduced type.

### 10.7 const local objects and const-correct thinking

#### Concrete conclusion

A local `const` object must be initialized and cannot be modified through that name afterward.

#### Problem solved

This solves accidental mutation of values that are intended to remain fixed after declaration.

#### Technical significance

`const` communicates intent to readers, enables earlier diagnostics, and supports safer code in larger functions.

#### Boundary classification

- Language: cv-qualification and mutation rules.
- Library: no library dependency for local `const int`.
- Tooling: debugger and editor hints show const-qualified names.
- Project: the lab stores the maximum retry count as a local `const int`.

#### Mechanism trace

1. The compiler reads `const int`.
2. It requires a valid initializer for the local object.
3. It rejects later attempts to assign through that name.
4. Runtime uses the initialized value normally.

#### Example code

Snippet:

```cpp
const int maximumRetryCount{3};
```

#### Line-by-line explanation

- `const` says the name cannot be used to modify the object after initialization.
- `int` gives the object its fundamental type.
- `{3}` initializes the object with a checked value.

#### Compile-time process

The compiler records the const qualification and reports an error if later code tries to assign to `maximumRetryCount`.

#### Link process when relevant

A local `const int` inside a function has no external link responsibility in this lab.

#### Runtime process

Runtime reads the value just like any other local integer. The protection is enforced by the compiler before runtime.

#### Object lifetime and ownership

The object has automatic lifetime. It is owned by the function activation and ends when the function returns.

#### Copying, moving, allocation, and destruction

Copying the value into the report copies an `int`. No allocation, move operation, or destructor is involved.

#### Why result occurs

The compiler can reject mutation because the declaration includes a const qualifier.

#### Contrasting case

Snippet:

```cpp
int retryCount{3};
retryCount = 4;
```

This is valid because the object is not const. That flexibility is useful only when mutation is part of the design.

#### Common mistake, violated rule, and correction

Mistake: add `const` after writing code that already depends on mutation.

Violated rule: decide whether a local value should change at the declaration site.

Correction:

```cpp
const int maximumRetryCount{3};
```

Use `const` when the value is a fixed fact for the rest of the scope.

#### Relationship to real project work

Local constants make review easier. A reader can trust that a threshold, configuration value, or computed fixed result will not change unexpectedly later in the function.

#### Final local mental model

`const` is an early promise: initialize once, then prevent accidental mutation through that name.

### 10.8 Initialization details: default, copy, direct, list, and value initialization

#### Concrete conclusion

C++ has several initialization forms, and the syntax affects what checks the compiler performs.

#### Problem solved

This solves the idea that all declarations with an equal sign, parentheses, braces, or no initializer mean the same thing.

#### Technical significance

Initialization syntax affects narrowing diagnostics, default state, overload behavior in later chapters, and whether a local fundamental object has a usable value.

#### Boundary classification

- Language: default, copy, direct, list, and value initialization.
- Library: not required for fundamental examples.
- Tooling: compiler diagnostics expose invalid initialization forms.
- Project: the lab prefers brace initialization for local values.

#### Mechanism trace

1. The parser recognizes the declaration syntax.
2. The compiler classifies the initialization form.
3. The compiler applies the corresponding rules.
4. Runtime creates the object only after the source is accepted.

#### Example code

Snippet:

```cpp
int copyInitialized = 42;
int directInitialized(42);
int listInitialized{42};
int valueInitialized{};
```

#### Line-by-line explanation

- `copyInitialized` uses copy initialization syntax.
- `directInitialized` uses direct initialization syntax.
- `listInitialized` uses list initialization syntax.
- `valueInitialized` uses value initialization and becomes zero for `int`.

#### Compile-time process

The compiler chooses the initialization rule based on syntax. For list initialization, it rejects narrowing conversions for scalar types.

#### Link process when relevant

These local declarations do not change link behavior. Link behavior matters only when the function definitions are combined into the executable.

#### Runtime process

Each accepted declaration creates an object with the value selected by its initialization rule.

#### Object lifetime and ownership

All four example objects have automatic lifetime inside their scope.

#### Copying, moving, allocation, and destruction

These fundamental objects do not allocate and do not run destructors. The names identify independent local values.

#### Why result occurs

C++ initialization syntax has separate grammar and semantics. Braces are not only visual style; they trigger list-initialization rules.

#### Contrasting case

Snippet:

```cpp
int defaultInitialized;
int valueInitialized{};
```

For a local fundamental object, reading `defaultInitialized` before assignment is wrong because no usable initial value was provided. `valueInitialized` is initialized to zero.

#### Common mistake, violated rule, and correction

Mistake: default-initialize a local fundamental object and read it.

Violated rule: always initialize local fundamental objects before reading them.

Correction:

```cpp
int safeCount{};
```

Use an initializer at the declaration site.

#### Relationship to real project work

Initialization mistakes create unstable bugs because uninitialized values may appear to work during one run and fail during another.

#### Final local mental model

Initialization syntax is part of program meaning. Prefer an explicit initializer, and use braces when narrowing would be a mistake.

### 10.9 Brace initialization and narrowing prevention

#### Concrete conclusion

Brace initialization helps the compiler reject narrowing conversions before runtime.

#### Problem solved

This solves silent truncation when a programmer accidentally initializes an integer from a fractional value.

#### Technical significance

Narrowing prevention catches data loss at compile time, before tests or users encounter corrupted values.

#### Boundary classification

- Language: list initialization and narrowing checks.
- Library: no library dependency.
- Tooling: the compiler emits diagnostics for narrowing.
- Project: the lab uses `static_cast<int>` only where truncation is intentional.

#### Mechanism trace

1. The compiler sees braces around an initializer.
2. It applies list-initialization rules.
3. If the conversion is narrowing, the program is rejected.
4. If truncation is intentional, the programmer must write it explicitly.

#### Example code

Snippet:

```cpp
double temperatureReading{36.6};
int intentionalConvertedValue{static_cast<int>(temperatureReading)};
```

#### Line-by-line explanation

- `temperatureReading` stores the fractional value as a `double`.
- `static_cast<int>` makes the lossy conversion visible.
- `intentionalConvertedValue` receives the truncated integer result.

#### Compile-time process

The compiler accepts the explicit cast because the programmer has written a named conversion. Without the cast, `int value{temperatureReading};` would be rejected for narrowing.

#### Link process when relevant

The cast is compile-time expression semantics and does not add link dependencies.

#### Runtime process

At runtime, the floating-point value is converted to an integer value according to the conversion rules, so the fractional part is discarded.

#### Object lifetime and ownership

Both objects are local automatic objects. The report stores copies of the observed values.

#### Copying, moving, allocation, and destruction

No dynamic allocation occurs. Copying stores numeric values in the returned report.

#### Why result occurs

The result occurs because `static_cast<int>` requests a conversion from `double` to `int`, and that conversion truncates toward zero for positive finite values such as `36.6`.

#### Contrasting case

Snippet:

```cpp
int rejected{36.6};
```

This should be rejected because list initialization detects narrowing.

#### Common mistake, violated rule, and correction

Mistake: treat `static_cast` as magic safety.

Violated rule: a named cast makes a conversion explicit; it does not prove the conversion preserves information.

Correction:

```cpp
int intentionalConvertedValue{static_cast<int>(temperatureReading)};
```

Use the cast only when the truncation is reviewed and desired.

#### Relationship to real project work

Parsing, serialization, UI display, graphics coordinates, and database boundaries often require conversions. Making lossy conversions explicit makes reviews safer.

#### Final local mental model

Braces ask the compiler to protect you from accidental narrowing. `static_cast` is the written note that says the loss was intentional.

### 10.10 sizeof, numeric_limits, and implementation-dependent facts

#### Concrete conclusion

`sizeof` and `std::numeric_limits` let code observe implementation facts instead of guessing them.

#### Problem solved

This solves platform folklore such as "an `int` is always four bytes" or "a `char` is always signed".

#### Technical significance

Implementation-dependent facts affect portability, binary layout, numeric range, and diagnostic output.

#### Boundary classification

- Language: `sizeof` reports size in bytes.
- Library: `std::numeric_limits` reports numeric type properties.
- Tooling: compiler, standard library, and target ABI determine observed results.
- Project: the lab prints sizes and numeric bounds.

#### Mechanism trace

1. The compiler accepts `sizeof(int)` and `sizeof(double)`.
2. The standard library provides `std::numeric_limits<T>` specializations.
3. The executable prints the implementation's observed values.
4. The learner compares observations with assumptions.

#### Example code

Snippet:

```cpp
std::size_t intSize{sizeof(int)};
int intMaximum{std::numeric_limits<int>::max()};
double doubleLowest{std::numeric_limits<double>::lowest()};
```

#### Line-by-line explanation

- `sizeof(int)` reports the size of `int` in bytes.
- `std::numeric_limits<int>::max()` reports the largest representable `int`.
- `std::numeric_limits<double>::lowest()` reports the most negative finite `double`.

#### Compile-time process

The compiler knows the size of fundamental types for the selected target. The standard library headers expose numeric-limit queries.

#### Link process when relevant

These queries are typically compile-time or inline standard library operations. The normal executable link still combines the lab object files.

#### Runtime process

The program prints the stored observations. Some numbers may differ across compilers, platforms, and target ABIs.

#### Object lifetime and ownership

The observed values are stored as local automatic objects and copied into the report.

#### Copying, moving, allocation, and destruction

No dynamic allocation is caused by `sizeof` or numeric-limit queries for fundamental types.

#### Why result occurs

The result occurs because the C++ standard sets minimum guarantees and categories, while specific implementations choose concrete sizes and ranges within those rules.

#### Contrasting case

Snippet:

```cpp
int assumedMaximum{2147483647};
int queriedMaximum{std::numeric_limits<int>::max()};
```

The first line hard-codes a platform assumption. The second asks the implementation.

#### Common mistake, violated rule, and correction

Mistake: assume `int` size is universal.

Violated rule: do not bake implementation-dependent facts into learning code without checking them.

Correction:

```cpp
std::size_t intSize{sizeof(int)};
int intMaximum{std::numeric_limits<int>::max()};
```

Use observation tools when the fact is platform-dependent.

#### Relationship to real project work

Cross-platform projects, binary protocols, file formats, and C interfaces require careful size and range thinking.

#### Final local mental model

When a fact depends on the compiler, standard library, or target platform, ask the implementation instead of memorizing a number.

### 10.11 Debugger inspection of type, value, and const state

#### Concrete conclusion

The debugger is a learning tool for verifying type, value, and const state at the exact point where a local object exists.

#### Problem solved

This solves the gap between reading a declaration and proving what the program actually created.

#### Technical significance

Debugger inspection builds evidence-based habits. It also helps identify mistakes in type choice, initialization, conversion, and const usage.

#### Boundary classification

- Language: declarations define types and lifetimes.
- Library: output confirms values after the report is built.
- Tooling: CLion and the MSVC debugger show local state.
- Project: breakpoints in `buildTypeLiteralReport` expose every Chapter 3 concept.

#### Mechanism trace

1. Set a breakpoint in `buildTypeLiteralReport`.
2. Start the `chapter03_type_literal_inspector` target.
3. Step over each declaration.
4. Watch the local variable list update.
5. Compare debugger state with printed output.

#### Example code

Snippet:

```cpp
const int maximumRetryCount{3};
auto autoDeducedFloatingValue = 17.5;
int intentionalConvertedValue{static_cast<int>(temperatureReading)};
```

#### Line-by-line explanation

- `maximumRetryCount` should appear as an initialized const local.
- `autoDeducedFloatingValue` should appear as a concrete floating-point local.
- `intentionalConvertedValue` should show the truncated integer result after the cast executes.

#### Compile-time process

The compiler emits debug information for source locations, variables, and types when the debug configuration is used.

#### Link process when relevant

The linker combines object files and preserves enough debug information for the debugger to map machine execution back to source lines.

#### Runtime process

The debugger pauses the running process, reads current stack-frame data, and displays local values.

#### Object lifetime and ownership

Locals are visible only while their scope is active. After `buildTypeLiteralReport` returns, its local objects are gone, but copied values remain in the returned report.

#### Copying, moving, allocation, and destruction

The debugger lets you observe copied report values after the function returns. It does not change object ownership.

#### Why result occurs

The result occurs because debug builds preserve source-level information and because local automatic objects have a defined active scope.

#### Contrasting case

Snippet:

```cpp
int value{42};
```

If you try to inspect `value` after leaving its scope, the debugger cannot treat it as a live local object.

#### Common mistake, violated rule, and correction

Mistake: trust a mental prediction without checking the actual deduced type or converted value.

Violated rule: use evidence when learning implementation-sensitive behavior.

Correction:

```cpp
auto autoDeducedIntegerValue = 17;
```

Step over the declaration and verify the deduced type in the debugger.

#### Relationship to real project work

Professional debugging often starts by proving what values and types exist at a breakpoint. This chapter uses small examples to train that habit.

#### Final local mental model

The debugger is not a substitute for understanding the language, but it is a precise way to test your understanding against the running program.

## 11. API, Syntax, Compiler Flag, or Tool Index

| Item | Category | Meaning in this chapter |
| --- | --- | --- |
| `int` | Language type | Ordinary signed integer type for small whole-number examples. |
| `long long` | Language type | Larger signed integer type with at least 64 bits. |
| `unsigned int` | Language type | Non-negative integer type used only when unsigned semantics are intentional. |
| `double` | Language type | Floating-point type for approximate fractional values. |
| `bool` | Language type | Boolean state type with `true` and `false`. |
| `char` | Language type | Character code unit type. |
| `auto` | Language syntax | Deduces a concrete type from an initializer. |
| `const` | Language qualifier | Prevents mutation through the qualified name. |
| `{}` | Language syntax | List initialization or value initialization depending on context. |
| `static_cast<int>` | Language cast | Makes an intentional conversion explicit. |
| `sizeof` | Language operator | Reports size in bytes. |
| `std::numeric_limits` | Standard library | Reports numeric properties for arithmetic types. |
| `std::boolalpha` | Standard library | Prints booleans as `true` or `false`. |
| `add_subdirectory` | CMake command | Connects Chapter 3 to the root-managed CMake build. |
| `add_executable` | CMake command | Defines the lab executable target. |
| `target_compile_features` | CMake command | Requests C++20 for the target. |
| `/W4` | MSVC option | Enables a high warning level. |
| `/permissive-` | MSVC option | Requests stricter standards conformance. |
| `/Zc:__cplusplus` | MSVC option | Reports a conforming `__cplusplus` value. |
| `/EHsc` | MSVC option | Uses standard C++ exception-handling semantics. |

## 12. Common Error and Diagnostic Table

| Mistake | Why it is wrong | Correction |
| --- | --- | --- |
| Assuming `int` size is universal | The standard provides minimum guarantees, while implementations choose concrete sizes. | Use `sizeof(int)` and `std::numeric_limits<int>`. |
| Assuming `char` signedness is universal | Plain `char` can behave as signed or unsigned depending on implementation. | Use `char` for character data, not numeric signedness logic. |
| Expecting integer division to preserve fractions | `7 / 2` uses integer division and produces `3`. | Use floating-point operands such as `7.0 / 2.0`. |
| Using `auto` without checking the initializer | `auto` deduces from the initializer, which may not be the type you intended. | Inspect the initializer and debugger type. |
| Adding `const` after needing mutation | `const` prevents assignment through that name. | Decide constness at the declaration site. |
| Reading a default-initialized local fundamental object | A local fundamental object with no initializer has no safe value to read. | Initialize it with `{}` or a concrete value. |
| Using copy initialization when narrowing should be rejected | Copy initialization may allow conversions that hide data loss. | Prefer braces for local numeric declarations. |
| Treating `static_cast` as magic safety | A named cast makes intent explicit but can still lose data. | Use it only for reviewed conversions. |
| Assuming `double` is exact decimal arithmetic | Binary floating-point cannot represent every decimal fraction exactly. | Treat floating-point values as approximations. |

## 13. Final Mini Project

The mini project is `chapter03_type_literal_inspector`. It is intentionally small and debugger-friendly.

Project path:

```txt
chapters/03-fundamental-types-literals-auto-const/labs/type-literal-inspector
```

Target name:

```txt
chapter03_type_literal_inspector
```

Test name:

```txt
chapter03_type_literal_inspector_runs
```

Root CMake integration path:

```txt
D:/Cpp-fundamental/CMakeLists.txt
  chapters/CMakeLists.txt
    chapters/03-fundamental-types-literals-auto-const/CMakeLists.txt
      labs/CMakeLists.txt
        labs/type-literal-inspector/CMakeLists.txt
```

Public API:

```cpp
namespace chapter03 {

struct TypeLiteralReport;

TypeLiteralReport buildTypeLiteralReport();
void printTypeLiteralReport(const TypeLiteralReport& report);

} // namespace chapter03
```

Lab behavior:

- Create local objects using `int`, `long long`, `unsigned int`, `double`, `bool`, `char`, and `std::string`.
- Demonstrate integer, floating-point, character, boolean, and string literals.
- Demonstrate simple local `auto` deduction.
- Demonstrate a local `const` object.
- Demonstrate brace initialization and an explicit `static_cast`.
- Print `sizeof` observations.
- Print `std::numeric_limits` observations.

Validation commands:

```bash
cmake --preset clion-msvc-debug
cmake --build --preset clion-msvc-debug
ctest --preset clion-msvc-debug --output-on-failure
```

Debug exercise:

1. Break in `buildTypeLiteralReport`.
2. Step over `int signedCount{42};`.
3. Confirm the local type and value.
4. Step over `auto autoDeducedIntegerValue = 17;`.
5. Confirm the deduced type.
6. Step over `const int maximumRetryCount{3};`.
7. Confirm that the debugger shows a fixed local value.
8. Step over the `static_cast<int>` line.
9. Confirm that `36.6` becomes `36`.
10. Continue to `printTypeLiteralReport` and compare output.

## 14. Retrieval Practice and Concept Compression

Answer these without looking first:

1. What does `auto` use to deduce a local variable's type?
2. Why does `int value{36.6};` fail while `int value = 36.6;` may compile?
3. What is the difference between `'A'` and `"A"`?
4. Why should `unsigned int` not be your default counter type?
5. What does `const` protect in a local declaration?
6. Why does `7 / 2` produce `3`?
7. Why does `7.0 / 2.0` produce a fractional result?
8. What does `sizeof(int)` report?
9. Why should `std::numeric_limits<int>::max()` be preferred over a memorized maximum?
10. Why does `static_cast<int>(temperatureReading)` not make the conversion lossless?

Compressed answer model:

```txt
Every local declaration chooses a type, creates an object, and gives it an initial value. Literal spelling influences type. auto deduces a concrete type from the initializer. const prevents later mutation through the name. Brace initialization helps reject narrowing. sizeof and numeric_limits reveal implementation facts instead of relying on guesses.
```

## 15. Artifact Responsibility and Verification Matrix

| Artifact | Created or updated | Verification focus |
| --- | --- | --- |
| `chapters/CMakeLists.txt` | Updated | Contains `add_subdirectory(03-fundamental-types-literals-auto-const)`. |
| `chapters/03-fundamental-types-literals-auto-const/learning-guide.md` | Created | Contains Chapter 3 teaching material and lab instructions. |
| `chapters/03-fundamental-types-literals-auto-const/CMakeLists.txt` | Created | Connects the chapter to its labs directory. |
| `chapters/03-fundamental-types-literals-auto-const/labs/CMakeLists.txt` | Created | Connects the lab directory. |
| `labs/type-literal-inspector/CMakeLists.txt` | Created | Defines `chapter03_type_literal_inspector` and its CTest test. |
| `include/chapter03/type_literal_report.hpp` | Created | Declares the report and public functions. |
| `src/type_literal_report.cpp` | Created | Implements report construction and printing. |
| `src/main.cpp` | Created | Runs the report. |

Verification matrix:

| Check | Expected result |
| --- | --- |
| Root CMake configure | `chapter03_type_literal_inspector` is included when opening the root. |
| Build | Target compiles as part of the root project when the local toolchain is available. |
| CTest | `chapter03_type_literal_inspector_runs` executes the lab. |
| Debugger | Breakpoint in `buildTypeLiteralReport` shows local type and value changes. |
| Source inspection | No constructors, manual allocation, inheritance, virtual dispatch, concurrency, or formatting library use. |

## 16. Study Note Conversion Requirements

When converting this chapter into personal notes:

- Preserve the distinction between fundamental type, object, variable, literal, and initializer.
- Do not collapse all initialization syntax into "assignment".
- Keep `auto` as compile-time deduction, not runtime dynamic typing.
- Keep `const` as local mutation prevention through a name, not as ownership or lifetime management.
- Record implementation-dependent observations as observations from your toolchain.
- Keep narrowing examples paired with the rule that braces help reject accidental data loss.
- Keep the string literal observation shallow; raw arrays and pointer decay belong to later material.

Recommended note format:

```txt
Concept:
Local example:
Compiler rule:
Debugger observation:
Common mistake:
Correction:
```

## 17. Final Assessment Questions

1. Explain why `long long largeCount{9'000'000'000LL};` is more intentional than forcing the same literal into `int`.
2. Explain what the compiler does with `auto autoDeducedFloatingValue = 17.5;`.
3. Explain why `const int maximumRetryCount{3};` must be initialized.
4. Explain the difference between default initialization and value initialization for a local `int`.
5. Explain why `int intentionalConvertedValue{static_cast<int>(temperatureReading)};` should be reviewed carefully.
6. Explain why `std::numeric_limits<double>::max()` and `std::numeric_limits<double>::lowest()` answer different questions.
7. Explain what you should inspect in CLion when stopped inside `buildTypeLiteralReport`.
8. Explain why a string literal is observed in this chapter but raw arrays are not taught here.

## 18. Final Mental Model

C++ local declarations are not casual labels attached to values. They are precise compile-time contracts:

```txt
declaration syntax + type or auto + initializer = object with a checked initial state
```

Use this local decision model:

1. If the value is whole-number data, choose an integer type intentionally.
2. If the value is fractional measurement data, use a floating-point type and expect approximation.
3. If the value is a yes-or-no state, use `bool`.
4. If the value is one character code unit, use `char`.
5. If the type is obvious from the initializer and clarity improves, consider `auto`.
6. If the value should not change after initialization, make it `const`.
7. If narrowing would be a bug, use braces and let the compiler help.
8. If conversion is intentional, make it explicit and review the loss.
9. If a size or range depends on the implementation, query it.
10. If you are unsure, debug the declaration and observe the actual local state.

## 19. Official Documentation Reading List

Read these as reference material, not as material to memorize line by line:

- cppreference: Fundamental types
  - https://en.cppreference.com/w/cpp/language/types
- cppreference: Initialization
  - https://en.cppreference.com/w/cpp/language/initialization
- cppreference: List initialization
  - https://en.cppreference.com/w/cpp/language/list_initialization
- cppreference: Placeholder type specifiers and `auto`
  - https://en.cppreference.com/w/cpp/language/auto
- cppreference: cv qualifiers and `const`
  - https://en.cppreference.com/w/cpp/language/cv
- cppreference: `sizeof`
  - https://en.cppreference.com/w/cpp/language/sizeof
- cppreference: `std::numeric_limits`
  - https://en.cppreference.com/w/cpp/types/numeric_limits
- C++ Core Guidelines: ES.20, always initialize an object
  - https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#es20-always-initialize-an-object
- C++ Core Guidelines: ES.23, prefer brace initialization
  - https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#es23-prefer-the--initializer-syntax
- C++ Core Guidelines: ES.46, avoid narrowing conversions
  - https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#es46-avoid-lossy-narrowing-truncating-arithmetic-conversions
- CMake: `add_subdirectory`
  - https://cmake.org/cmake/help/latest/command/add_subdirectory.html
- CMake: `add_executable`
  - https://cmake.org/cmake/help/latest/command/add_executable.html
- CMake: `target_compile_features`
  - https://cmake.org/cmake/help/latest/command/target_compile_features.html
- CMake: `target_include_directories`
  - https://cmake.org/cmake/help/latest/command/target_include_directories.html
- CMake: `target_compile_options`
  - https://cmake.org/cmake/help/latest/command/target_compile_options.html
- CMake: `add_test`
  - https://cmake.org/cmake/help/latest/command/add_test.html
- Microsoft MSVC: `/W4`, `/permissive-`, `/Zc:__cplusplus`, and `/EHsc`
  - https://learn.microsoft.com/cpp/build/reference/compiler-options-listed-by-category
