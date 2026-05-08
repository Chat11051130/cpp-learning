# Build Guide

C++ 构建不是直接把 `.cpp` 变成程序那么简单。典型流程是 preprocessing、compilation、assembling、linking。

## Pipeline

1. preprocessing：处理 `#include`、宏和条件编译，生成编译器真正看到的文本。
2. compilation：做语法分析、类型检查和优化，生成汇编或中间表示。
3. assembling：把汇编转成 object file。
4. linking：解析符号，把多个 object file 和库连接成 executable。

## Core Terms

`.cpp` 文件通常放定义和实现；`.hpp` 或 `.h` 文件通常放声明、类型定义和模板实现。object file 是单个翻译单元编译后的结果。static library 是 object file 的集合。link error 通常表示声明看见了，但定义没被正确连接，或者同一个定义出现了多次。

CMake 不是编译器，它生成构建系统并描述 targets。`build/` 应该和源码分离，这样生成文件、缓存和中间产物不会污染源目录。Debug build 便于调试，Release build 更重视优化。

## Common Commands

```bash
cmake -S . -B build
cmake --build build
./build/path/to/executable
```

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
```
