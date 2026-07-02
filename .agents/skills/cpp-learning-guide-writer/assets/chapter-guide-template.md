# C++ 第 N 章：具体章节名称

生成实际章节时，替换章节编号、名称、路径、术语、代码和所有占位内容。目录、H1、代码定位索引、真实文件路径和最终文件清单必须一致。

<style>
.macos-code-window {
  overflow: hidden;
  margin: 16px 0;
  border: 1px solid #30363d;
  border-radius: 12px;
  background: #0d1117;
}

.macos-code-titlebar {
  display: flex;
  align-items: center;
  gap: 8px;
  min-height: 36px;
  padding: 0 12px;
  border-bottom: 1px solid #30363d;
  background: #161b22;
}

.macos-code-dot {
  display: inline-block;
  width: 12px;
  height: 12px;
  flex: 0 0 auto;
  border-radius: 999px;
}

.macos-code-dot-red { background: #ff5f57; }
.macos-code-dot-yellow { background: #ffbd2e; }
.macos-code-dot-green { background: #28c840; }

.macos-code-title {
  margin-left: 8px;
  color: #c9d1d9;
  font-family: ui-monospace, SFMono-Regular, Menlo, Monaco, Consolas, monospace;
  font-size: 13px;
}

.macos-code-titlebar + pre {
  overflow-x: auto;
  margin: 0;
  padding: 16px;
  border-radius: 0 0 12px 12px;
  background: transparent;
}

.macos-code-titlebar + pre code {
  font-family: ui-monospace, SFMono-Regular, Menlo, Monaco, Consolas, monospace;
  font-size: 14px;
}
</style>

## 目录

- [0. 文件定位](#0-文件定位)
- [1. 为什么要学习本章](#1-为什么要学习本章)
- [2. 前置概念](#2-前置概念)
- [3. 学习目标](#3-学习目标)
- [4. 推荐学习顺序](#4-推荐学习顺序)
- [5. 核心术语表](#5-核心术语表)
- [6. 底层模型](#6-底层模型)
- [7. 推荐目录结构](#7-推荐目录结构)
- [8. 编译与运行方式](#8-编译与运行方式)
- [9. 分节教学与练习](#9-分节教学与练习)
  - [9.1 第一个核心机制](#section-9-1)
  - [9.2 第二个核心机制](#section-9-2)
- [10. API、语法与工具索引](#10-api语法与工具索引)
- [11. 常见错误表](#11-常见错误表)
- [12. 最终小项目](#12-最终小项目)
  - [项目目标](#项目目标)
  - [项目结构](#项目结构)
  - [完整代码](#完整代码)
  - [运行与验证](#运行与验证)
- [13. 速查表使用说明](#13-速查表使用说明)
- [14. 最终文件清单](#14-最终文件清单)
- [15. 如何转换成个人笔记](#15-如何转换成个人笔记)
- [16. 必须能回答的问题](#16-必须能回答的问题)
- [17. 最终记忆模型](#17-最终记忆模型)
- [18. 官方文档阅读清单](#18-官方文档阅读清单)

## 本章代码定位索引

| 学习目标 | 文件或片段 | 类型 | 章节 |
| --- | --- | --- | --- |
| 替换为实际目标 | `Snippet: replace with a mechanism-specific label` | 概念片段 | 9.1 |
| 替换为实际目标 | `Template: replace with a verified real path` | 模板占位 | 9.2 |

## 0. 文件定位

说明本章在学习路径中的位置、目标文件、适用阶段、前后关系和不覆盖的边界。

## 1. 为什么要学习本章

解释本章解决的具体理解障碍、错误模式和工程问题。

## 2. 前置概念

列出必要前置概念，并说明每项为什么必要。

## 3. 学习目标

用可验证的能力描述学习结果：解释、预测、编译、调试、分析对象、判断所有权和识别错误。

## 4. 推荐学习顺序

给出从源代码、编译期、链接期到运行期和生命周期的学习顺序，并解释排序理由。

## 5. 核心术语表

| Term | 中文说明 | Layer | Why It Matters |
| --- | --- | --- | --- |
| example term | 替换为精确定义 | syntax / compile time / link time / runtime / lifetime / toolchain | 替换为本章作用 |

## 6. 底层模型

建立与本章直接相关的模型，例如：

<div class="macos-code-window">
  <div class="macos-code-titlebar">
    <span class="macos-code-dot macos-code-dot-red"></span>
    <span class="macos-code-dot macos-code-dot-yellow"></span>
    <span class="macos-code-dot macos-code-dot-green"></span>
    <span class="macos-code-title">Snippet: compilation and lifetime model</span>
  </div>

```txt
source file
  -> preprocessing
  -> translation unit
  -> parsing and type checking
  -> object file
  -> linking
  -> executable
  -> runtime objects and lifetimes
```
</div>

## 7. 推荐目录结构

区分真实项目结构、文档结构、概念片段和最终小项目结构。真实路径必须存在；不存在的示例必须标为 `Snippet:` 或 `Template:`。

## 8. 编译与运行方式

<div class="macos-code-window">
  <div class="macos-code-titlebar">
    <span class="macos-code-dot macos-code-dot-red"></span>
    <span class="macos-code-dot macos-code-dot-yellow"></span>
    <span class="macos-code-dot macos-code-dot-green"></span>
    <span class="macos-code-title">Terminal</span>
  </div>

```bash
cmake --preset msvc-debug
cmake --build --preset msvc-debug
ctest --preset msvc-debug
```
</div>

说明工具链环境、目标名称、预期入口和失败诊断方法。

## 9. 分节教学与练习

<a id="section-9-1"></a>

### 9.1 第一个核心机制

**结论：**

写出只能用于本节的具体结论。

**本节解决的问题：**

说明需要预测或解释的具体行为。

**技术意义：**

说明该机制解决的语言或工程问题。

**边界：**

区分语法、预处理、编译期、翻译单元、链接期、运行期、对象模型、内存模型、类型系统和工具链中实际相关的层。

**底层机制：**

追踪具体类型、表达式、符号、对象、存储、所有权和生命周期。

**示例代码：**

<div class="macos-code-window">
  <div class="macos-code-titlebar">
    <span class="macos-code-dot macos-code-dot-red"></span>
    <span class="macos-code-dot macos-code-dot-yellow"></span>
    <span class="macos-code-dot macos-code-dot-green"></span>
    <span class="macos-code-title">Snippet: replace with the actual concept</span>
  </div>

```cpp
#include <iostream>

int main() {
    const int value = 42;
    std::cout << value << '\n';
}
```
</div>

**逐行解释：**

解释每一条机制关键语句。

**编译期过程：**

说明名字查找、类型检查、重载决议、模板实例化或常量求值。

**链接过程：**

若相关，说明符号、定义和目标连接关系；不相关时明确说明。

**运行期过程：**

按顺序说明控制流和副作用。

**对象生命周期与所有权：**

列出对象、存储期、生命周期起止、所有者、别名以及析构顺序。

**复制、移动、分配与销毁：**

若相关，解释每次复制、移动、分配和销毁；不相关时明确说明。

**为什么会得到这个结果：**

把机制过程与具体输出或诊断连接起来。

**对比情况：**

提供能改变结果的最小对比，并解释改变发生在哪一层。

**常见错误、违反规则与修正：**

给出错误代码、错误类别、精确规则、原因、修正版本和以后识别方法。

**与真实项目的关系：**

说明该问题在接口、资源管理、构建、测试或调试中的表现。

**最终记忆模型：**

用一句可用于预测代码行为的规则收束本节。

<a id="section-9-2"></a>

### 9.2 第二个核心机制

按 9.1 的结构写另一条独立、可验证、与本节实际代码绑定的机制证据链。不得复制通用段落填充标签。

## 10. API、语法与工具索引

| Syntax / API / Tool | Layer | Meaning | Common Mistake |
| --- | --- | --- | --- |
| replace | compile time / runtime / build | 替换为精确作用 | 替换为实际误用 |

## 11. 常见错误表

| Wrong Code | Error Type | Violated Rule | Why It Fails | Correction | Recognition |
| --- | --- | --- | --- | --- | --- |
| `replace` | compile / link / runtime / UB / sanitizer / static analysis / CMake / tooling | 替换 | 替换 | 替换 | 替换 |

## 12. 最终小项目

最终小项目只用于整合本章机制，不替代前面的分节教学。

### 项目目标

说明目标以及它整合的已讲解机制。

### 项目结构

列出经过本地验证的真实路径。

### 完整代码

为每个真实文件提供完整代码，并保持 title bar、结构和最终文件清单一致。

### 运行与验证

提供构建、运行、测试、预期输出、核心执行流程和常见失败。

## 13. 速查表使用说明

说明本章何时需要独立速查表，并指向 `cpp-cheatsheet-writer`。除非用户明确要求，不在本指南中嵌入完整速查表。

## 14. 最终文件清单

| File | Role | Status |
| --- | --- | --- |
| `Template: replace with the real guide path` | 本章指南 | 生成时替换 |
| `Template: replace with a verified practice path` | 真实练习 | 生成时替换 |

不要把概念 `Snippet:`、`Template:`、只读参考资料或未创建路径列为真实文件。

## 15. 如何转换成个人笔记

说明如何整理规则、对象表、生命周期图、符号表、错误表和验证命令。

## 16. 必须能回答的问题

列出覆盖编译期、链接期、运行期、生命周期、所有权和工具链的评估问题。

## 17. 最终记忆模型

总结能够预测行为、输出和错误类别的核心模型。

## 18. 官方文档阅读清单

列出权威资料、阅读重点和任何 `Verification Needed` 项。
