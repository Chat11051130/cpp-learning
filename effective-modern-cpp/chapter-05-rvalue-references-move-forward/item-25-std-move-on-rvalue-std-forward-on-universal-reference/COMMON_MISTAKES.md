# Item 25: Common Mistakes

## Common Misuse

- 只记住口号，不分析上下文是否满足这条规则。
- 把现代写法当成必然更快，而不是先确认语义是否正确。
- 忽略移动后对象、闭包捕获对象或 shared ownership 的生命周期。

## Why It Happens

现代 C++ 把很多机制压缩进简短语法；如果没有回到类型推导、对象生命周期和重载决议，就容易写出看似高级但边界模糊的代码。

## Rule Violated

右值引用形参传递出去用 `std::move`，universal reference 用 `std::forward`。

## How to Fix

- 先写出对象所有权和生命周期。
- 再写出编译期类型和重载选择。
- 最后用最小示例验证规则，不要只看最终输出。
