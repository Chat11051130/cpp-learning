# C++ 主题速查表

生成实际速查表时，替换标题、范围、表格和示例。保持文档适合快速检索，不要扩展成完整教程。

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

- [0. 范围](#0-范围)
- [1. 核心心智模型](#1-核心心智模型)
- [2. 一句话概念图](#2-一句话概念图)
- [3. 语法与 API 速查](#3-语法与-api-速查)
- [4. 编译期与链接期行为](#4-编译期与链接期行为)
- [5. 运行期行为](#5-运行期行为)
- [6. 对象、所有权与生命周期规则](#6-对象所有权与生命周期规则)
- [7. 相似概念对比](#7-相似概念对比)
- [8. 常见错误诊断](#8-常见错误诊断)
- [9. 工程使用场景](#9-工程使用场景)
- [10. 最小安全模板](#10-最小安全模板)
- [11. 工具链命令](#11-工具链命令)
- [12. 调试检查表](#12-调试检查表)
- [13. 需要回到完整指南复习的内容](#13-需要回到完整指南复习的内容)
- [14. 官方文档](#14-官方文档)

很短的速查表可以省略目录；保留目录时必须与实际章节一致。

## 0. 范围

说明覆盖主题、适用场景、明确不覆盖的内容，以及是否由完整学习指南压缩而来。

## 1. 核心心智模型

用少量句子给出能够预测行为的核心模型。

## 2. 一句话概念图

| Concept | One-Sentence Rule | Layer |
| --- | --- | --- |
| replace | 用一句话说明精确规则 | syntax / compile / link / runtime / lifetime / toolchain |

## 3. 语法与 API 速查

| Syntax / API | Purpose | Input | Result / Effect | Risk |
| --- | --- | --- | --- | --- |
| replace | 替换 | 替换 | 替换 | 替换 |

## 4. 编译期与链接期行为

| Case | Compile-Time Behavior | Link-Time Behavior | Diagnostic |
| --- | --- | --- | --- |
| replace | 替换 | 替换 | 替换 |

## 5. 运行期行为

| Case | Runtime Behavior | Why | Risk |
| --- | --- | --- | --- |
| replace | 替换 | 替换 | 替换 |

## 6. 对象、所有权与生命周期规则

| Pattern | Objects | Owner | Lifetime | Copy / Move / Destruction |
| --- | --- | --- | --- | --- |
| replace | 替换 | 替换 | 替换 | 替换 |

## 7. 相似概念对比

使用 `assets/comparison-table-template.md`。

## 8. 常见错误诊断

使用 `assets/error-table-template.md`。每项必须包含错误代码、类别、违反规则、原因、修正和以后识别方法。

## 9. 工程使用场景

| Scenario | Practical Rule | Failure Risk | Full-Guide Topic |
| --- | --- | --- | --- |
| replace | 替换 | 替换 | 替换 |

## 10. 最小安全模板

使用 `assets/minimal-code-template.md`。只保留当前主题所需代码。

## 11. 工具链命令

至少按主题覆盖适用的 CMake/build 命令、compiler flags、sanitizer 命令和 debugger 命令；无法验证的版本敏感内容标为 `Verification Needed`。

| Category | Command / Flag | Purpose | Verification |
| --- | --- | --- | --- |
| build / compiler / sanitizer / debugger | replace | 替换为准确用途 | verified / Verification Needed |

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

## 12. 调试检查表

- 先判断问题属于 preprocessing、compile、link、runtime、undefined behavior、logic、CMake 还是 toolchain。
- 从第一条真实诊断开始。
- 画出对象、所有者、别名和生命周期。
- 检查声明、定义、链接关系和构建目标。
- 检查 compiler warnings、sanitizer diagnostics 和 debugger observations。
- 检查编译器、标准库、生成器和平台版本。

## 13. 需要回到完整指南复习的内容

列出不能在速查表中展开的机制，并指向 `cpp-learning-guide-writer`。

## 14. 官方文档

列出权威来源、阅读重点和所有 `Verification Needed` 项。
