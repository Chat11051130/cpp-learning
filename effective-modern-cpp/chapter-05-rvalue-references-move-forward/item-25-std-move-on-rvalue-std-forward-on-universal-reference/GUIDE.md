# Item 25: Use std::move on rvalue references and std::forward on universal references

## Clear Conclusion

右值引用形参传递出去用 `std::move`，universal reference 用 `std::forward`。

## Rule in Plain Chinese

这条规则的核心不是追新语法，而是让类型、所有权、异常保证或并发语义在代码中更明确。

## Problem It Solves

它减少旧式 C++ 中常见的隐式转换、手动资源管理、重复类型书写、悬空引用、错误重载或线程生命周期问题。

## Old-style Habit It Replaces

旧习惯通常依赖裸指针、`0`、`typedef`、省略虚函数检查、手动 `new`、盲目拷贝或手写线程管理。现代写法把意图交给类型系统和标准库表达。

## Compile-time Mechanism

编译器会参与类型推导、重载决议、特殊成员函数生成、`noexcept` 检查、模板实例化或 lambda 闭包类型生成。你应该能预测编译器为什么接受或拒绝一段代码。

## Runtime Mechanism

运行时效果通常体现在对象是否被构造、是否被移动、资源是否释放、虚函数是否动态派发、任务是否异步执行，以及共享状态是否同步。

## Memory and Lifetime Implication

关注对象由谁拥有，引用或指针是否可能悬空，移动后对象是否仍处于有效但未指定状态，闭包捕获是否延长或缩短对象生命。

## Connection Back to C++ Primer Plus

连接 C++ Primer Plus 第 7、8、12、14、18 章：引用、模板、拷贝和移动。
