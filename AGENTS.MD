This repository is for modern C++ learning.

Use `cpp-learning-guide-writer` when creating full teaching-oriented C++ learning guides.
Use `cpp-cheatsheet-writer` when creating standalone C++ cheatsheets and quick references.

Do not merge cheatsheets into learning guides.
Do not expand cheatsheets into full tutorials.
Do not use learning guides as quick-reference documents unless the user explicitly asks for a guide with an extra cheatsheet section.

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

Generated code examples must use the mandatory macOS-style title bar followed by Markdown fenced code blocks.
Do not put source code inside raw HTML `<pre><code>`.

Guide and cheatsheet body text should be Chinese.
Code, identifiers, filenames, commands, compiler flags, API names, raw errors, and code comments must be English.
Source-code blocks and source-code comments must not contain Chinese characters.
