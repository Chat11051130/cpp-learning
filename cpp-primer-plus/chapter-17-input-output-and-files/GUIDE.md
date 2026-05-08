# Chapter 17: Input, Output, and Files

        ## Learning Goal

        理解 stream 抽象、缓冲、格式化、状态位、文件模式、随机访问和字符串流。

        ## Clear Conclusion

        本章的结论是：I/O 失败常常不会抛异常，必须主动检查 stream state 才能知道程序读到了什么。 学习时不要只背语法，要能说清楚编译器检查什么、运行时执行什么、对象在哪里、生命周期从哪里开始到哪里结束。

        ## What Problem This Chapter Solves

        I/O 失败常常不会抛异常，必须主动检查 stream state 才能知道程序读到了什么。

        ## Concepts to Master

        - `stream`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `buffer`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `formatting`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `stream state`: 流对象记录 good、eof、fail、bad 等状态；输入失败后必须处理状态。
- `file input`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `file output`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `file mode`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `random access`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `stringstream`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。

        ## What to Write by Hand

        - 写一个能编译运行的最小程序，并能解释每个声明和表达式。
        - 为本章每个核心概念写一个 20 到 60 行的小实验。
        - 故意制造一个相关错误，记录错误类别和修复方式。

        ## What Not to Memorize Blindly

        不要孤立背关键字、函数名或运算符优先级。优先记住对象是否被创建、是否被复制、谁拥有资源、编译器根据什么规则选择类型或函数。

        ## Connection to Later C++ Topics

        关联的现代 C++ 强化路径：先以 C++ Primer Plus 为主，后续章节会自然连接到 Effective Modern C++。

        ## When to Revisit

        当你在后续章节遇到编译错误、链接错误、悬空引用、拷贝/移动混乱、重载选择意外或资源释放问题时，回到本章重新画出对象和控制流。

        ## Relation to JavaScript and TypeScript

        JS/TS 更常把模块、对象和内存管理隐藏在运行时或工具链后面；C++ 要求你直接理解类型检查、链接、对象布局和析构时机。类比可以帮助入门，但不要把 C++ 引用当成 JS 对象引用，也不要把模板当成 TS 泛型的运行时版本。
