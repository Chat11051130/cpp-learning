# Chapter 8: Adventures in Functions Key Concepts

        ## Concise Concept List

        - `inline`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `reference`: 引用是已经绑定对象的别名，不能重新绑定，常用于避免拷贝。
- `reference parameter`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `const reference`: 既避免拷贝，又承诺不通过该引用修改对象。
- `default argument`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。
- `overload`: 同名函数根据参数列表由编译器选择；选择规则比直觉更严格。
- `function template`: 编译器按使用点生成具体函数，错误常出现在实例化时。
- `template instantiation`: 在代码中它不是孤立术语，要同时观察语法、类型检查、运行时状态和生命周期影响。

        ## Operational Notes

        - 看到一个名字，先问它是声明、定义、对象、函数还是类型。
        - 看到一个表达式，先问它在编译期如何确定类型，在运行时是否读取或修改对象。
        - 看到一次资源获取，先问释放动作由谁负责，是否能用 RAII 表达。

        ## Why This Matters in Code

        本章概念会直接影响你能否读懂编译器报错、判断对象是否还活着、判断一次调用是不是拷贝、移动或别名访问。把术语落到小程序里，才算真正掌握。
