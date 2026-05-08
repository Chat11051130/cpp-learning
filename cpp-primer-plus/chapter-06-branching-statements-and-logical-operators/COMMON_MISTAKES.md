# Chapter 6: Branching Statements and Logical Operators Common Mistakes

## Mistake 1: Memorizing Syntax Without Mechanism

- Why it happens: 只记住写法，没有问编译器和运行时分别做什么。
- Rule violated: 每个概念必须连接到可运行代码和错误类型。
- Fix: 写一个最小示例，标出类型、对象、生命周期和输出。
- Recognition: 你能写代码，但解释不了为什么这样写。

## Mistake 2: Confusing Initialization and Assignment

- Why it happens: 两者看起来都让变量有值。
- Rule violated: 初始化创建对象，赋值修改已有对象。
- Fix: 在笔记中标出对象生命周期开始的那一行。
- Recognition: 你无法判断构造函数还是赋值运算符会被调用。

## Mistake 3: Ignoring Ownership and Lifetime

- Why it happens: 小程序输出正确时，生命周期风险不明显。
- Rule violated: 指针和引用不能比被访问对象活得更久。
- Fix: 优先使用标准库容器、值语义和 RAII。
- Recognition: 代码保存了地址或引用，但没有说明对象由谁拥有。

## Mistake 4: Reading Only the Final Error

- Why it happens: 编译器输出很长，容易只看最后一行。
- Rule violated: 从第一条真实错误开始修复。
- Fix: 先定位第一个源文件位置，再处理后续连锁错误。
- Recognition: 修复一个后面的错误后，新的错误数量没有减少。

## Mistake 5: Treating Library Abstractions as Magic

- Why it happens: `std::vector`、`std::string`、智能指针隐藏了很多细节。
- Rule violated: 标准库抽象仍然遵守类型、生命周期、迭代器失效和所有权规则。
- Fix: 查清楚对象是否复制、移动、重新分配或释放资源。
- Recognition: 容器大小、迭代器有效性或对象析构时机与你预期不一致。
