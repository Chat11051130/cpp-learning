# Chapter 11: Working with Classes Key Concepts

        ## Concise Concept List

        - `operator overloading`: 把运算符写法映射到函数调用，不能改变内置优先级和求值规则。
- `friend function`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `member operator`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `non-member operator`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `conversion constructor`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `conversion function`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `implicit conversion`: 编译器自动插入的转换，能让接口方便，也能制造意外调用。

        ## Operational Notes

        - 看到一个名字，先问它是声明、定义、对象、函数还是类型。
        - 看到一个表达式，先问它在编译期如何确定类型，在运行时是否读取或修改对象。
        - 看到一次资源获取，先问释放动作由谁负责，是否能用 RAII 表达。

        ## Why This Matters in Code

        本章概念会直接影响你能否读懂编译器报错、判断对象是否还活着、判断一次调用是不是拷贝、移动或别名访问。把术语落到小程序里，才算真正掌握。
