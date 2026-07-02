# 最小安全代码模板

## 模板名称

### 适用场景

用一两句话说明适用边界和假设。

### 代码

真实路径只用于已验证文件；可复用模式使用 `Template:`。

<div class="macos-code-window">
  <div class="macos-code-titlebar">
    <span class="macos-code-dot macos-code-dot-red"></span>
    <span class="macos-code-dot macos-code-dot-yellow"></span>
    <span class="macos-code-dot macos-code-dot-green"></span>
    <span class="macos-code-title">Template: exclusive resource ownership</span>
  </div>

```cpp
#include <memory>

template <typename Resource>
using ResourceOwner = std::unique_ptr<Resource>;
```
</div>

### 复制规则

- 只保留当前主题所需代码。
- 使用有意义的类型和变量名。
- 明确所有权、生命周期和异常边界。
- 不加入无关框架或依赖。

### 机制提醒

用一两句话说明模板依赖的编译期、运行期、对象或所有权机制。

