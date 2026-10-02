This repository is for modern C++ learning.

Use `cpp-learning-guide-writer` when creating full teaching-oriented C++ learning guides.
Use `cpp-cheatsheet-writer` when creating standalone C++ cheatsheets and quick references.

Do not merge cheatsheets into learning guides.
Do not expand cheatsheets into full tutorials.
Do not embed standalone cheatsheets inside learning guides unless the user explicitly asks for an additional cheatsheet section.

All C++ learning materials generated in this repository must be written in English.
All skill instructions, templates, references, headings, section names, table headers, prose, code comments, commands, outputs, diagnostics, and final responses for C++ learning work must be English.
Do not use Chinese characters in generated C++ learning materials unless the user explicitly asks for translation work.

The project runs in CLion on Windows with CMake and the MSVC compiler toolchain.

Use official documentation and authoritative references first:
1. ISO C++ information from isocpp.org
2. cppreference
3. C++ Core Guidelines
4. Microsoft MSVC documentation
5. CMake official documentation
6. GCC and Clang documentation when cross-compiler behavior matters
7. GoogleTest / Catch2 documentation for testing
8. vcpkg / Conan documentation for package management
9. Qt / Boost / Unreal Engine / ROS 2 documentation for framework-specific topics

Do not rely only on model memory for C++ standards, compiler behavior, CMake behavior, library APIs, testing tools, package managers, frameworks, or career/project direction.

Generated code examples, commands, outputs, diagnostics, and configuration examples must use plain Markdown fenced code blocks with a short Markdown label before each block.
Do not wrap code examples in custom HTML presentation wrappers, custom CSS presentation rules, or raw HTML `<pre><code>` blocks.

Code, identifiers, filenames, commands, compiler flags, API names, raw errors, terminal output, and code comments must be English.
Source-code blocks and source-code comments must not contain Chinese characters.
