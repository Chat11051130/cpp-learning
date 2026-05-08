# Chapter 11: Working with Classes

        ## Learning Goal

        学习让自定义类型像内置类型一样使用，同时警惕隐式转换和运算符滥用。

        ## Clear Conclusion

        本章的结论是：运算符重载改变的是函数调用形式；真正要控制的是可读性、语义一致性和转换边界。 学习时不要只背语法，要能说清楚编译器检查什么、运行时执行什么、对象在哪里、生命周期从哪里开始到哪里结束。

        ## What Problem This Chapter Solves

        运算符重载改变的是函数调用形式；真正要控制的是可读性、语义一致性和转换边界。

        ## Concepts to Master

        - `operator overloading`: 把运算符写法映射到函数调用，不能改变内置优先级和求值规则。
- `friend function`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `member operator`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `non-member operator`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `conversion constructor`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `conversion function`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `implicit conversion`: 编译器自动插入的转换，能让接口方便，也能制造意外调用。

        ## What to Write by Hand

        - 写一个能编译运行的最小程序，并能解释每个声明和表达式。
        - 为本章每个核心概念写一个 20 到 60 行的小实验。
        - 故意制造一个相关错误，记录错误类别和修复方式。

        ## What Not to Memorize Blindly

        不要孤立背关键字、函数名或运算符优先级。优先记住对象是否被创建、是否被复制、谁拥有资源、编译器根据什么规则选择类型或函数。

        ## Connection to Later C++ Topics

        关联的现代 C++ 强化路径：Item 7, Item 11, Item 17

        ## When to Revisit

        当你在后续章节遇到编译错误、链接错误、悬空引用、拷贝/移动混乱、重载选择意外或资源释放问题时，回到本章重新画出对象和控制流。

        ## Relation to JavaScript and TypeScript

        JS/TS 更常把模块、对象和内存管理隐藏在运行时或工具链后面；C++ 要求你直接理解类型检查、链接、对象布局和析构时机。类比可以帮助入门，但不要把 C++ 引用当成 JS 对象引用，也不要把模板当成 TS 泛型的运行时版本。
