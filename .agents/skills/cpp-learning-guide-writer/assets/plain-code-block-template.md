# Plain Markdown Code Block Template

Use these patterns for every major C++ source example, CMake example, terminal command, expected output, compiler diagnostic, linker diagnostic, sanitizer output, configuration example, JSON, YAML, Markdown, and text model example.

Do not wrap examples in custom HTML. Do not use custom CSS presentation requirements. Do not use raw HTML `<pre><code>`. Put a short normal Markdown label immediately before each fenced block. The opening fence must contain only the language identifier.

Use real paths only when the file exists in the repository and appears in the nearest relevant structure. Otherwise use `Snippet:` or `Template:`.

## Conceptual C++ Snippet

**Snippet:** automatic object lifetime

```cpp
#include <iostream>

int main() {
    const int score = 42;
    std::cout << score << '\n';
}
```

## Real C++ Practice File

Show the matching structure near a real path and verify the file before delivery.

**Structure:**

```txt
src/
  main.cpp
```

**File:** `src/main.cpp`

```cpp
#include <iostream>

int main() {
    std::cout << "C++ learning project is configured.\n";
    return 0;
}
```

## CMake File

**Template:** minimal CMake target

```cmake
cmake_minimum_required(VERSION 3.25)

project(lifetime_practice LANGUAGES CXX)

add_executable(lifetime_practice
    exercises/object-lifetime/automatic-lifetime.cpp
)

target_compile_features(lifetime_practice PRIVATE cxx_std_20)
```

## Terminal Command

**Terminal:**

```bash
cmake --preset msvc-debug
cmake --build --preset msvc-debug
ctest --preset msvc-debug
```

## Expected Output

**Output:**

```txt
constructed
destroyed
```

## Compiler Error Output

**Error:** compiler

```txt
error C3892: 'value': you cannot assign to a variable that is const
```

## Linker Error Output

**Error:** linker

```txt
error LNK2019: unresolved external symbol
```

## Sanitizer Output

**Error:** sanitizer

```txt
ERROR: AddressSanitizer: heap-use-after-free
```
