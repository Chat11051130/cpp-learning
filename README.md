# C++ Learning

这个仓库是一个按章节推进的 C++ 学习工作台。它以 `C++ Primer Plus` 作为主线，用它建立从基础语法、函数、内存、类、继承、STL 到 C++11 的完整路径；再用 `Effective Modern C++` 作为现代 C++ 强化路径，把 `auto`、智能指针、移动语义、lambda、并发和更安全的接口设计接回每个基础概念。

学习这个仓库时，重点不是读完 Markdown，而是每章都写、改、编译、运行和调试。C++ 要求你同时理解编译期行为、运行期行为、内存、生命周期、所有权和链接，因为这些层次共同决定程序是否真的正确。

## Build and Run

```bash
cmake -S . -B build
cmake --build build
./build/path/to/executable
```

你也可以只构建一个目标：

```bash
cmake --build build --target chapter_01_preliminaries
cmake --build build --target emcpp_item_01_template_type_deduction
cmake --build build --target project_00_toolchain_check
```

## How to Study Each Chapter

每个 `cpp-primer-plus/chapter-*` 目录都有 `GUIDE.md`、`KEY_CONCEPTS.md`、`MECHANISM.md`、`EXERCISES.md`、`COMMON_MISTAKES.md` 和一个可编译项目。建议顺序是：先读结论，再运行项目，再改代码，最后补笔记。

## How to Use Projects

`projects/` 目录是跨章节实验室，用来把多个概念合在一起练。章节项目偏小，实验室项目偏综合。不要只运行一次，至少做一次错误注入和一次修复。

## When to Ask GPT

当你能指出具体代码行、错误类别或机制疑问时，再问 GPT：例如“这里为什么是链接错误而不是编译错误”，“这个引用会不会悬空”，“这个函数调用是拷贝还是移动”。这样得到的解释会更深。

## Learning Rule

任何概念都要追问：语法是什么，编译器检查什么，运行时发生什么，对象在哪里，谁拥有它，何时构造，何时析构，是否涉及链接。
