# C++ Fundamental

这是一个面向 CLion、CMake 和 MSVC 的现代 C++20 学习项目。

## 环境

- Windows
- CLion
- CMake 3.25+
- Visual Studio 2026 / MSVC toolchain
- 由 CLion 提供或配置的 Ninja

## 配置

在 CLion Toolchains 中选择已安装的 Visual Studio 2026 / MSVC toolchain，然后使用 `CLion MSVC Debug` 或 `CLion MSVC Release` preset。

普通 PowerShell 中如果 `Ninja` 或 `cl.exe` 不在 `PATH`，命令行验证可能失败；这不能证明 CMake 项目文件有误。本最小配置不需要安装依赖。
