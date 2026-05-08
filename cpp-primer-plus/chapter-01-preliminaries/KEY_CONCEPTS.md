# Chapter 1: Preliminaries Key Concepts

        ## Concise Concept List

        - `C++`: 既支持贴近硬件的控制，也支持面向对象和泛型抽象；强项来自对类型、生命周期和构建模型的显式控制。
- `procedural programming`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `object-oriented programming`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `generic programming`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `portability`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `standard`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `source file`: 编译器真正处理的是源文件；一个项目通常由多个翻译单元共同组成。
- `compilation`: 编译阶段做语法分析、类型检查和代码生成，输出 object file。
- `linking`: 链接阶段把多个 object file 和库中的符号连接起来，生成 executable。
- `executable`: 可执行文件是操作系统能加载运行的结果，不等同于源代码本身。

        ## Operational Notes

        - 看到一个名字，先问它是声明、定义、对象、函数还是类型。
        - 看到一个表达式，先问它在编译期如何确定类型，在运行时是否读取或修改对象。
        - 看到一次资源获取，先问释放动作由谁负责，是否能用 RAII 表达。

        ## Why This Matters in Code

        本章概念会直接影响你能否读懂编译器报错、判断对象是否还活着、判断一次调用是不是拷贝、移动或别名访问。把术语落到小程序里，才算真正掌握。
