# C++ Source Policy

Use this policy before making claims about the C++ language, standard library, compiler behavior, build systems, testing, debugging, packages, frameworks, platforms, career direction, or project selection.

## Source Order

1. Inspect the current repository, configuration, compiler output, tests, and local reference material.
2. Identify which claims are language rules, implementation behavior, library/API behavior, tool behavior, or project convention.
3. Consult the most authoritative current source for each claim.
4. Cross-check version-sensitive claims against the actual compiler/tool version when possible.
5. Prefer a narrow verified claim over a broad memory-based claim.
6. Record the sources used in the final response.

Prefer official documentation over blogs. Use local project materials first when they define the learner's current path, but do not treat local notes as more authoritative than current official documentation for version-sensitive topics.

## Preferred Sources

Use these sources according to topic:

1. ISO C++ information and standard-status context: `https://isocpp.org/`.
2. C++ language and standard-library reference: `https://en.cppreference.com/`.
3. C++ Core Guidelines: `https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines`.
4. Microsoft MSVC and Windows tooling: `https://learn.microsoft.com/cpp/`.
5. CMake: `https://cmake.org/cmake/help/latest/`.
6. GCC: `https://gcc.gnu.org/onlinedocs/`.
7. Clang and LLVM: `https://clang.llvm.org/docs/` and `https://llvm.org/docs/`.
8. GoogleTest: `https://google.github.io/googletest/`.
9. Catch2: `https://catch2-temp.readthedocs.io/`.
10. vcpkg: `https://learn.microsoft.com/vcpkg/`.
11. Conan: `https://docs.conan.io/`.
12. Qt: `https://doc.qt.io/`.
13. Boost: `https://www.boost.org/doc/`.
14. Unreal Engine: `https://dev.epicgames.com/documentation/`.
15. ROS 2: `https://docs.ros.org/`.
16. Valgrind: `https://valgrind.org/docs/`.

Use local books and existing notes as supporting material, not as the final authority for current or version-sensitive behavior.

## Claims That Require Current Verification

Verify before writing definitive claims about:

- Current C++ standard status and published or draft features.
- Compiler feature support and defect fixes.
- MSVC language modes, warning behavior, conformance switches, sanitizer support, debugging tools, and platform-specific behavior.
- GCC and Clang flags, warnings, sanitizers, extensions, ABI behavior, and version support.
- CMake commands, policies, generators, presets, cache behavior, and minimum-version requirements.
- Standard-library API availability and implementation-specific behavior.
- GoogleTest, Catch2, CTest, and other testing APIs.
- vcpkg, Conan, and package-manager behavior.
- Qt, Boost, Unreal Engine, ROS 2, and other framework APIs.
- LLVM, debugger, profiler, sanitizer, and Valgrind behavior.
- Career direction, ecosystem recommendations, project selection, and tool adoption.

## Boundary Rules

- Treat the C++ standard rule separately from a compiler diagnostic.
- Treat undefined behavior separately from implementation-defined, unspecified, and erroneous behavior.
- Treat compile-time behavior separately from link-time and runtime behavior.
- Treat CMake configuration separately from the compiler and linker it invokes.
- Treat cppreference as a high-quality reference, not the ISO standard text itself.
- Do not infer cross-platform behavior from one MSVC result.
- Do not present one compiler extension as portable C++.

## Uncertainty Rule

If the required official or authoritative documentation cannot be accessed, or the local version cannot be tested, mark the claim:

```txt
Verification Needed
```

State:

- What was not verified.
- Which source should be checked.
- Which compiler, library, platform, or tool version may change the result.
- Whether the unverified point affects code correctness, portability, safety, or only tooling.

Never convert an unverified version-sensitive claim into `PASS`.
