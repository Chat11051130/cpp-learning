# Project Guide

这个仓库分阶段学习。主线来自 `C++ Primer Plus`，现代强化来自 `Effective Modern C++`。每个阶段都要配合项目练习，避免只读不写。

| Phase | Main chapters | Modern C++ reinforcement | Main ability |
| --- | --- | --- | --- |
| Beginner foundation | Chapter 1-3 | Item 1-6, Item 8, Item 10 | 能解释程序入口、基本类型、构建流程和类型推导 |
| Function and memory | Chapter 4-9 | Item 18-22, Item 23-30 | 能分析指针、引用、函数调用、存储期和链接 |
| Object model | Chapter 10-11 | Item 7, Item 11-17 | 能设计类接口并理解构造、析构、重载和转换 |
| Dynamic memory and RAII | Chapter 12 | Item 17-22, Item 29 | 能写出资源安全的类，并理解 Rule of Zero |
| Inheritance and polymorphism | Chapter 13-15 | Item 12, Item 14, Item 17 | 能判断何时使用继承、虚函数、异常和 cast |
| Templates and STL | Chapter 14, Chapter 16 | Item 1, Item 5, Item 13, Item 31-34, Item 42 | 能使用容器、算法、模板和 lambda 表达通用代码 |
| Modern C++ | Chapter 18 | Item 1-34, Item 41-42 | 能把旧机制转化为现代 C++ 习惯 |
| Concurrency | Chapter 18 plus projects | Item 35-40 | 能区分任务、线程、future、atomic 和 volatile |

## Recommended Order

先完成 Chapter 1-8，再做 `projects/00` 到 `projects/03`。学完 Chapter 9-12 后做 RAII 和 copy/move 实验。学完 Chapter 13-16 后做 STL、模板和文件 I/O。最后集中学习 Effective Modern C++ 的移动语义、lambda 和并发条目。

## Chapters Requiring Special Attention

Chapter 4、7、8、9、12、13、16、18 最容易影响长期能力。它们分别对应指针/动态存储、函数接口、引用/模板、链接模型、资源管理、多态、STL 和现代 C++。

## Avoid Passive Reading

每读完一个概念，必须写一个小程序；每个小程序至少改错一次。读懂不等于会用，能解释错误才说明机制真的进入脑子。

## Revisit Strategy

写完项目后回看章节笔记，把原先“看懂”的地方改写成“我能解释编译期、运行期、内存和生命周期”的形式。
