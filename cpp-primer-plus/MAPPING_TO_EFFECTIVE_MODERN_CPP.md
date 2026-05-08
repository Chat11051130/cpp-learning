# Mapping to Effective Modern C++

| C++ Primer Plus chapter | Related Effective Modern C++ items | Why |
| --- | --- | --- |
| Chapter 3 data types | Item 1, 2, 3, 4, 5, 6, 8, 10 | `auto`、`decltype`、`nullptr` 和 scoped enum 强化现代类型使用 |
| Chapter 4 pointers and dynamic storage | Item 8, 18, 19, 20, 21 | 用智能指针表达更安全的所有权 |
| Chapter 7 functions | Item 1, 2, 3, 5, 25, 41 | 函数接口涉及类型推导、返回值和参数传递 |
| Chapter 8 references and templates | Item 1, 24, 25, 26, 27, 28, 30 | universal reference、forward 和 reference collapsing 是泛型函数核心机制 |
| Chapter 9 memory model and namespaces | Item 9, 22 | alias 和 Pimpl 帮助控制声明、定义和构建依赖 |
| Chapter 10 objects and classes | Item 16, 17 | const 成员函数和特殊成员函数属于对象模型基础 |
| Chapter 11 operator overloading | Item 7, 11, 17 | 初始化、删除函数和特殊成员函数影响类行为 |
| Chapter 12 dynamic memory in classes | Item 17, 18, 19, 20, 21, 22, 23, 29 | Rule of Three/Five/Zero、智能指针和移动语义共同处理 ownership |
| Chapter 13 inheritance | Item 12, 17 | `override`、virtual destructor 和 object slicing 关系到多态安全 |
| Chapter 14 templates and code reuse | Item 1, 9, 24, 28, 30 | 模板推导、alias 和 reference collapsing 支撑泛型代码 |
| Chapter 16 STL | Item 5, 13, 31, 32, 33, 34, 42 | `auto`、`const_iterator`、lambda 和 emplace 是现代 STL 使用习惯 |
| Chapter 18 C++11 | Item 1-42 | 这是现代 C++ 转换总章，应该回看全部 Effective Modern C++ 条目 |
