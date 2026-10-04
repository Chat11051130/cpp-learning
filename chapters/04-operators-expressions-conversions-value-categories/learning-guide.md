# Chapter 4: Operators, Expressions, Conversions, and Value Categories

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
  - [10.1 Expressions have type and value category](#101-expressions-have-type-and-value-category)
  - [10.2 Operators, operands, and result values](#102-operators-operands-and-result-values)
  - [10.3 Precedence, associativity, and why parentheses are learning tools](#103-precedence-associativity-and-why-parentheses-are-learning-tools)
  - [10.4 Arithmetic operators and integer division](#104-arithmetic-operators-and-integer-division)
  - [10.5 Floating-point arithmetic and mixed operands](#105-floating-point-arithmetic-and-mixed-operands)
  - [10.6 Comparison operators and bool results](#106-comparison-operators-and-bool-results)
  - [10.7 Logical operators and short-circuit behavior](#107-logical-operators-and-short-circuit-behavior)
  - [10.8 Assignment and compound assignment](#108-assignment-and-compound-assignment)
  - [10.9 Prefix and postfix increment/decrement](#109-prefix-and-postfix-incrementdecrement)
  - [10.10 Implicit conversions and usual arithmetic conversions](#1010-implicit-conversions-and-usual-arithmetic-conversions)
  - [10.11 static_cast and reviewed explicit conversions](#1011-static_cast-and-reviewed-explicit-conversions)
  - [10.12 Beginner value categories: lvalue and prvalue](#1012-beginner-value-categories-lvalue-and-prvalue)
  - [10.13 Modifiable lvalues and why some expressions cannot be assigned to](#1013-modifiable-lvalues-and-why-some-expressions-cannot-be-assigned-to)
  - [10.14 Debugger inspection of expression evaluation](#1014-debugger-inspection-of-expression-evaluation)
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

| Artifact | Kind | Responsibility |
| --- | --- | --- |
| `chapters/04-operators-expressions-conversions-value-categories/learning-guide.md` | Real file | Teaches Chapter 4 expression mechanisms and debugger practice. |
| `chapters/04-operators-expressions-conversions-value-categories/CMakeLists.txt` | Real file | Connects Chapter 4 to its labs directory. |
| `chapters/04-operators-expressions-conversions-value-categories/labs/CMakeLists.txt` | Real file | Connects Chapter 4 labs to the expression inspector lab. |
| `chapters/04-operators-expressions-conversions-value-categories/labs/expression-inspector/CMakeLists.txt` | Real file | Defines the root-visible `chapter04_expression_inspector` target and CTest test. |
| `chapters/04-operators-expressions-conversions-value-categories/labs/expression-inspector/include/chapter04/expression_report.hpp` | Real file | Declares `ExpressionReport`, `buildExpressionReport`, and `printExpressionReport`. |
| `chapters/04-operators-expressions-conversions-value-categories/labs/expression-inspector/src/expression_report.cpp` | Real file | Implements expression evaluation examples and report output. |
| `chapters/04-operators-expressions-conversions-value-categories/labs/expression-inspector/src/main.cpp` | Real file | Runs the Chapter 4 expression report. |
| `cmake --preset clion-msvc-debug` | Terminal command | Configures the root project when the MSVC toolchain is available. |
| `cmake --build --preset clion-msvc-debug` | Terminal command | Builds root-visible targets including Chapter 4. |
| `ctest --preset clion-msvc-debug --output-on-failure` | Terminal command | Runs registered CTest tests including `chapter04_expression_inspector_runs`. |

## 1. Chapter Scope and Technical Boundaries

This chapter teaches how already-created values and objects participate in expressions. Chapter 3 focused on fundamental types, literals, `auto`, `const`, and initialization. Chapter 4 starts after those objects exist and asks what happens when expressions use them.

Covered topics:

- Expressions as typed source constructs.
- Operators, operand expressions, and result expressions.
- Operator precedence and associativity.
- Arithmetic, integer division, floating-point division, and mixed arithmetic.
- Comparison and logical operators.
- Logical short-circuit behavior.
- Assignment and compound assignment.
- Prefix and postfix increment and decrement.
- Implicit conversions and usual arithmetic conversions.
- Explicit conversion with `static_cast`.
- Narrowing risk.
- Beginner value categories: lvalue and prvalue.
- Assignment requiring a modifiable lvalue.
- Debugger inspection of expression evaluation.

Excluded topics:

- Operator overloading.
- Undefined-behavior experiments.
- Manual memory management with `new` or `delete`.
- Smart pointers, inheritance, virtual dispatch, concurrency, frameworks, and advanced formatting libraries.
- Full order-of-evaluation theory beyond the beginner boundary needed to avoid confusing precedence with sequencing.
- Class-specific copy or move semantics beyond copying simple report values.

The chapter uses C++20, CMake, CLion, and the MSVC-oriented preset already used by the repository.

## 2. Why This Chapter Matters

Most real C++ statements contain expressions. A beginner may read `a + b * c`, `count += 1`, `left && right`, or `value++` as simple text, but the compiler sees typed operands, operator grammar, conversions, value categories, and rules about which expressions may be modified.

This matters because small misunderstandings create bugs:

- Precedence is mistaken for runtime order.
- Integer division silently discards a fractional part.
- Mixed arithmetic changes the common type.
- A comparison result is assumed to be an integer instead of `bool`.
- A logical right operand is expected to run even after short-circuiting.
- A postfix increment is confused with prefix increment.
- A prvalue arithmetic result is treated as if it were a modifiable object.

Chapter 4 gives you a debugger-friendly lab where each of those rules can be observed with small values.

## 3. Prerequisite Contract

You should already know:

- How the root project is opened in CLion.
- How a CMake target becomes visible from the root project.
- How local objects are declared and initialized.
- What `int`, `double`, `bool`, `auto`, and `const` mean at a beginner level.
- Why brace initialization can help detect narrowing.
- How to set a breakpoint and step through a function.

You do not need to know operator overloading, templates, classes with constructors, move semantics, raw pointers, or dynamic allocation for this chapter.

## 4. Learning Objectives

After this chapter, you should be able to:

- Explain that an expression has both a type and a value category.
- Identify operator operands and result expressions.
- Use parentheses to make grouping visible while learning.
- Predict `7 / 2` and `7.0 / 2.0`.
- Explain how mixed `int` and `double` arithmetic produces a common type.
- Recognize comparison operators as producing `bool` results.
- Explain why logical `&&` and `||` can skip the right operand.
- Explain assignment as modification of an existing object.
- Explain compound assignment as read, compute, convert if needed, and write back.
- Distinguish prefix and postfix increment result values.
- Recognize implicit conversions and usual arithmetic conversions.
- Use `static_cast` as a visible conversion request, not as a safety guarantee.
- Explain why a named object can be assigned to but `a + b` cannot.

## 5. Learning Sequence

Recommended order:

1. Read Sections 1 through 9 once.
2. Build the project from `D:/Cpp-fundamental`.
3. Run `chapter04_expression_inspector`.
4. Debug `buildExpressionReport`.
5. Read Section 10 while stepping through the lab source.
6. Answer the retrieval questions.
7. Revisit the common error table after writing your own small expressions.

## 6. Core Terminology and Mechanism Layers

| Term | Mechanism layer | Meaning in this chapter |
| --- | --- | --- |
| Expression | Syntax and type system | Source construct made from operands and operators that has a type and value category. |
| Operand | Syntax and runtime evaluation | Expression consumed by an operator. |
| Result expression | Type system and runtime | Expression produced by an operator or cast. |
| Precedence | Compile-time parsing | Determines which operators bind more tightly. |
| Associativity | Compile-time parsing | Determines grouping for operators with the same precedence. |
| Order of evaluation | Runtime evaluation | Determines when operand evaluations happen where the language specifies it. |
| lvalue | Value category | Expression that identifies an object or function. |
| prvalue | Value category | Expression that initializes an object or computes a value but does not identify a persistent object by itself. |
| Modifiable lvalue | Type system and object model | lvalue that may be assigned to. |
| Implicit conversion | Type system | Conversion the language applies without an explicit cast syntax. |
| Explicit conversion | Syntax and type system | Conversion requested with syntax such as `static_cast<int>(value)`. |

## 7. Underlying Execution Model

The lab starts in `main`, builds an `ExpressionReport`, and prints it.

Flow:

```txt
main
  buildExpressionReport
    create local operands
    evaluate arithmetic expressions
    evaluate comparison and logical expressions
    perform assignment and compound assignment
    compare prefix and postfix increment
    observe implicit and explicit conversions
    return ExpressionReport
  printExpressionReport
    print each observed result
  return 0
```

The compiler parses expression syntax before runtime. It checks operand types, applies applicable conversions, determines result types and value categories, and emits code. Runtime then evaluates the accepted expressions and modifies objects only where the language rule permits mutation.

## 8. Recommended Practice Structure

For each expression in the lab:

1. Identify the operands.
2. Predict grouping with precedence and associativity.
3. Predict conversions.
4. Predict the result type.
5. Predict the result value.
6. Predict whether any existing object is modified.
7. Step through in the debugger.
8. Compare your prediction with output.

Do not compress all expressions into one clever line while learning. Temporary named objects are often better teaching tools than dense expressions.

## 9. Build, Run, and Debug Methods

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

CLion debugging instructions:

1. Open `D:/Cpp-fundamental` as the root project.
2. Reload CMake.
3. Select `chapter04_expression_inspector`.
4. Set a breakpoint in `buildExpressionReport`.
5. Step through arithmetic, comparison, logical, assignment, and increment expressions.
6. Observe operand values, result values, `bool` results, and short-circuit counters.

Expected output shape:

```txt
Chapter 4 expression report
sum result: 9
integer division result: 3
floating division result: 3.5
mixed expression result: 9.5
comparison result: true
logical and result: false
logical or result: true
short-circuit left count: 2
short-circuit right count: 0
assigned value: 10
compound assigned value: 15
prefix increment result: 5
postfix increment result: 5
value after postfix increment: 6
implicit conversion result: 7.5
explicit conversion result: 3
lvalue note: named object can be assigned to
prvalue note: arithmetic result cannot be assigned to
```

## 10. Section-Based Teaching and Practice

### 10.1 Expressions have type and value category

#### Concrete conclusion

Every C++ expression has a type and a value category. This chapter begins with the beginner categories you need now: lvalue and prvalue.

#### Problem solved

This solves the mistake of treating expressions as untyped text or as values only.

#### Technical significance

Type determines valid operations and conversions. Value category helps determine whether an expression identifies a modifiable object or is only a computed value.

#### Boundary classification

- Syntax: expression tokens such as `leftOperand + rightOperand`.
- Compile-time parsing: groups operands and operators.
- Type system: assigns a result type.
- Value category: classifies the result expression.
- Runtime evaluation: computes the value after the source is accepted.

#### Mechanism trace

1. Source contains `leftOperand + rightOperand`.
2. The compiler parses it as a binary `+` expression.
3. Both operands are checked as arithmetic expressions.
4. The result expression has type `int`.
5. The result is a prvalue that does not identify an assignable object.

#### Example code

Snippet:

```cpp
int leftOperand{7};
int rightOperand{2};
int sumResult{leftOperand + rightOperand};
```

#### Line-by-line explanation

- `leftOperand` and `rightOperand` are named local objects, so their expressions are lvalues.
- `leftOperand + rightOperand` computes a result.
- `sumResult` stores that result in a new object.

#### Compile-time process

The compiler checks that both operands are arithmetic and determines the result type before generating code.

#### Link process when relevant

No separate symbol is required for a built-in `+` expression. Linking only combines the object files that contain the lab functions.

#### Runtime process

Runtime reads both operand values and computes `9`.

#### Object lifetime and ownership

The named operands and `sumResult` have automatic lifetime inside `buildExpressionReport`. They do not own dynamic resources.

#### Copying, moving, allocation, and destruction

Fundamental values are copied into the report. No dynamic allocation or user-defined move occurs.

#### Why the result occurs

The result occurs because built-in arithmetic `+` computes the sum of arithmetic operands and yields a result expression.

#### Contrasting case

Snippet:

```cpp
leftOperand = 8;
```

Here `leftOperand` identifies a modifiable object, so assignment is allowed.

#### Common mistake, violated rule, and correction

Mistake: try to assign to a computed expression.

Snippet:

```cpp
leftOperand + rightOperand = 10;
```

Violated rule: assignment needs a modifiable lvalue on the left.

Correction:

```cpp
leftOperand = 10;
```

#### Relationship to real project work

Understanding expression type and value category makes compiler diagnostics about assignment, references, and conversions much easier to read.

#### Final local mental model

Read every expression as: it has syntax, a type, a value category, and possibly a runtime value.

### 10.2 Operators, operands, and result values

#### Concrete conclusion

Operators consume operand expressions and produce result expressions or modify existing objects.

#### Problem solved

This solves the habit of reading an operator as punctuation instead of a rule-governed operation.

#### Technical significance

Operator rules define type checking, result type, side effects, conversions, and whether an object changes.

#### Boundary classification

- Syntax: operator token and operand expressions.
- Type system: operand requirements and result type.
- Runtime evaluation: value computation or side effect.
- Object model: assignment and increment can modify an existing object.

#### Mechanism trace

1. The compiler sees `leftOperand + rightOperand`.
2. It checks the operands.
3. It selects the built-in arithmetic operator.
4. It computes a result value at runtime without modifying operands.

#### Example code

Snippet:

```cpp
int sumResult{leftOperand + rightOperand};
bool comparisonResult{leftOperand > rightOperand};
```

#### Line-by-line explanation

- `+` consumes two arithmetic operands and produces a numeric result.
- `>` consumes comparable operands and produces a `bool` result.

#### Compile-time process

The compiler verifies operand compatibility and establishes each expression's result type.

#### Link process when relevant

Built-in operators do not require user-defined operator functions, so no operator symbol is linked.

#### Runtime process

Runtime reads object values, computes `9`, and computes `true`.

#### Object lifetime and ownership

The expressions do not extend ownership. They only read automatic local objects.

#### Copying, moving, allocation, and destruction

No dynamic allocation occurs. Numeric and boolean values are copied into the report.

#### Why the result occurs

The operator rules determine whether operands are read, converted, compared, or used to modify an object.

#### Contrasting case

Snippet:

```cpp
assignedValue = 10;
```

Assignment modifies an existing object instead of merely producing a detached arithmetic result.

#### Common mistake, violated rule, and correction

Mistake: assume every operator leaves operands unchanged.

Violated rule: some operators, such as assignment and increment, have side effects.

Correction:

```cpp
int value{4};
int updated{++value};
```

#### Relationship to real project work

Reading operator behavior accurately is essential in conditions, counters, numeric transforms, and state updates.

#### Final local mental model

An operator is a typed rule applied to operand expressions; always ask whether it reads only or also modifies.

### 10.3 Precedence, associativity, and why parentheses are learning tools

#### Concrete conclusion

Precedence and associativity control compile-time grouping. They are not a complete runtime sequencing model.

#### Problem solved

This solves the common mistake of thinking precedence tells you exactly which subexpression runs first.

#### Technical significance

Correct grouping prevents wrong arithmetic, wrong conditions, and misleading reviews.

#### Boundary classification

- Syntax: operator tokens.
- Compile-time parsing: precedence and associativity.
- Runtime evaluation: separate from grouping except where specific operators define sequencing.
- Toolchain behavior: compiler diagnostics may point at parsed structure.

#### Mechanism trace

1. Source contains `a + b * c`.
2. Multiplication has higher precedence than addition.
3. The expression is parsed as `a + (b * c)`.
4. Runtime evaluates according to the language's evaluation rules, not a general left-to-right myth.

#### Example code

Snippet:

```cpp
int groupedResult{7 + 2 * 3};
int parenthesizedResult{(7 + 2) * 3};
```

#### Line-by-line explanation

- `7 + 2 * 3` groups multiplication first.
- `(7 + 2) * 3` forces addition first.

#### Compile-time process

The parser builds different expression trees for the two lines.

#### Link process when relevant

No link dependency is introduced by grouping arithmetic expressions.

#### Runtime process

The first expression computes `13`; the second computes `27`.

#### Object lifetime and ownership

Only automatic local result objects exist. No ownership transfer occurs.

#### Copying, moving, allocation, and destruction

Computed values are copied into local objects. No allocation occurs.

#### Why the result occurs

The grammar binds `*` more tightly than `+`, while parentheses override the default grouping.

#### Contrasting case

Snippet:

```cpp
int visibleGrouping{(7 + 2) * 3};
```

Parentheses make learning intent visible even when the language could parse without them.

#### Common mistake, violated rule, and correction

Mistake: thinking precedence is runtime order of evaluation.

Violated rule: precedence controls binding, not full runtime sequencing.

Correction:

```cpp
int result{(7 + 2) * 3};
```

Use temporary named objects or parentheses when grouping matters to human readers.

#### Relationship to real project work

Production code often favors clear parentheses or named temporaries over dense expressions because review correctness matters more than cleverness.

#### Final local mental model

Precedence answers "which operands belong to which operator"; it does not by itself answer "what runs first at runtime."

### 10.4 Arithmetic operators and integer division

#### Concrete conclusion

Integer arithmetic with integer operands produces integer results for division, so `7 / 2` gives `3`.

#### Problem solved

This solves the assumption that division always preserves fractions.

#### Technical significance

Integer division affects averages, ratios, indexing, pagination, and any calculation that accidentally uses integer operands.

#### Boundary classification

- Type system: operands have arithmetic type.
- Compile-time type checking: built-in division accepts the operands.
- Runtime evaluation: integer division discards the fractional part.
- Object model: operands are read but not modified.

#### Mechanism trace

1. Source contains `leftOperand / rightOperand`.
2. Both operands are `int`.
3. Built-in integer division is selected.
4. Runtime computes the quotient without a fractional part.

#### Example code

Snippet:

```cpp
int leftOperand{7};
int rightOperand{2};
int integerDivisionResult{leftOperand / rightOperand};
```

#### Line-by-line explanation

- `leftOperand` stores `7`.
- `rightOperand` stores `2`.
- The division expression produces `3`.

#### Compile-time process

The compiler checks that both operands are valid arithmetic operands for `/`.

#### Link process when relevant

Built-in integer division does not require an external function symbol in this lab.

#### Runtime process

Runtime divides `7` by `2` using integer division and stores `3`.

#### Object lifetime and ownership

The operands and result are automatic local objects.

#### Copying, moving, allocation, and destruction

No allocation occurs. Values are copied into `ExpressionReport`.

#### Why the result occurs

Both operands are integers, so the operation is integer division.

#### Contrasting case

Snippet:

```cpp
double floatingDivisionResult{7.0 / 2.0};
```

This uses floating-point operands and can produce `3.5`.

#### Common mistake, violated rule, and correction

Mistake: assuming integer division preserves fractions.

Violated rule: operand types determine the operation.

Correction:

```cpp
double average{7.0 / 2.0};
```

#### Relationship to real project work

Integer division bugs appear in averages, progress percentages, billing quantities, and UI layout calculations.

#### Final local mental model

Before predicting division, inspect operand types first, not the mathematical symbol alone.

### 10.5 Floating-point arithmetic and mixed operands

#### Concrete conclusion

Floating-point arithmetic can preserve fractional results, and mixed `int`/`double` arithmetic can convert the integer operand to participate in a common type.

#### Problem solved

This solves the belief that the declared destination type alone determines the operation.

#### Technical significance

Mixed arithmetic affects numeric precision, range, comparison, and test expectations.

#### Boundary classification

- Type system: arithmetic conversions produce a common type.
- Runtime evaluation: floating-point operations compute approximate results.
- Standard library behavior: output formatting displays a representation.
- Toolchain behavior: floating-point representation is implementation-specific within standard rules.

#### Mechanism trace

1. Source contains `leftOperand + 2.5`.
2. `leftOperand` is `int`, `2.5` is a floating-point literal.
3. Usual arithmetic conversions produce a common arithmetic type.
4. Runtime computes a floating-point result.

#### Example code

Snippet:

```cpp
double floatingDivisionResult{7.0 / 2.0};
double mixedExpressionResult{leftOperand + 2.5};
```

#### Line-by-line explanation

- `7.0 / 2.0` uses floating-point division.
- `leftOperand + 2.5` mixes `int` and `double` and stores a `double` result.

#### Compile-time process

The compiler applies arithmetic conversion rules and determines the result type.

#### Link process when relevant

No user-defined operator symbol is linked.

#### Runtime process

Runtime computes `3.5` and `9.5` with floating-point representation.

#### Object lifetime and ownership

Local numeric objects have automatic lifetime and own no dynamic resources.

#### Copying, moving, allocation, and destruction

Numeric values are copied into the report. There is no allocation.

#### Why the result occurs

The presence of floating-point operands changes the operation from integer arithmetic to floating-point arithmetic.

#### Contrasting case

Snippet:

```cpp
int integerDivisionResult{7 / 2};
```

Both operands are integers, so the result is integer division.

#### Common mistake, violated rule, and correction

Mistake: ignoring usual arithmetic conversions.

Violated rule: mixed arithmetic may convert operands before computing the result.

Correction:

```cpp
double result{static_cast<double>(leftOperand) / rightOperand};
```

Use a visible conversion when the mixed-type operation must be obvious.

#### Relationship to real project work

Mixed arithmetic appears in scoring, physics, UI scaling, and data reporting. Clear conversions reduce review mistakes.

#### Final local mental model

Mixed arithmetic asks the type system to find a common arithmetic type before runtime computes the value.

### 10.6 Comparison operators and bool results

#### Concrete conclusion

Built-in comparison operators produce `bool` results.

#### Problem solved

This solves the old habit of expecting comparison results to be integer `0` or `1`.

#### Technical significance

Conditions, validation checks, and tests depend on boolean expressions being understood as `bool` values.

#### Boundary classification

- Syntax: comparison operator such as `>`.
- Type system: operands must be comparable.
- Runtime evaluation: produces `true` or `false`.
- Standard library behavior: `std::boolalpha` prints words instead of numeric text.

#### Mechanism trace

1. Source contains `leftOperand > rightOperand`.
2. The compiler checks arithmetic operands.
3. The comparison result has type `bool`.
4. Runtime compares values and produces `true`.

#### Example code

Snippet:

```cpp
bool comparisonResult{leftOperand > rightOperand};
```

#### Line-by-line explanation

- `leftOperand > rightOperand` compares two integer values.
- The result initializes a `bool`.

#### Compile-time process

The compiler verifies the comparison expression and result type.

#### Link process when relevant

Built-in comparisons do not require external comparison functions.

#### Runtime process

Runtime reads `7` and `2`, evaluates `7 > 2`, and stores `true`.

#### Object lifetime and ownership

The boolean result is a local object copied into the report.

#### Copying, moving, allocation, and destruction

The `bool` value is copied. No allocation or destructor work occurs.

#### Why the result occurs

Built-in comparison rules produce `bool` prvalues.

#### Contrasting case

Snippet:

```cpp
int numericResult{leftOperand - rightOperand};
```

Subtraction produces a numeric result, not a boolean truth value.

#### Common mistake, violated rule, and correction

Mistake: expecting comparison results to be `int`.

Violated rule: comparison operators produce `bool` results.

Correction:

```cpp
bool isGreater{leftOperand > rightOperand};
```

#### Relationship to real project work

Boolean comparison results drive validation, branching, test assertions, and loop conditions.

#### Final local mental model

A comparison asks a yes-or-no question and produces a `bool`.

### 10.7 Logical operators and short-circuit behavior

#### Concrete conclusion

Built-in `&&` and `||` can short-circuit, so the right operand may not be evaluated.

#### Problem solved

This solves the assumption that every operand in a logical expression always runs.

#### Technical significance

Short-circuiting is used for guards, null checks in later chapters, validation chains, and avoiding unnecessary or unsafe work.

#### Boundary classification

- Syntax: logical `&&` and `||`.
- Type system: operands are contextually converted to `bool`.
- Runtime evaluation: the right operand may be skipped.
- Order of evaluation: logical operators provide specific left-to-right short-circuit behavior.

#### Mechanism trace

1. Source contains `recordFalse(left) && recordTrue(right)`.
2. The left operand is evaluated first.
3. Because the left result is `false`, the right operand is not evaluated.
4. The right counter remains unchanged.

#### Example code

Snippet:

```cpp
bool logicalAndResult{
    recordFalse(shortCircuitLeftCount) && recordTrue(shortCircuitRightCount)
};
bool logicalOrResult{
    recordTrue(shortCircuitLeftCount) || recordTrue(shortCircuitRightCount)
};
```

#### Line-by-line explanation

- The `&&` expression skips the right side when the left side is `false`.
- The `||` expression skips the right side when the left side is `true`.

#### Compile-time process

The compiler checks that operands can be used as boolean conditions and determines a `bool` result.

#### Link process when relevant

The helper functions are internal to the same translation unit, so their definitions are compiled with the report implementation.

#### Runtime process

The left helper runs twice; the right helper does not run in either expression.

#### Object lifetime and ownership

The counters are automatic local objects. Helpers receive references to the counters and modify them.

#### Copying, moving, allocation, and destruction

Counters and boolean results are copied into the report. No dynamic allocation occurs.

#### Why the result occurs

Built-in logical operators define short-circuit evaluation for these cases.

#### Contrasting case

Snippet:

```cpp
bool bothCalled{recordTrue(leftCount) & recordTrue(rightCount)};
```

This uses bitwise `&`, not logical `&&`, and is not the beginner pattern for short-circuit guards.

#### Common mistake, violated rule, and correction

Mistake: forgetting logical short-circuit behavior.

Violated rule: the right operand of built-in `&&` and `||` is conditionally evaluated.

Correction:

```cpp
bool guarded{recordFalse(leftCount) && recordTrue(rightCount)};
```

#### Relationship to real project work

Short-circuit guards are common in validation code and precondition checks.

#### Final local mental model

Logical `&&` and `||` are both boolean operators and control-flow filters for their right operands.

### 10.8 Assignment and compound assignment

#### Concrete conclusion

Assignment modifies an existing object. Compound assignment reads the existing value, computes a result, and writes back to the same object.

#### Problem solved

This solves confusing initialization, assignment, and arithmetic result computation.

#### Technical significance

Assignments are state changes. Correctly recognizing them matters for debugging and review.

#### Boundary classification

- Syntax: `=` and `+=`.
- Type system: left side must be a modifiable lvalue.
- Runtime evaluation: object value changes.
- Object model: one existing object is modified.

#### Mechanism trace

1. Source contains `assignedValue = 10`.
2. The compiler checks that `assignedValue` is a modifiable lvalue.
3. Runtime writes `10` into that object.
4. Source contains `compoundAssignedValue += 5`.
5. Runtime reads, adds, and writes back.

#### Example code

Snippet:

```cpp
int assignedValue{};
assignedValue = 10;

int compoundAssignedValue{assignedValue};
compoundAssignedValue += 5;
```

#### Line-by-line explanation

- `assignedValue{}` initializes the object.
- `assignedValue = 10` assigns a new value.
- `compoundAssignedValue{assignedValue}` creates another object.
- `compoundAssignedValue += 5` updates that object to `15`.

#### Compile-time process

The compiler verifies the left operand is assignable and the right operand can be converted to the target type.

#### Link process when relevant

Built-in assignment does not link an operator function.

#### Runtime process

Runtime modifies the target objects.

#### Object lifetime and ownership

Both objects have automatic lifetime. They own no dynamic resources.

#### Copying, moving, allocation, and destruction

Fundamental values are copied. No moving or allocation occurs.

#### Why the result occurs

Assignment writes into the object named by the left expression; compound assignment combines computation and write-back.

#### Contrasting case

Snippet:

```cpp
int result{assignedValue + 5};
```

This computes a new result and does not modify `assignedValue`.

#### Common mistake, violated rule, and correction

Mistake: using compound assignment without noticing conversion and write-back.

Violated rule: compound assignment modifies the left operand object.

Correction:

```cpp
int nextValue{compoundAssignedValue + 5};
```

Use a new object when mutation is not intended.

#### Relationship to real project work

State updates in loops, counters, accumulators, and object fields depend on assignment rules.

#### Final local mental model

Assignment is not just an expression value; it is an object modification.

### 10.9 Prefix and postfix increment/decrement

#### Concrete conclusion

Prefix increment changes the object first and yields the updated value. Postfix increment yields the old value and then changes the object.

#### Problem solved

This solves the common off-by-one confusion between `++value` and `value++`.

#### Technical significance

Counters, loops, indexes, and iterators in later chapters rely on correct increment reasoning.

#### Boundary classification

- Syntax: prefix and postfix operator placement.
- Type system: operand must be a modifiable lvalue of a suitable type.
- Runtime evaluation: value computation and side effect differ.
- Object model: the operand object is modified.

#### Mechanism trace

1. `++incrementValue` modifies the object.
2. It yields the updated value.
3. `incrementValue++` yields the old value.
4. It then modifies the object.

#### Example code

Snippet:

```cpp
int incrementValue{4};
int prefixIncrementResult{++incrementValue};
int postfixIncrementResult{incrementValue++};
int valueAfterPostfixIncrement{incrementValue};
```

#### Line-by-line explanation

- `incrementValue` starts at `4`.
- Prefix increment makes it `5` and yields `5`.
- Postfix increment yields `5`, then makes the object `6`.
- The final read stores `6`.

#### Compile-time process

The compiler checks that `incrementValue` is a modifiable arithmetic lvalue.

#### Link process when relevant

Built-in increment does not link an overloaded operator function.

#### Runtime process

Runtime performs the modifications and stores the observed values.

#### Object lifetime and ownership

`incrementValue` and the result objects have automatic lifetime.

#### Copying, moving, allocation, and destruction

Postfix stores an old value result; for fundamental types that is a simple value copy. No allocation occurs.

#### Why the result occurs

Prefix and postfix increment have different value computation rules.

#### Contrasting case

Snippet:

```cpp
int value{4};
int result{value + 1};
```

This computes `5` but does not modify `value`.

#### Common mistake, violated rule, and correction

Mistake: confusing prefix and postfix increment.

Violated rule: postfix yields the old value before the modification is observed through the result.

Correction:

```cpp
int updated{++value};
```

Use prefix when the updated value is the value you want.

#### Relationship to real project work

Increment semantics appear in loops, counters, iterators, and algorithms.

#### Final local mental model

Prefix says "change, then yield"; postfix says "yield old, then change."

### 10.10 Implicit conversions and usual arithmetic conversions

#### Concrete conclusion

The compiler can insert implicit conversions so arithmetic operands use a common type.

#### Problem solved

This solves the assumption that each operand keeps its original type throughout a mixed expression.

#### Technical significance

Conversions affect precision, signedness, range, warnings, and result type.

#### Boundary classification

- Type system: implicit conversion and usual arithmetic conversions.
- Compile-time type checking: determines common type.
- Runtime evaluation: computes using the converted operands.
- Toolchain behavior: warnings may vary by compiler and warning level.

#### Mechanism trace

1. Source contains `leftOperand + 0.5`.
2. `leftOperand` is an `int`.
3. `0.5` is a floating-point literal.
4. The compiler applies arithmetic conversion rules.
5. Runtime computes a floating-point result.

#### Example code

Snippet:

```cpp
double implicitConversionResult{leftOperand + 0.5};
```

#### Line-by-line explanation

- `leftOperand` participates in a mixed arithmetic expression.
- `0.5` pushes the expression into floating-point arithmetic.
- The result is stored in a `double`.

#### Compile-time process

The compiler determines the common arithmetic type before code generation.

#### Link process when relevant

Built-in arithmetic conversions require no separate link symbols.

#### Runtime process

Runtime computes `7.5`.

#### Object lifetime and ownership

The result is stored in an automatic local object and copied into the report.

#### Copying, moving, allocation, and destruction

No dynamic allocation occurs.

#### Why the result occurs

Usual arithmetic conversions exist to give many binary arithmetic operators a common operand and result type.

#### Contrasting case

Snippet:

```cpp
int integerResult{leftOperand + rightOperand};
```

Both operands are `int`, so the result remains `int`.

#### Common mistake, violated rule, and correction

Mistake: ignoring usual arithmetic conversions.

Violated rule: mixed arithmetic expressions can convert operands before evaluation.

Correction:

```cpp
double result{static_cast<double>(leftOperand) + rightOperand};
```

Make the conversion visible when it is important to readers.

#### Relationship to real project work

Mixed arithmetic appears in percentages, metrics, UI scaling, and numeric APIs.

#### Final local mental model

Implicit conversion is compile-time permission for the compiler to adapt operands; it is not a sign that the original objects changed type.

### 10.11 static_cast and reviewed explicit conversions

#### Concrete conclusion

`static_cast` makes conversion intent visible, but it does not make a lossy conversion safe or lossless.

#### Problem solved

This solves the belief that a named cast is a magic safety operation.

#### Technical significance

Explicit conversions are important at API boundaries, numeric truncation points, and review-sensitive code.

#### Boundary classification

- Syntax: `static_cast<int>(expression)`.
- Type system: checks whether the requested conversion is allowed.
- Runtime evaluation: performs the conversion.
- Safety boundary: the programmer remains responsible for meaning and range.

#### Mechanism trace

1. Source contains `static_cast<int>(floatingDivisionResult)`.
2. The compiler verifies the cast is allowed.
3. Runtime converts the `double` value to `int`.
4. The fractional part is discarded for this positive finite value.

#### Example code

Snippet:

```cpp
double floatingDivisionResult{7.0 / 2.0};
int explicitConversionResult{static_cast<int>(floatingDivisionResult)};
```

#### Line-by-line explanation

- The first line computes `3.5`.
- The second line requests an explicit conversion to `int`.
- The stored result is `3`.

#### Compile-time process

The compiler checks that `double` can be converted to `int` through `static_cast`.

#### Link process when relevant

No link symbol is introduced by this cast.

#### Runtime process

Runtime performs the numeric conversion.

#### Object lifetime and ownership

Both local objects have automatic lifetime.

#### Copying, moving, allocation, and destruction

No allocation or user-defined move occurs.

#### Why the result occurs

The conversion from `double` to `int` discards the fractional part for this example value.

#### Contrasting case

Snippet:

```cpp
double preserved{floatingDivisionResult};
```

This keeps the fractional part by storing the value as `double`.

#### Common mistake, violated rule, and correction

Mistake: treating `static_cast` as safety.

Violated rule: explicit syntax records intent but does not prove the conversion is semantically safe.

Correction:

```cpp
int reviewedResult{static_cast<int>(floatingDivisionResult)};
```

Use a cast only after reviewing range and information loss.

#### Relationship to real project work

Explicit casts are common at library boundaries, serialization boundaries, and UI display boundaries where type changes must be obvious.

#### Final local mental model

`static_cast` is a high-visibility conversion request, not a guarantee that no information is lost.

### 10.12 Beginner value categories: lvalue and prvalue

#### Concrete conclusion

A named object expression such as `assignedValue` is an lvalue. Most arithmetic results such as `leftOperand + rightOperand` are prvalues.

#### Problem solved

This solves confusion about why some expressions can appear on the left side of assignment and others cannot.

#### Technical significance

Value categories are the gateway to references, moves, temporaries, and assignment diagnostics in later chapters.

#### Boundary classification

- Syntax: names and arithmetic expressions.
- Type system: value category classification.
- Object model: lvalues identify objects.
- Runtime evaluation: prvalues compute values.

#### Mechanism trace

1. Source contains `assignedValue`.
2. The name expression identifies an existing object.
3. Source contains `leftOperand + rightOperand`.
4. The arithmetic result is a prvalue.
5. Only the lvalue can be assigned to when it is modifiable.

#### Example code

Snippet:

```cpp
assignedValue = 10;
int sumResult{leftOperand + rightOperand};
```

#### Line-by-line explanation

- `assignedValue` names an object and is a modifiable lvalue.
- `leftOperand + rightOperand` computes a result and is not a persistent named object.

#### Compile-time process

The compiler classifies value categories and rejects assignment to non-modifiable expressions.

#### Link process when relevant

Value category classification is compile-time language analysis and has no separate link step.

#### Runtime process

Runtime modifies `assignedValue` and separately computes `sumResult`.

#### Object lifetime and ownership

Named locals have automatic lifetime. Arithmetic prvalues do not own dynamic resources in this lab.

#### Copying, moving, allocation, and destruction

The computed value is copied into a local object. No allocation occurs.

#### Why the result occurs

Names identify existing objects; arithmetic expressions compute values.

#### Contrasting case

Snippet:

```cpp
leftOperand + rightOperand = 10;
```

This is invalid because the left expression is not a modifiable lvalue.

#### Common mistake, violated rule, and correction

Mistake: assigning to a non-modifiable expression.

Violated rule: the built-in assignment left operand must be a modifiable lvalue.

Correction:

```cpp
sumResult = 10;
```

Assign to a named modifiable object.

#### Relationship to real project work

Compiler diagnostics about references, assignment, and temporaries often mention value category concepts.

#### Final local mental model

An lvalue can identify an object; a prvalue computes a value. That distinction explains many assignment rules.

### 10.13 Modifiable lvalues and why some expressions cannot be assigned to

#### Concrete conclusion

Assignment needs a modifiable lvalue on the left. A const object, literal, or arithmetic result is not a valid assignment target.

#### Problem solved

This solves the beginner question "why cannot I put this expression on the left of `=`?"

#### Technical significance

Modifiability protects the object model from writing into things that are not assignable storage.

#### Boundary classification

- Type system: cv-qualification and value category.
- Compile-time type checking: rejects invalid left operands.
- Runtime evaluation: invalid assignments never run.
- Object model: only actual mutable objects can be modified.

#### Mechanism trace

1. Source contains an assignment expression.
2. The compiler checks the left operand.
3. If it is not a modifiable lvalue, compilation fails.
4. No executable behavior is produced for that expression.

#### Example code

Snippet:

```cpp
int assignedValue{};
assignedValue = 10;
```

#### Line-by-line explanation

- `assignedValue` is a named `int` object.
- The assignment modifies that object.

#### Compile-time process

The compiler confirms the left operand is a modifiable lvalue and the right value can be stored in it.

#### Link process when relevant

Built-in assignment needs no link symbol.

#### Runtime process

Runtime writes `10` into the existing object.

#### Object lifetime and ownership

The object exists before assignment and remains alive after assignment.

#### Copying, moving, allocation, and destruction

An `int` value is written. No allocation or destruction occurs.

#### Why the result occurs

The named non-const local object satisfies the modifiable-lvalue requirement.

#### Contrasting case

Snippet:

```cpp
const int maximum{10};
maximum = 11;
```

This is invalid because `maximum` is not modifiable.

#### Common mistake, violated rule, and correction

Mistake: assigning to a non-modifiable expression.

Violated rule: the left operand of built-in assignment must be a modifiable lvalue.

Correction:

```cpp
int maximum{10};
maximum = 11;
```

Use a non-const object only when mutation is intended.

#### Relationship to real project work

This rule prevents accidental writes to constants, temporaries, and computed values.

#### Final local mental model

If the left side of `=` does not name writable existing storage, assignment is not allowed.

### 10.14 Debugger inspection of expression evaluation

#### Concrete conclusion

The debugger lets you verify operand values, result values, mutation, and short-circuit counters at the exact source line where they occur.

#### Problem solved

This solves learning by guesswork when expression rules become dense.

#### Technical significance

Debugger inspection turns expression rules into observable evidence and helps separate compile-time grouping from runtime value changes.

#### Boundary classification

- Toolchain behavior: debug information maps source lines to runtime state.
- Runtime evaluation: stepping reveals object changes.
- Type system: debugger displays concrete types.
- Build/link model: the executable must be built before it can be debugged.

#### Mechanism trace

1. Build the root project.
2. Select `chapter04_expression_inspector`.
3. Break in `buildExpressionReport`.
4. Step over each expression.
5. Watch locals and printed output.

#### Example code

Snippet:

```cpp
bool logicalAndResult{
    recordFalse(shortCircuitLeftCount) && recordTrue(shortCircuitRightCount)
};
```

#### Line-by-line explanation

- The left helper increments the left counter and returns `false`.
- The right helper is skipped.
- The result is `false`.

#### Compile-time process

Debug builds include enough information for the debugger to show source-level local variables.

#### Link process when relevant

The linker creates an executable that includes the Chapter 4 object files and debug information.

#### Runtime process

The debugger pauses execution and shows local values after each step.

#### Object lifetime and ownership

Only live locals in the active stack frame can be inspected directly.

#### Copying, moving, allocation, and destruction

The report copies observed values after expression evaluation. The debugger can inspect both local values and copied report fields.

#### Why the result occurs

The debugger reflects the program state after the accepted expression has executed.

#### Contrasting case

Snippet:

```cpp
int result{leftOperand + rightOperand};
```

This expression has no short-circuit behavior; both operands are read.

#### Common mistake, violated rule, and correction

Mistake: using complicated expressions instead of temporary named objects while learning.

Violated rule: learning code should expose mechanisms clearly enough to inspect.

Correction:

```cpp
int sumResult{leftOperand + rightOperand};
```

Name intermediate results until the mechanism is predictable.

#### Relationship to real project work

Real debugging often begins by verifying whether a branch, conversion, or assignment produced the value you expected.

#### Final local mental model

Use the debugger to compare three things: source grouping, runtime values, and object mutation.

## 11. API, Syntax, Compiler Flag, or Tool Index

| Item | Category | Chapter role |
| --- | --- | --- |
| `+`, `-`, `*`, `/` | Arithmetic operators | Compute numeric result expressions. |
| `>` | Comparison operator | Produces a `bool` result. |
| `&&`, `||` | Logical operators | Produce `bool` results and can short-circuit. |
| `=` | Assignment operator | Modifies an existing object. |
| `+=` | Compound assignment operator | Reads, computes, and writes back. |
| `++value` | Prefix increment | Increments first, then yields updated value. |
| `value++` | Postfix increment | Yields old value, then increments. |
| `static_cast<int>` | Explicit conversion | Makes conversion intent visible. |
| `std::boolalpha` | Standard library output manipulator | Prints `bool` values as `true` and `false`. |
| `add_subdirectory` | CMake command | Connects Chapter 4 to the root project chain. |
| `add_executable` | CMake command | Defines the lab executable. |
| `target_compile_features` | CMake command | Requests C++20 for the target. |
| `target_include_directories` | CMake command | Adds the lab `include` directory to the target. |
| `target_compile_options` | CMake command | Applies MSVC or non-MSVC warning and conformance options. |
| `enable_testing` | CMake command | Enables CTest support in the lab directory. |
| `add_test` | CMake command | Registers `chapter04_expression_inspector_runs`. |
| `/W4` | MSVC option | Enables a high warning level. |
| `/permissive-` | MSVC option | Requests more standards-conforming compiler behavior. |
| `/Zc:__cplusplus` | MSVC option | Makes `__cplusplus` report a more accurate standard value. |
| `/EHsc` | MSVC option | Uses standard C++ exception-handling behavior for this target. |

## 12. Common Error and Diagnostic Table

| Mistake | Error category | Why it is wrong | Correction |
| --- | --- | --- | --- |
| Thinking precedence is runtime order of evaluation | Conceptual error | Precedence controls parse grouping, not full runtime sequencing. | Use parentheses and named temporaries. |
| Assuming integer division preserves fractions | Logic error | Integer operands use integer division. | Use floating-point operands when a fractional result is intended. |
| Ignoring usual arithmetic conversions | Type-system error | Mixed operands may convert to a common type before evaluation. | Make important conversions visible. |
| Expecting comparison results to be `int` | Type-system error | Built-in comparisons produce `bool`. | Store comparison results in `bool`. |
| Forgetting short-circuit behavior | Runtime logic error | Right operands of built-in `&&` and `||` may be skipped. | Use counters or debugger stepping to verify. |
| Using compound assignment without noticing write-back | State mutation error | Compound assignment modifies the left object. | Use a new result object if mutation is not intended. |
| Confusing prefix and postfix increment | Logic error | Prefix yields updated value; postfix yields old value. | Pick the form that matches the value you need. |
| Assigning to a non-modifiable expression | Compile-time error | Built-in assignment requires a modifiable lvalue on the left. | Assign to a named non-const object. |
| Treating `static_cast` as safety | Review error | The cast shows intent but may still lose information. | Review range and precision before casting. |
| Using complicated expressions instead of temporary named objects | Maintainability error | Dense expressions hide grouping, conversions, and mutation. | Name intermediate values while learning or reviewing. |

## 13. Final Mini Project

Project path:

```txt
chapters/04-operators-expressions-conversions-value-categories/labs/expression-inspector
```

Target name:

```txt
chapter04_expression_inspector
```

Test name:

```txt
chapter04_expression_inspector_runs
```

Public API:

```cpp
namespace chapter04 {

struct ExpressionReport;

ExpressionReport buildExpressionReport();
void printExpressionReport(const ExpressionReport& report);

} // namespace chapter04
```

Root integration path:

```txt
D:/Cpp-fundamental/CMakeLists.txt
  chapters/CMakeLists.txt
    chapters/04-operators-expressions-conversions-value-categories/CMakeLists.txt
      labs/CMakeLists.txt
        labs/expression-inspector/CMakeLists.txt
```

The mini project prints one report that demonstrates arithmetic, division, mixed arithmetic, comparison, logical short-circuiting, assignment, compound assignment, increment behavior, implicit conversion, explicit conversion, lvalue assignment, and prvalue non-assignability.

## 14. Retrieval Practice and Concept Compression

Review questions:

1. What two independent properties does every expression have?
2. Why does `7 / 2` produce `3`?
3. Why does `7.0 / 2.0` produce a fractional value?
4. What does precedence control?
5. What does associativity control?
6. What does short-circuiting skip?
7. What does compound assignment do to the left operand?
8. What value does postfix increment yield?
9. Why is `leftOperand + rightOperand = 10;` invalid?
10. Why does `static_cast<int>(3.5)` require review?

Concept compression prompt:

```txt
Expression reasoning checklist: parse grouping, inspect operand types, apply conversions, determine result type and value category, identify mutation, then predict runtime value.
```

Prediction task:

```txt
Given int a{7}; int b{2}; predict a / b, a + 0.5, a > b, ++a, and a++ before running the debugger.
```

Error-recognition prompt:

```txt
If a diagnostic says the left operand must be an lvalue, inspect whether the expression on the left of assignment names writable storage.
```

## 15. Artifact Responsibility and Verification Matrix

| Artifact | Category | Responsibility | Verification command | Expected result |
| --- | --- | --- | --- | --- |
| `chapters/04-operators-expressions-conversions-value-categories/learning-guide.md` | Real file | Chapter guide | `Test-Path chapters/04-operators-expressions-conversions-value-categories/learning-guide.md` | `True` |
| `chapters/04-operators-expressions-conversions-value-categories/CMakeLists.txt` | Real file | Chapter CMake entry | `Test-Path chapters/04-operators-expressions-conversions-value-categories/CMakeLists.txt` | `True` |
| `chapters/04-operators-expressions-conversions-value-categories/labs/CMakeLists.txt` | Real file | Labs CMake entry | `Test-Path chapters/04-operators-expressions-conversions-value-categories/labs/CMakeLists.txt` | `True` |
| `chapters/04-operators-expressions-conversions-value-categories/labs/expression-inspector/CMakeLists.txt` | Real file | Lab target | `Test-Path chapters/04-operators-expressions-conversions-value-categories/labs/expression-inspector/CMakeLists.txt` | `True` |
| `chapters/04-operators-expressions-conversions-value-categories/labs/expression-inspector/include/chapter04/expression_report.hpp` | Real file | Public declarations | `Test-Path chapters/04-operators-expressions-conversions-value-categories/labs/expression-inspector/include/chapter04/expression_report.hpp` | `True` |
| `chapters/04-operators-expressions-conversions-value-categories/labs/expression-inspector/src/expression_report.cpp` | Real file | Report implementation | `Test-Path chapters/04-operators-expressions-conversions-value-categories/labs/expression-inspector/src/expression_report.cpp` | `True` |
| `chapters/04-operators-expressions-conversions-value-categories/labs/expression-inspector/src/main.cpp` | Real file | Program entry point | `Test-Path chapters/04-operators-expressions-conversions-value-categories/labs/expression-inspector/src/main.cpp` | `True` |
| `Snippet:` examples in Section 10 | Conceptual snippet | Teach expression mechanisms | Manual guide inspection | Examples are not presented as real files. |
| `cmake --preset clion-msvc-debug` | Terminal command | Configure root project | Run from repository root | PASS or environment-classified UNKNOWN. |
| Expected output shape | Expected output | Shows intended lab report form | Run target when build environment works | Output has the listed labels. |

## 16. Study Note Conversion Requirements

When converting this chapter into personal notes:

- Keep expression type and value category together.
- Keep precedence separate from runtime evaluation order.
- Keep integer division and floating-point division examples side by side.
- Record short-circuit behavior with the counter example.
- Record assignment as object modification, not initialization.
- Record prefix/postfix increment with before-and-after values.
- Mark `static_cast` as visible intent, not safety.
- Keep wrong-code examples as diagnostic notes, not source files.

## 17. Final Assessment Questions

1. Explain why `leftOperand + rightOperand` is not assignable.
2. Explain how `leftOperand + 2.5` gets its result type.
3. Explain why `recordTrue(left) || recordTrue(right)` can skip the right helper.
4. Explain the difference between `assignedValue = 10` and `int assignedValue{10}`.
5. Explain why `compoundAssignedValue += 5` modifies the object.
6. Explain why `prefixIncrementResult` and `postfixIncrementResult` can both print `5` in this lab while the final value becomes `6`.
7. Explain why `static_cast<int>(floatingDivisionResult)` should be reviewed.
8. Explain what you should watch in CLion when stepping through `buildExpressionReport`.

## 18. Final Mental Model

An expression is not just a value. It is a source construct with a type, value category, grouping, conversion behavior, and possible side effects.

Use this model:

```txt
expression = parsed operands + operator rule + type checking + value category + runtime evaluation
```

Before trusting an expression, ask:

1. What are the operands?
2. How does the expression group?
3. What are the operand types?
4. What conversions happen?
5. What type is the result?
6. What value category is the result?
7. Does any object change?
8. Can the debugger show the result?

## 19. Official Documentation Reading List

- cppreference: C++ language overview
  - https://en.cppreference.com/w/cpp/language
- cppreference: Expressions
  - https://en.cppreference.com/w/cpp/language/expressions
- cppreference: Operators
  - https://en.cppreference.com/w/cpp/language/operators
- cppreference: Operator precedence
  - https://en.cppreference.com/w/cpp/language/operator_precedence
- cppreference: Arithmetic operators
  - https://en.cppreference.com/w/cpp/language/operator_arithmetic
- cppreference: Comparison operators
  - https://en.cppreference.com/w/cpp/language/operator_comparison
- cppreference: Logical operators
  - https://en.cppreference.com/w/cpp/language/operator_logical
- cppreference: Assignment operators
  - https://en.cppreference.com/w/cpp/language/operator_assignment
- cppreference: Increment and decrement operators
  - https://en.cppreference.com/w/cpp/language/operator_incdec
- cppreference: Implicit conversions
  - https://en.cppreference.com/w/cpp/language/implicit_conversion
- cppreference: Usual arithmetic conversions
  - https://en.cppreference.com/w/cpp/language/usual_arithmetic_conversions
- cppreference: Value categories
  - https://en.cppreference.com/w/cpp/language/value_category
- cppreference: Initialization
  - https://en.cppreference.com/w/cpp/language/initialization
- cppreference: Fundamental types
  - https://en.cppreference.com/w/cpp/language/types
- cppreference: `static_cast`
  - https://en.cppreference.com/w/cpp/language/static_cast
- cppreference: `sizeof`
  - https://en.cppreference.com/w/cpp/language/sizeof
- C++ Core Guidelines: ES.40, ES.41, ES.43, ES.46, ES.103, and ES.104
  - https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines
- CMake command documentation
  - https://cmake.org/cmake/help/latest/
- Microsoft Learn MSVC compiler options
  - https://learn.microsoft.com/cpp/build/reference/compiler-options-listed-by-category
