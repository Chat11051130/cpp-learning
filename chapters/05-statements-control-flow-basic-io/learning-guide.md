# Chapter 5: Statements, Control Flow, and Basic I/O

## Table of Contents

1. [Chapter Scope and Technical Boundaries](#1-chapter-scope-and-technical-boundaries)
2. [Why This Chapter Matters](#2-why-this-chapter-matters)
3. [Prerequisite Contract](#3-prerequisite-contract)
4. [Learning Objectives](#4-learning-objectives)
5. [Learning Sequence](#5-learning-sequence)
6. [Core Terminology and Mechanism Layers](#6-core-terminology-and-mechanism-layers)
7. [Underlying Execution Model](#7-underlying-execution-model)
8. [Recommended Practice Structure](#8-recommended-practice-structure)
9. [Build, Run, and Debug Methods](#9-build-run-and-debug-methods)
10. [Section-Based Teaching and Practice](#10-section-based-teaching-and-practice)
11. [API, Syntax, Compiler Flag, or Tool Index](#11-api-syntax-compiler-flag-or-tool-index)
12. [Common Error and Diagnostic Table](#12-common-error-and-diagnostic-table)
13. [Final Mini Project](#13-final-mini-project)
14. [Retrieval Practice and Concept Compression](#14-retrieval-practice-and-concept-compression)
15. [Artifact Responsibility and Verification Matrix](#15-artifact-responsibility-and-verification-matrix)
16. [Study Note Conversion Requirements](#16-study-note-conversion-requirements)
17. [Final Assessment Questions](#17-final-assessment-questions)
18. [Final Mental Model](#18-final-mental-model)
19. [Official Documentation Reading List](#19-official-documentation-reading-list)

## Code Artifact Index

| Artifact | Role | Responsibility |
| --- | --- | --- |
| `learning-guide.md` | Chapter guide | Explains statements, branch control, loop control, basic stream output, basic stream input, stream failure states, and debugger practice. |
| `CMakeLists.txt` | Chapter entry point | Connects Chapter 5 labs to the repository-level `chapters` CMake tree. |
| `labs/CMakeLists.txt` | Lab entry point | Connects the Chapter 5 lab directory to the Chapter 5 CMake tree. |
| `labs/control-flow-io-inspector/CMakeLists.txt` | Lab target definition | Defines `chapter05_control_flow_io_inspector`, its include path, compile features, compiler warnings, and runnable CTest entry. |
| `labs/control-flow-io-inspector/include/chapter05/control_flow_report.hpp` | Public lab interface | Declares the report object and two stream-based functions used by the executable. |
| `labs/control-flow-io-inspector/src/control_flow_report.cpp` | Mechanism implementation | Demonstrates `if`, `switch`, `while`, `do-while`, `for`, `continue`, `break`, `std::ostream`, `std::istream`, and failed extraction. |
| `labs/control-flow-io-inspector/src/main.cpp` | Executable entry point | Supplies deterministic sample input through `std::istringstream` and prints the report through `std::cout`. |

## 1. Chapter Scope and Technical Boundaries

This chapter teaches how a C++ program moves from one statement to the next. It focuses on ordinary statements, compound statements, selection statements, iteration statements, jump statements, and beginner-level stream I/O.

In scope:

- Expression statements.
- Compound statements and block scope.
- `if`, `else if`, and `else`.
- `switch`, `case`, `default`, and `break`.
- `while`, `do-while`, and `for`.
- `break` and `continue`.
- Basic `std::cout` output.
- Basic `std::cin`-style extraction through `std::istream`.
- Stream success and failure checks.
- Deterministic input testing with `std::istringstream`.
- CLion debugger inspection of branches and loops.

Out of scope:

- Arrays, `std::vector`, iterators, ranges, and algorithms.
- Functions as a deep topic beyond the provided lab interface.
- Exceptions, templates, inheritance, virtual dispatch, concurrency, dynamic allocation, smart pointers, and custom stream types.
- File I/O.
- Locale-sensitive formatting.
- Production command-line parsing.

The lab uses a small report object because the chapter needs observable output without introducing a larger application architecture.

## 2. Why This Chapter Matters

Earlier chapters explained objects, fundamental types, initialization, expressions, operators, conversions, and value categories. Those concepts describe individual computations. This chapter explains how computations are sequenced, repeated, skipped, stopped, and made observable through streams.

Control flow is where many beginner bugs first become visible:

- A condition is true when the learner expected false.
- An `else` attaches to the wrong `if`.
- A `switch` case falls through because `break` is missing.
- A loop never runs, runs once too often, or never stops.
- `continue` skips an update or a print statement.
- `std::cin` enters a failure state and later reads silently fail.

The target program is intentionally small enough to step through in a debugger. The goal is not to memorize every grammar form. The goal is to connect source code, compiler structure, runtime path, and observable output.

## 3. Prerequisite Contract

Before starting this chapter, you should be able to explain:

- What an object is.
- Why initialization creates an object with a starting value.
- The difference between declaration, definition, assignment, and expression evaluation.
- Why `bool` controls conditional execution.
- Why integer and character objects hold values directly.
- Why output requires observable side effects.
- How to build and run a CMake target in CLion.

If those topics feel unstable, review Chapters 1 through 4 before treating this chapter as assessment material.

## 4. Learning Objectives

After completing this chapter, you should be able to:

1. Distinguish a statement from an expression.
2. Explain why a block creates a local scope.
3. Predict which `if` or `else` path executes.
4. Explain how `switch` selects a labeled path.
5. Use `break` intentionally in `switch` and loops.
6. Use `continue` intentionally inside loops.
7. Predict how many times `while`, `do-while`, and `for` bodies execute.
8. Use `std::cout` for simple formatted output.
9. Use `std::istream` extraction for simple deterministic input.
10. Detect a failed extraction through stream state.
11. Use `std::istringstream` to test input logic without typing in the console.
12. Step through branch and loop execution in CLion.

## 5. Learning Sequence

Use this order:

1. Read the chapter scope.
2. Build and run the lab once.
3. Read Sections 10.1 through 10.6 for statements and branch control.
4. Step through the branch logic in the debugger.
5. Read Sections 10.7 through 10.10 for loop control.
6. Step through the loop logic in the debugger.
7. Read Sections 10.11 through 10.14 for basic I/O and failure states.
8. Change the deterministic input string locally, run again, and predict the output before looking.
9. Answer the assessment questions without reading the answers first.

Do not skip the debugger steps. This chapter is about control movement, and the debugger makes that movement visible.

## 6. Core Terminology and Mechanism Layers

| Term | Working meaning in this chapter |
| --- | --- |
| Statement | A complete instruction in the program grammar. |
| Expression statement | An expression followed by `;`, usually used for its side effect. |
| Compound statement | A block enclosed in `{}` containing zero or more statements. |
| Selection statement | A statement that chooses a path, such as `if` or `switch`. |
| Iteration statement | A loop, such as `while`, `do-while`, or `for`. |
| Jump statement | A statement that changes normal control flow, such as `break`, `continue`, or `return`. |
| Condition | An expression or declaration used to decide whether a path is taken. |
| Stream extraction | Input operation using `operator>>`. |
| Stream insertion | Output operation using `operator<<`. |
| Failure state | A stream state that records that an input operation failed. |

Mechanism layers:

1. Source layer: You write statements and expressions.
2. Compile layer: The compiler checks grammar, names, types, and conversions.
3. Link layer: The linker connects object code and library code.
4. Runtime layer: Control enters a statement, evaluates conditions, runs selected blocks, and performs stream side effects.
5. Observation layer: Output text, debugger stepping, and stream state make behavior visible.

## 7. Underlying Execution Model

A beginner-friendly execution model:

1. Program execution starts at `main`.
2. Each statement completes before the next ordinary statement begins.
3. A selection statement evaluates a condition and chooses a path.
4. A loop statement repeatedly evaluates a condition and executes its body while the loop rule allows it.
5. `break` exits the nearest enclosing loop or `switch`.
6. `continue` skips the rest of the current loop body and proceeds to the loop's next iteration step.
7. Stream insertion sends formatted data to an output stream.
8. Stream extraction tries to read formatted data from an input stream and can fail.
9. A stream can be checked in a condition because its state is convertible to a truth value.

This model is deliberately local. It explains the code in this chapter without requiring assembly, operating-system buffering internals, or custom stream classes.

## 8. Recommended Practice Structure

Use three passes:

| Pass | Action | Purpose |
| --- | --- | --- |
| Prediction pass | Read the code and write the expected output. | Forces you to reason from source code. |
| Debugger pass | Step through branch and loop lines in CLion. | Connects source lines to runtime control movement. |
| Variation pass | Change the deterministic input string temporarily. | Shows how different input values change paths. |

Suggested temporary inputs:

Text input:

```txt
95 1 A
```

Text input:

```txt
71 5 C
```

Text input:

```txt
not-a-number 3 B
```

After experimenting, return the source to the committed learning state before creating any later commit.

## 9. Build, Run, and Debug Methods

Build from the repository root.

Command:

```powershell
cmake --preset clion-msvc-debug
```

Command:

```powershell
cmake --build --preset clion-msvc-debug
```

Command:

```powershell
ctest --preset clion-msvc-debug --output-on-failure
```

Run the target directly from CLion by selecting:

Text:

```txt
chapter05_control_flow_io_inspector
```

Expected output for the default deterministic input:

Output:

```txt
Chapter 5 control-flow and I/O report
Input succeeded: true
Input score: 82
Input attempts: 3
Input grade code: B
if classification: strong
switch classification: grade B
while iterations: 3
do-while iterations: 1
for sum: 10
continue skipped count: 2
break stopped at: 5
Failure detected: true
Output note: std::cout receives formatted fields from the report object.
Input note: std::istringstream supplies deterministic input through the same extraction interface as std::cin.
Failure note: The failed extraction sets the stream failure state and makes the checked expression false.
```

Recommended debugger breakpoints:

- `main.cpp`: the line that constructs `sampleInput`.
- `main.cpp`: the line that calls `buildControlFlowReport`.
- `control_flow_report.cpp`: the line that reads `score`, `attempts`, and `gradeCode`.
- `control_flow_report.cpp`: the first line of `classifyScoreWithIf`.
- `control_flow_report.cpp`: the `switch` statement.
- `control_flow_report.cpp`: each loop header.
- `control_flow_report.cpp`: each `continue` and `break` statement.
- `control_flow_report.cpp`: the first output statement in `printControlFlowReport`.

Debugger actions:

1. Use Step Into when entering `buildControlFlowReport`.
2. Use Step Over inside simple expressions after you understand them.
3. Watch `score`, `attempts`, `gradeCode`, `whileCounter`, `number`, `value`, and `breakStoppedAt`.
4. Observe that the failed `std::istringstream` extraction does not throw an exception in this lab; it changes stream state.

## 10. Section-Based Teaching and Practice

### 10.1 Statements versus expressions

#### Concrete conclusion

An expression computes a value or performs an operation; a statement is a complete instruction in the program's control flow.

#### Problem solved

This distinction explains why `score + 1` by itself is not a useful program step unless the result is used or the expression has a side effect.

#### Technical significance

The compiler parses statements as control-flow units. Expressions live inside many statements, including expression statements, conditions, declarations, and return statements.

#### Boundary classification

This is language syntax and semantic analysis. It is not a CMake, linker, or operating-system feature.

#### Mechanism trace

1. The parser recognizes a statement form.
2. The semantic analyzer checks the expressions inside the statement.
3. Runtime control reaches the statement.
4. The statement's rule determines the next executed statement.

#### Example code

C++:

```cpp
int score{82};
score + 1;
score = score + 1;
```

#### Line-by-line explanation

- `int score{82};` declares and initializes an object.
- `score + 1;` is an expression statement, but its result is discarded.
- `score = score + 1;` modifies `score`, so the statement has an observable local effect.

#### Compile-time process

The compiler accepts all three lines because they are syntactically valid statements. It may warn that the unused arithmetic expression has no useful effect.

#### Link process when relevant

No external symbol is required for this local arithmetic example.

#### Runtime process

The object is initialized, the unused arithmetic result is produced and discarded, and the assignment stores a new value in `score`.

#### Object lifetime and ownership

`score` is an automatic local object. It is owned by its block and destroyed when that block ends.

#### Copying, moving, allocation, and destruction

No dynamic allocation occurs. The integer value is stored directly in the local object.

#### Why the result occurs

The second line does not store or output the computed value. C++ does not automatically remember an expression result.

#### Contrasting case

C++:

```cpp
std::cout << score + 1 << '\n';
```

This expression statement is useful because stream insertion has an output side effect.

#### Common mistake, violated rule, and correction

Mistake: writing a calculation as a statement and expecting the original object to change.

Correction: assign the result or pass it to an output operation.

#### Relationship to real project work

Real code is a sequence of statements, but expressions are the computations embedded inside that sequence.

#### Final local mental model

Expression answers "what value or operation?" Statement answers "what program step?"

### 10.2 Expression statements and observable side effects

#### Concrete conclusion

An expression statement is mainly useful when evaluating the expression changes something observable.

#### Problem solved

This explains why assignments, increments, function calls, and stream insertions are common expression statements.

#### Technical significance

The trailing semicolon turns an expression into a statement, but it does not guarantee useful behavior.

#### Boundary classification

This is core language behavior plus library behavior when the expression calls a library operation.

#### Mechanism trace

1. The expression is evaluated.
2. Any side effect happens.
3. The expression result is discarded.
4. Control moves to the next statement.

#### Example code

C++:

```cpp
int attempts{0};
++attempts;
std::cout << attempts << '\n';
```

#### Line-by-line explanation

- `attempts` starts at zero.
- `++attempts;` modifies the object.
- The output statement inserts the current value into `std::cout`.

#### Compile-time process

The compiler checks that `attempts` is modifiable and that the stream insertion overload can accept the value.

#### Link process when relevant

The final program links the standard library stream facilities supplied by the configured toolchain.

#### Runtime process

The increment changes `attempts`, and the insertion sends text to the output stream.

#### Object lifetime and ownership

`attempts` lives until the enclosing block exits. `std::cout` is a standard output stream object with static storage duration.

#### Copying, moving, allocation, and destruction

No user-visible dynamic allocation is required for the integer. The stream library manages its own internal resources.

#### Why the result occurs

The expression has a side effect: it modifies an object or interacts with a stream.

#### Contrasting case

C++:

```cpp
attempts + 1;
```

This computes a value and discards it, so `attempts` does not change.

#### Common mistake, violated rule, and correction

Mistake: confusing `attempts + 1;` with `++attempts;`.

Correction: use an assignment or increment when the object must change.

#### Relationship to real project work

Side-effect statements are common at boundaries: logging, counters, input, output, and state updates.

#### Final local mental model

If an expression statement does not store, output, call, or modify anything, question why it exists.

### 10.3 Compound statements, block scope, and local lifetimes

#### Concrete conclusion

A compound statement groups statements in `{}` and creates a scope for local declarations inside the block.

#### Problem solved

This explains why a variable declared inside an `if` body or loop body is not available after that body ends.

#### Technical significance

Block scope protects names from leaking into unrelated parts of the function and helps the compiler determine lifetimes.

#### Boundary classification

This is core C++ scope and lifetime behavior.

#### Mechanism trace

1. Runtime control enters the block.
2. Local objects are created when their declarations execute.
3. Statements inside the block execute in order.
4. Local objects are destroyed when control leaves the block.

#### Example code

C++:

```cpp
if (true) {
    int localScore{82};
    std::cout << localScore << '\n';
}
```

#### Line-by-line explanation

- The condition is true.
- The block begins.
- `localScore` is declared inside the block.
- The object is available only until the closing brace.

#### Compile-time process

The compiler records the name `localScore` in the block scope. A later use outside the block would be rejected.

#### Link process when relevant

The stream insertion still depends on standard library stream support, but the scope rule itself has no link step.

#### Runtime process

The object is initialized, printed, and then destroyed when the block exits.

#### Object lifetime and ownership

The block owns the lifetime of the automatic local object.

#### Copying, moving, allocation, and destruction

No copying, moving, or dynamic allocation is required for this integer object.

#### Why the result occurs

The name is introduced in the nearest enclosing block, so it is not visible outside that block.

#### Contrasting case

C++:

```cpp
int localScore{82};
if (true) {
    std::cout << localScore << '\n';
}
```

Here the name belongs to the outer block and remains usable after the `if` body.

#### Common mistake, violated rule, and correction

Mistake: declaring a variable inside a block and trying to use it later outside that block.

Correction: declare the variable in the smallest enclosing scope that needs it.

#### Relationship to real project work

Block scope reduces accidental name reuse and helps keep temporary values close to the logic that needs them.

#### Final local mental model

Braces are not just visual grouping. They define a local name boundary.

### 10.4 if / else and condition evaluation

#### Concrete conclusion

An `if` statement evaluates a condition and executes one selected path.

#### Problem solved

This explains how a program chooses between classifications such as `excellent`, `strong`, `developing`, and `needs practice`.

#### Technical significance

The condition must be usable as a boolean decision. The selected branch is the only branch body that executes.

#### Boundary classification

This is core selection-statement behavior.

#### Mechanism trace

1. Runtime control reaches the `if`.
2. The condition is evaluated.
3. If the condition is true, the `if` body executes.
4. Otherwise, control checks the next `else if` or enters the `else` body.
5. After one selected body completes, control continues after the full chain.

#### Example code

C++:

```cpp
if (score >= 90) {
    result = "excellent";
} else if (score >= 80) {
    result = "strong";
} else {
    result = "needs practice";
}
```

#### Line-by-line explanation

- The first condition checks the highest range first.
- The `else if` runs only when the first condition was false.
- The final `else` catches the remaining cases.

#### Compile-time process

The compiler checks that `score >= 90` and `score >= 80` produce values usable as conditions.

#### Link process when relevant

No special link behavior is caused by `if`.

#### Runtime process

For `score == 82`, the first condition is false, the second condition is true, and `result` becomes `strong`.

#### Object lifetime and ownership

Objects declared before the chain remain alive after it. Objects declared inside a branch live only inside that branch.

#### Copying, moving, allocation, and destruction

Assigning a string literal to a `std::string` may update managed string storage. That is library behavior, not branch behavior.

#### Why the result occurs

The conditions are checked in source order, and only the first matching branch is selected.

#### Contrasting case

C++:

```cpp
if (score >= 80) {
    result = "strong";
} else if (score >= 90) {
    result = "excellent";
}
```

The `score >= 90` branch is unreachable because every value at least 90 is also at least 80.

#### Common mistake, violated rule, and correction

Mistake: placing broad conditions before narrow conditions.

Correction: order range checks from most specific to least specific when using an `else if` chain.

#### Relationship to real project work

Branch ordering appears in validation, command handling, configuration selection, and error handling.

#### Final local mental model

An `if` chain is a top-to-bottom decision ladder.

### 10.5 else binding and why braces are learning tools

#### Concrete conclusion

An `else` binds to the nearest unmatched `if`, and braces make the intended grouping explicit.

#### Problem solved

This explains confusing beginner bugs where indentation suggests one branch relationship but the grammar chooses another.

#### Technical significance

C++ uses grammar, not indentation, to determine which statement an `else` belongs to.

#### Boundary classification

This is core language parsing behavior.

#### Mechanism trace

1. The parser sees nested `if` statements.
2. It pairs each `else` with the nearest unmatched `if`.
3. Runtime follows the parsed structure.
4. Indentation does not change the parsed structure.

#### Example code

C++:

```cpp
if (inputSucceeded) {
    if (score >= 80) {
        result = "usable";
    } else {
        result = "too low";
    }
}
```

#### Line-by-line explanation

- The outer branch checks whether input succeeded.
- The inner branch checks the score.
- Braces show that the `else` belongs to the inner `if`.

#### Compile-time process

The compiler parses the nested statement structure and checks each condition.

#### Link process when relevant

No special link behavior is caused by `else`.

#### Runtime process

The inner score decision is evaluated only when `inputSucceeded` is true.

#### Object lifetime and ownership

Objects declared inside either body remain local to that body.

#### Copying, moving, allocation, and destruction

Any string assignment is separate from the branch-binding rule.

#### Why the result occurs

The grammar attaches `else` to the closest eligible `if`.

#### Contrasting case

C++:

```cpp
if (inputSucceeded)
    if (score >= 80)
        result = "usable";
else
    result = "too low";
```

This is visually misleading. The `else` still belongs to the inner `if`.

#### Common mistake, violated rule, and correction

Mistake: trusting indentation instead of braces.

Correction: use braces for beginner and project code unless a local convention clearly allows a single unbraced statement.

#### Relationship to real project work

Braces make code review easier because reviewers do not have to reconstruct hidden grammar from indentation.

#### Final local mental model

Braces turn your intended branch shape into visible source structure.

### 10.6 switch, case, default, break, and fallthrough awareness

#### Concrete conclusion

A `switch` selects a labeled path based on one controlling expression, and `break` is commonly used to leave the `switch` after a case is handled.

#### Problem solved

This explains how a compact fixed-choice classifier can replace a longer chain of equality checks.

#### Technical significance

`switch` is best for discrete choices. It is not a range-checking tool.

#### Boundary classification

This is core selection-statement behavior. Any output or string assignment inside a case is separate library behavior.

#### Mechanism trace

1. The controlling expression is evaluated.
2. Control transfers to the matching `case` label, or to `default` if no case matches and a default label exists.
3. Statements execute from that label forward.
4. `break` exits the nearest enclosing `switch`.

#### Example code

C++:

```cpp
switch (gradeCode) {
case 'A':
    result = "grade A";
    break;
case 'B':
    result = "grade B";
    break;
default:
    result = "unlisted grade";
    break;
}
```

#### Line-by-line explanation

- `gradeCode` is the controlling expression.
- Each `case` label names one value.
- `default` handles values that did not match a listed case.
- `break` prevents execution from continuing into later labels.

#### Compile-time process

The compiler checks that the controlling expression is valid for `switch` and that case labels are compatible constant expressions.

#### Link process when relevant

No special link behavior is caused by `switch`.

#### Runtime process

For `gradeCode == 'B'`, control jumps to `case 'B'`, assigns `grade B`, and exits through `break`.

#### Object lifetime and ownership

Objects declared inside braces within a case block follow ordinary block lifetime rules.

#### Copying, moving, allocation, and destruction

String assignment may update string-managed storage. The `switch` statement itself does not allocate memory.

#### Why the result occurs

`switch` labels mark entry points. Without `break`, execution can continue into following statements.

#### Contrasting case

C++:

```cpp
switch (gradeCode) {
case 'A':
    result = "grade A";
case 'B':
    result = "grade B";
}
```

If `gradeCode` is `'A'`, the second assignment can also run because there is no `break`.

#### Common mistake, violated rule, and correction

Mistake: forgetting `break` when fallthrough is not intended.

Correction: use `break` after each handled case unless intentional fallthrough is clearly documented by the local coding rule.

#### Relationship to real project work

`switch` is common in command handling, menu handling, simple state machines, and enum-based decisions.

#### Final local mental model

`case` selects where execution enters; `break` decides where that selected path exits.

### 10.7 while loops and condition-controlled repetition

#### Concrete conclusion

A `while` loop checks its condition before each iteration and may execute zero times.

#### Problem solved

This explains why a loop with a false starting condition does not run its body at all.

#### Technical significance

`while` is appropriate when repetition depends on a condition that is naturally checked before each body execution.

#### Boundary classification

This is core iteration-statement behavior.

#### Mechanism trace

1. Runtime control reaches the loop.
2. The condition is evaluated.
3. If the condition is true, the body executes.
4. Control returns to the condition.
5. If the condition is false, control exits the loop.

#### Example code

C++:

```cpp
int counter{0};
while (counter < attempts) {
    ++counter;
}
```

#### Line-by-line explanation

- `counter` starts at zero.
- The condition compares the current counter with `attempts`.
- The body increments `counter`.
- The loop stops when `counter < attempts` becomes false.

#### Compile-time process

The compiler checks that the condition is usable as a boolean decision and that `counter` is modifiable.

#### Link process when relevant

No special link behavior is caused by `while`.

#### Runtime process

For `attempts == 3`, the body runs three times and then exits.

#### Object lifetime and ownership

`counter` lives in the enclosing block. A variable declared inside the body would be created and destroyed on each iteration.

#### Copying, moving, allocation, and destruction

The integer increment modifies an existing object directly.

#### Why the result occurs

The loop condition is tested before the body, so each iteration must satisfy the condition first.

#### Contrasting case

C++:

```cpp
int counter{3};
while (counter < 3) {
    ++counter;
}
```

The body does not run because the initial condition is already false.

#### Common mistake, violated rule, and correction

Mistake: forgetting to update the state used by the loop condition.

Correction: make the progress update visible in the loop body and inspect it in the debugger.

#### Relationship to real project work

`while` is common when reading until input fails, polling a condition, or consuming data until a boundary is reached.

#### Final local mental model

`while` means "check first, then maybe repeat."

### 10.8 do-while loops as awareness material

#### Concrete conclusion

A `do-while` loop executes its body first and checks the condition afterward, so it runs at least once.

#### Problem solved

This explains why menu prompts and retry prompts sometimes use `do-while`.

#### Technical significance

`do-while` is useful when one execution is required before a condition can be meaningfully checked.

#### Boundary classification

This is core iteration-statement behavior.

#### Mechanism trace

1. Runtime control enters the body.
2. The body executes.
3. The condition is evaluated.
4. If the condition is true, control repeats the body.
5. If the condition is false, control exits the loop.

#### Example code

C++:

```cpp
int runs{0};
do {
    ++runs;
} while (runs < 1);
```

#### Line-by-line explanation

- `runs` starts at zero.
- The body increments `runs` before any condition check.
- The condition becomes false after the first body execution.

#### Compile-time process

The compiler checks the loop body and checks that the trailing condition is usable as a boolean decision.

#### Link process when relevant

No special link behavior is caused by `do-while`.

#### Runtime process

The body runs once even though the condition is false after the increment.

#### Object lifetime and ownership

`runs` lives in the enclosing block. Objects declared inside the loop body are local to each body execution.

#### Copying, moving, allocation, and destruction

The integer increment modifies a local object directly.

#### Why the result occurs

The condition is located after the body in the loop's execution rule.

#### Contrasting case

C++:

```cpp
int runs{0};
while (runs < 0) {
    ++runs;
}
```

This `while` loop runs zero times because it checks before entering the body.

#### Common mistake, violated rule, and correction

Mistake: using `do-while` when zero executions are valid and expected.

Correction: use `while` when the program should check before entering the body.

#### Relationship to real project work

`do-while` is less common than `while` or `for`, but recognizing it prevents surprise when reading older code or input-prompt loops.

#### Final local mental model

`do-while` means "do once, then ask whether to repeat."

### 10.9 for loops and loop-control variables

#### Concrete conclusion

A `for` loop keeps initialization, condition, and iteration expression close together.

#### Problem solved

This explains why counted loops often use `for`: the loop's control mechanics are visible in one header.

#### Technical significance

The loop-control variable can be scoped to the loop, reducing accidental use after the loop ends.

#### Boundary classification

This is core iteration-statement behavior.

#### Mechanism trace

1. The initialization statement runs once.
2. The condition is checked.
3. If true, the body runs.
4. The iteration expression runs.
5. Control returns to the condition.

#### Example code

C++:

```cpp
int sum{0};
for (int number{1}; number <= 4; ++number) {
    sum += number;
}
```

#### Line-by-line explanation

- `sum` starts at zero.
- `number` starts at one and belongs to the loop header scope.
- The body adds each number to `sum`.
- `++number` advances the loop after each body execution.

#### Compile-time process

The compiler checks the declaration, condition, update expression, and body.

#### Link process when relevant

No special link behavior is caused by `for`.

#### Runtime process

The loop adds `1 + 2 + 3 + 4`, so `sum` becomes `10`.

#### Object lifetime and ownership

`number` lives only for the loop statement. `sum` lives in the enclosing block.

#### Copying, moving, allocation, and destruction

The loop modifies integer objects directly without dynamic allocation.

#### Why the result occurs

The iteration expression runs after the body, so each value is used before it is incremented.

#### Contrasting case

C++:

```cpp
for (int number{1}; number < 4; ++number) {
    sum += number;
}
```

This adds only `1 + 2 + 3` because the condition excludes `4`.

#### Common mistake, violated rule, and correction

Mistake: choosing `<` when the intended final value requires `<=`, or choosing `<=` when the intended count requires `<`.

Correction: state the intended values before writing the loop condition.

#### Relationship to real project work

Counted loops appear in validation code, reporting code, and small fixed-size computations even before containers are introduced.

#### Final local mental model

`for` means "set up, check, run, update, repeat."

### 10.10 break and continue

#### Concrete conclusion

`break` exits the nearest loop or `switch`; `continue` skips the rest of the current loop body and starts the next iteration step.

#### Problem solved

This explains how a loop can skip selected values or stop early without changing the loop condition directly.

#### Technical significance

These jump statements are powerful, but they should make control flow clearer rather than harder to follow.

#### Boundary classification

This is core jump-statement behavior.

#### Mechanism trace

1. Runtime control reaches a jump statement.
2. `continue` moves control to the loop's continuation point.
3. `break` exits the nearest enclosing loop or `switch`.
4. Statements skipped by the jump do not execute.

#### Example code

C++:

```cpp
for (int value{1}; value <= 6; ++value) {
    if (value == 2 || value == 4) {
        continue;
    }

    if (value > attempts) {
        break;
    }
}
```

#### Line-by-line explanation

- The loop considers values from one through six.
- Values two and four skip the remaining body.
- Values greater than `attempts` stop the loop.
- Other values complete the body normally.

#### Compile-time process

The compiler verifies that `continue` appears inside a loop and that `break` appears inside a loop or `switch`.

#### Link process when relevant

No special link behavior is caused by `break` or `continue`.

#### Runtime process

For `attempts == 3`, value two is skipped, value four is skipped, and value five stops the loop.

#### Object lifetime and ownership

Jumping out of a block destroys automatic local objects whose lifetime ends at that exit point.

#### Copying, moving, allocation, and destruction

No dynamic allocation is required. Ordinary local object cleanup still follows scope rules.

#### Why the result occurs

`continue` changes the path inside the current iteration. `break` changes the path out of the enclosing statement.

#### Contrasting case

C++:

```cpp
for (int value{1}; value <= 6; ++value) {
    if (value > attempts) {
        break;
    }

    if (value == 2 || value == 4) {
        continue;
    }
}
```

Changing the order changes whether value four is skipped or whether the loop stops before that skip.

#### Common mistake, violated rule, and correction

Mistake: assuming `continue` exits the loop.

Correction: remember that `continue` continues the loop, while `break` breaks out of it.

#### Relationship to real project work

Early loop exits and skipped records are common in validation, filtering, and search logic.

#### Final local mental model

`continue` says "next iteration"; `break` says "leave this loop or switch."

### 10.11 Basic std::cout output

#### Concrete conclusion

`std::cout` is the standard output stream, and `operator<<` inserts formatted values into it.

#### Problem solved

This explains how a program makes internal values visible to the terminal.

#### Technical significance

Output is an observable side effect. It is often the first way to verify beginner programs before writing automated tests.

#### Boundary classification

This combines standard library stream behavior with ordinary expression-statement behavior.

#### Mechanism trace

1. Runtime evaluates the left operand, usually `std::cout`.
2. Runtime evaluates the right operand.
3. `operator<<` formats and inserts the value.
4. The stream is returned so another insertion can be chained.

#### Example code

C++:

```cpp
std::cout << "Input score: " << score << '\n';
```

#### Line-by-line explanation

- The string literal is inserted first.
- The integer value is inserted next.
- `'\n'` inserts a newline character.

#### Compile-time process

The compiler checks that the included headers declare `std::cout` and the needed insertion operations.

#### Link process when relevant

The executable links against the standard library implementation supplied by the toolchain.

#### Runtime process

The terminal receives text representing the label, the integer value, and a newline.

#### Object lifetime and ownership

`std::cout` is provided by the standard library. The local `score` object remains owned by its block.

#### Copying, moving, allocation, and destruction

Formatting may use library-managed resources, but the integer is not dynamically allocated by user code.

#### Why the result occurs

Insertion operators are overloads that know how to format common types into streams.

#### Contrasting case

C++:

```cpp
std::cout << "Input score: ";
score;
```

The second statement does not print the score because it does not insert the value into the stream.

#### Common mistake, violated rule, and correction

Mistake: using a comma or separate expression and expecting it to output.

Correction: chain every displayed value with `<<`.

#### Relationship to real project work

Simple output is useful for learning, diagnostics, command-line tools, and test-failure explanations.

#### Final local mental model

`std::cout << value` means "format this value into standard output."

### 10.12 Basic std::cin input model

#### Concrete conclusion

`std::cin` is the standard input stream, and formatted extraction with `operator>>` reads text into objects.

#### Problem solved

This explains how a program can receive values from a console or any compatible input stream.

#### Technical significance

The lab accepts `std::istream&` instead of using `std::cin` directly, so the same logic can read from `std::cin` or from a deterministic `std::istringstream`.

#### Boundary classification

This is standard library stream behavior plus object assignment through formatted extraction.

#### Mechanism trace

1. The extraction operator reads characters from the stream.
2. It tries to parse characters according to the target type.
3. On success, it stores the parsed value in the target object.
4. On failure, it sets the stream failure state.

#### Example code

C++:

```cpp
int score{};
int attempts{};
char gradeCode{};
inputStream >> score >> attempts >> gradeCode;
```

#### Line-by-line explanation

- The integer objects start at zero.
- The character object starts with its zero value.
- Extraction reads values from left to right.

#### Compile-time process

The compiler checks that `inputStream` supports extraction and that each target object can receive a value of its requested type.

#### Link process when relevant

The executable links standard stream functionality from the configured C++ runtime library.

#### Runtime process

For input text `82 3 B`, the stream stores `82` in `score`, `3` in `attempts`, and `B` in `gradeCode`.

#### Object lifetime and ownership

The extracted objects are local automatic objects. The input stream is borrowed through a reference and is not owned by the function.

#### Copying, moving, allocation, and destruction

Formatted extraction stores into existing objects. No dynamic allocation is required for the three target objects.

#### Why the result occurs

The extraction operator parses text according to the target type and advances the stream position after each successful read.

#### Contrasting case

C++:

```cpp
inputStream >> gradeCode >> score >> attempts;
```

This reads in a different order and would interpret the same input text differently.

#### Common mistake, violated rule, and correction

Mistake: assuming extraction reads an entire line of input.

Correction: remember that formatted extraction reads the next formatted token for the requested type.

#### Relationship to real project work

Stream extraction appears in small command-line tools, parser exercises, configuration examples, and tests that feed controlled input.

#### Final local mental model

Extraction means "parse the next compatible token into this object."

### 10.13 Stream extraction success and failure

#### Concrete conclusion

A stream records whether formatted extraction succeeded, and the stream can be checked in a condition.

#### Problem solved

This explains why later input operations may fail after one invalid token unless the program handles the stream state.

#### Technical significance

Input is not guaranteed. A correct program checks whether reading worked before trusting the objects.

#### Boundary classification

This is standard library stream-state behavior.

#### Mechanism trace

1. Extraction attempts to parse the next token.
2. If parsing succeeds, the target object receives a value.
3. If parsing fails, the stream records failure.
4. A condition using the stream observes that state.

#### Example code

C++:

```cpp
std::istringstream failingInput{"not-a-number"};
int value{};
const bool failureDetected{!(failingInput >> value)};
```

#### Line-by-line explanation

- The input stream contains text that cannot be parsed as an integer.
- `value` starts at zero.
- Extraction fails.
- The negated condition stores `true` in `failureDetected`.

#### Compile-time process

The compiler checks the stream type, integer target, and boolean initialization.

#### Link process when relevant

The executable links the standard stream library implementation.

#### Runtime process

The stream cannot parse `not-a-number` as an `int`, so failure state is set.

#### Object lifetime and ownership

The `std::istringstream` and `value` objects live inside the current block.

#### Copying, moving, allocation, and destruction

The string stream owns its internal character sequence. The integer object is stored directly.

#### Why the result occurs

Formatted extraction follows the target type. Non-numeric text is not valid input for an `int`.

#### Contrasting case

C++:

```cpp
std::istringstream validInput{"42"};
int value{};
const bool readSucceeded{static_cast<bool>(validInput >> value)};
```

This succeeds because `42` can be parsed as an integer.

#### Common mistake, violated rule, and correction

Mistake: using input values before confirming extraction succeeded.

Correction: read through a condition or store a success boolean before using the parsed values.

#### Relationship to real project work

Input failure handling is the beginning of robust parsing, validation, and user-facing error reporting.

#### Final local mental model

Stream input is a request, not a guarantee.

### 10.14 Deterministic input testing with std::istringstream

#### Concrete conclusion

`std::istringstream` lets a program test input-handling logic with fixed text instead of interactive typing.

#### Problem solved

This explains how the lab can demonstrate input behavior while still being runnable by CTest.

#### Technical significance

Accepting `std::istream&` decouples the logic from `std::cin`. That makes the logic easier to test, debug, and reuse.

#### Boundary classification

This is standard library stream behavior and basic interface design.

#### Mechanism trace

1. `std::istringstream` stores a character sequence.
2. The function receives it through `std::istream&`.
3. Extraction reads from the supplied stream.
4. The same function could also read from `std::cin`.

#### Example code

C++:

```cpp
std::istringstream sampleInput{"82 3 B"};
const ControlFlowReport report{buildControlFlowReport(sampleInput)};
```

#### Line-by-line explanation

- The string stream contains deterministic tokens.
- The report-building function reads through the base input-stream interface.
- The caller receives a report object with the parsed and computed values.

#### Compile-time process

The compiler checks that `std::istringstream` can bind to `std::istream&` because it is an input stream type.

#### Link process when relevant

The executable links the string-stream and iostream support from the standard library.

#### Runtime process

The function reads from memory-backed text instead of waiting for keyboard input.

#### Object lifetime and ownership

`sampleInput` remains owned by the caller. The function borrows it through a non-owning reference.

#### Copying, moving, allocation, and destruction

The string stream owns its stored text. Passing by reference avoids copying the stream.

#### Why the result occurs

The function depends on the input-stream interface, not on a specific global stream object.

#### Contrasting case

C++:

```cpp
std::cin >> score >> attempts >> gradeCode;
```

This directly uses interactive standard input and is less convenient for repeatable automated runs.

#### Common mistake, violated rule, and correction

Mistake: placing all input logic directly in `main` with `std::cin`, making the behavior hard to test.

Correction: move parsing logic behind a function that accepts `std::istream&`.

#### Relationship to real project work

This pattern is a beginner version of dependency injection: pass the input source in, rather than hard-coding it.

#### Final local mental model

Use `std::istringstream` when you want `std::cin`-like behavior with repeatable input text.

### 10.15 Debugger inspection of branch and loop execution

#### Concrete conclusion

The debugger shows control flow as a sequence of selected source lines, not as a static block of text.

#### Problem solved

This explains why stepping is valuable: you can watch which branch executes, how loop variables change, and when jumps occur.

#### Technical significance

Debugger inspection turns invisible control movement into visible evidence.

#### Boundary classification

This is tooling behavior built on debug information emitted by the compiler and consumed by CLion's debugger integration.

#### Mechanism trace

1. CMake configures the target.
2. The compiler emits a debug build.
3. CLion launches the executable under the debugger.
4. Breakpoints pause execution at selected source lines.
5. Step commands move through runtime control flow.

#### Example code

C++:

```cpp
for (int value{1}; value <= 6; ++value) {
    if (value == 2 || value == 4) {
        continue;
    }

    if (value > attempts) {
        break;
    }
}
```

#### Line-by-line explanation

- A breakpoint on the `for` header shows each iteration.
- A watch on `value` shows the current candidate.
- A watch on `attempts` explains why the break condition becomes true.
- Step Over shows when `continue` skips the later `if`.

#### Compile-time process

The debug preset should generate build settings that preserve enough debug information for source-level stepping.

#### Link process when relevant

The debugger runs the linked executable generated by the build system.

#### Runtime process

The program pauses at breakpoints, executes one source step at a time, and exposes current object values.

#### Object lifetime and ownership

Watch windows show objects only while they are in scope and alive.

#### Copying, moving, allocation, and destruction

This lab uses direct local objects. The debugger therefore shows simple value changes instead of complex ownership transfers.

#### Why the result occurs

Debuggers use compiler-generated mapping information to relate executable instructions back to source lines.

#### Contrasting case

Text:

```txt
Reading output after the run shows the final result, but it does not show which path produced that result.
```

#### Common mistake, violated rule, and correction

Mistake: using the debugger only after code is broken.

Correction: use the debugger as a learning microscope before the behavior is surprising.

#### Relationship to real project work

Professional debugging often starts by proving which path actually executed, not by guessing from the final output.

#### Final local mental model

The debugger turns control flow from a prediction into an observed path.

## 11. API, Syntax, Compiler Flag, or Tool Index

| Item | Category | Why it appears |
| --- | --- | --- |
| `if` | Selection statement | Chooses a branch from a boolean decision. |
| `else if` | Selection-chain pattern | Checks another condition only if the previous condition was false. |
| `else` | Selection fallback | Handles the remaining branch. |
| `switch` | Selection statement | Chooses among discrete labeled cases. |
| `case` | Switch label | Marks a possible entry point in a switch body. |
| `default` | Switch fallback label | Handles unmatched switch values. |
| `while` | Iteration statement | Repeats after checking the condition first. |
| `do-while` | Iteration statement | Runs once before checking whether to repeat. |
| `for` | Iteration statement | Combines setup, condition, and update in one header. |
| `break` | Jump statement | Exits the nearest enclosing loop or switch. |
| `continue` | Jump statement | Skips to the next loop iteration step. |
| `std::cout` | Standard output stream | Prints report fields. |
| `std::istream` | Standard input-stream interface | Lets the report builder read from any compatible input stream. |
| `std::istringstream` | String-backed input stream | Supplies deterministic lab input. |
| `operator<<` | Stream insertion | Formats values into output streams. |
| `operator>>` | Stream extraction | Parses formatted values from input streams. |
| `std::boolalpha` | I/O manipulator | Prints `true` and `false` instead of `1` and `0`. |
| `cxx_std_20` | CMake compile feature | Requests C++20 support for the lab target. |
| `/W4` | MSVC warning level | Enables a stronger warning set for learning builds. |
| `/permissive-` | MSVC conformance option | Requests stricter standards conformance. |
| `/Zc:__cplusplus` | MSVC conformance option | Reports the `__cplusplus` macro according to the selected language mode. |
| `/EHsc` | MSVC exception-handling option | Uses standard C++ exception-handling assumptions. |

## 12. Common Error and Diagnostic Table

| Symptom | Likely cause | Correction |
| --- | --- | --- |
| `else` seems to run for the wrong `if` | Missing braces around nested branches | Add braces and inspect the branch structure. |
| `switch` handles more than one case | Missing `break` after a handled case | Add `break` unless fallthrough is intentional and documented. |
| Loop never stops | The loop condition state is not updated | Identify the variable that should change and update it in the loop. |
| Loop runs zero times | A `while` condition is false before the first iteration | Use the debugger to inspect the initial condition; use `do-while` only when one execution is required. |
| Expected output line is missing | `continue` skipped the output statement | Move the output before `continue` or change the condition. |
| Input values remain unchanged | Stream extraction failed | Check the stream state before using parsed values. |
| CTest appears to wait for keyboard input | The executable reads directly from `std::cin` | Use deterministic input such as `std::istringstream` for the lab target. |
| CLion cannot find the target | Chapter directory is not connected through CMake | Confirm that `chapters/CMakeLists.txt` adds the Chapter 5 subdirectory. |

## 13. Final Mini Project

The mini project is `chapter05_control_flow_io_inspector`.

Behavior:

1. Create deterministic input with `std::istringstream`.
2. Extract a score, attempt count, and grade code.
3. Classify the score with `if`.
4. Classify the grade code with `switch`.
5. Count loop iterations with `while`.
6. Demonstrate guaranteed one-time loop execution with `do-while`.
7. Compute a small sum with `for`.
8. Demonstrate `continue` and `break`.
9. Demonstrate stream failure with invalid integer input.
10. Print a report through `std::cout`.

Target name:

Text:

```txt
chapter05_control_flow_io_inspector
```

Test name:

Text:

```txt
chapter05_control_flow_io_inspector_runs
```

Important design choice:

The lab does not put direct `std::cin` reads inside `main`. Instead, `main` provides deterministic input through `std::istringstream`, and the report builder accepts `std::istream&`. This preserves the same extraction mechanism while making the target repeatable in builds and tests.

## 14. Retrieval Practice and Concept Compression

Answer these without looking first:

1. What is the difference between an expression and a statement?
2. Why can `score + 1;` compile but still be useless?
3. What does a block do besides grouping lines visually?
4. Why should narrow `if` conditions usually appear before broad ones in an `else if` chain?
5. What does `break` do in a `switch`?
6. What is the difference between `while` and `do-while`?
7. In a `for` loop, when does the iteration expression run?
8. What does `continue` skip?
9. Why is `std::istringstream` useful for a lab?
10. Why should input success be checked before parsed values are trusted?

Compressed answers:

1. Expression computes; statement controls a program step.
2. The computed result is discarded.
3. A block creates scope and lifetime boundaries.
4. The first true branch wins.
5. It exits the nearest enclosing `switch`.
6. `while` checks before the body; `do-while` checks after the body.
7. After each body execution and before the next condition check.
8. The rest of the current loop body.
9. It gives repeatable stream input without typing.
10. Extraction can fail and set stream failure state.

## 15. Artifact Responsibility and Verification Matrix

| Artifact | Must prove | Verification method |
| --- | --- | --- |
| `chapters/CMakeLists.txt` | Chapter 5 is connected to the root-managed chapter tree. | Inspect for `add_subdirectory(05-statements-control-flow-basic-io)`. |
| `chapters/05-statements-control-flow-basic-io/CMakeLists.txt` | Chapter-level CMake delegates to labs. | Inspect for `add_subdirectory(labs)`. |
| `chapters/05-statements-control-flow-basic-io/labs/CMakeLists.txt` | Lab-level CMake delegates to the concrete lab. | Inspect for `add_subdirectory(control-flow-io-inspector)`. |
| `labs/control-flow-io-inspector/CMakeLists.txt` | Target and test are defined. | Inspect for `add_executable` and `add_test`. |
| `control_flow_report.hpp` | Public declarations are available to `main.cpp`. | Inspect include path and declarations. |
| `control_flow_report.cpp` | Control-flow and stream mechanisms are implemented. | Build target and inspect output. |
| `main.cpp` | The executable supplies deterministic input and prints the report. | Run the target or CTest. |
| `learning-guide.md` | Chapter identity, code-block labels, explanations, and artifact responsibilities are consistent. | Read the guide and search for forbidden presentation wrappers. |

Validation commands:

Command:

```powershell
cmake --preset clion-msvc-debug
```

Command:

```powershell
cmake --build --preset clion-msvc-debug
```

Command:

```powershell
ctest --preset clion-msvc-debug --output-on-failure
```

Command:

```powershell
git diff --check
```

## 16. Study Note Conversion Requirements

When converting this guide into personal notes:

- Preserve the exact chapter title.
- Preserve the target name and test name.
- Keep `if`, `switch`, loops, stream input, stream output, and stream failure as separate concepts.
- Keep deterministic input with `std::istringstream` separate from interactive input with `std::cin`.
- Include one prediction table for the default input `82 3 B`.
- Include one debugger checklist for branch and loop stepping.
- Do not merge this chapter into a standalone cheatsheet unless the task explicitly asks for a cheatsheet.

Recommended personal note layout:

Text:

```txt
1. One-sentence mental model
2. Statement categories
3. Branch rules
4. Loop rules
5. Jump-statement rules
6. Stream input/output rules
7. Failure-state rule
8. Debugger checklist
9. Common mistakes
10. Lab output prediction
```

## 17. Final Assessment Questions

1. Why does a `while` loop sometimes execute zero times?
2. Why does a `do-while` loop execute at least once?
3. What happens when a `switch` case does not end with `break`?
4. What does `continue` do in a `for` loop?
5. Why is `std::istream&` more flexible than reading directly from `std::cin` inside the report builder?
6. Why can stream extraction fail without throwing an exception in this lab?
7. Which lab line proves that failed input is detected?
8. Which lab line proves that deterministic input is being used?
9. Why does the default lab output report `for sum: 10`?
10. Why should CLion show `chapter05_control_flow_io_inspector` when opening the repository root?

Expected answer themes:

- Conditions decide whether loops and branches execute.
- `break` exits; `continue` skips to the next iteration step.
- Stream extraction must be checked.
- `std::istringstream` supplies repeatable input.
- The CMake subdirectory chain connects the target to the root project.

## 18. Final Mental Model

A C++ function body is not just a list of text. It is a controlled path of statements.

- Declarations introduce objects.
- Expression statements perform computations or side effects.
- Blocks create local scope.
- `if` chooses a path by condition.
- `switch` jumps to a matching label for discrete values.
- `while` checks before repeating.
- `do-while` repeats after running once.
- `for` packages setup, condition, and update.
- `break` exits.
- `continue` skips to the next iteration step.
- `std::cout` exposes values through output.
- `std::istream` extraction requests values from input.
- Stream state tells you whether input succeeded.
- `std::istringstream` lets you test input logic predictably.

The local rule for this chapter:

Text:

```txt
Control flow decides which statements run; stream I/O makes selected values observable; stream state tells whether input can be trusted.
```

## 19. Official Documentation Reading List

Primary references:

- cppreference: Statements overview.
- cppreference: `if` statement.
- cppreference: `switch` statement.
- cppreference: `while` loop.
- cppreference: `do-while` loop.
- cppreference: `for` loop.
- cppreference: `break` statement.
- cppreference: `continue` statement.
- cppreference: Scope.
- cppreference: Input/output library.
- cppreference: `std::cin`.
- cppreference: `std::cout`.
- cppreference: `std::basic_istream::operator>>`.
- cppreference: `std::basic_ostream::operator<<`.
- cppreference: `std::basic_istringstream`.
- C++ Core Guidelines: statement, control-flow, and readability guidance.
- CMake documentation: `add_subdirectory`.
- CMake documentation: `add_executable`.
- CMake documentation: `target_compile_features`.
- CMake documentation: `target_include_directories`.
- CMake documentation: `target_compile_options`.
- CMake documentation: `enable_testing`.
- CMake documentation: `add_test`.
- Microsoft Learn: MSVC `/W4`.
- Microsoft Learn: MSVC `/permissive-`.
- Microsoft Learn: MSVC `/Zc:__cplusplus`.
- Microsoft Learn: MSVC `/EHsc`.

Documentation boundary:

This chapter uses official documentation for language and tool behavior. If future edits add advanced stream formatting, locale behavior, exceptions, containers, file I/O, or platform-specific console behavior, verify those topics again from the relevant official references before teaching them.
