# 常见错误模板

| Error Category | Violated Rule | Why It Fails | Corrective Action | Recognition Signal |
| --- | --- | --- | --- | --- |
| compile / link / runtime / UB / logic / sanitizer / static analysis / CMake / toolchain | 替换为精确规则 | 替换为机制原因 | 替换为修正 | 替换为以后识别方法 |

## 错误代码

<div class="macos-code-window">
  <div class="macos-code-titlebar">
    <span class="macos-code-dot macos-code-dot-red"></span>
    <span class="macos-code-dot macos-code-dot-yellow"></span>
    <span class="macos-code-dot macos-code-dot-green"></span>
    <span class="macos-code-title">Snippet: dangling reference mistake</span>
  </div>

```cpp
const int& make_value() {
    const int local_value = 42;
    return local_value;
}
```
</div>

## 修正代码

<div class="macos-code-window">
  <div class="macos-code-titlebar">
    <span class="macos-code-dot macos-code-dot-red"></span>
    <span class="macos-code-dot macos-code-dot-yellow"></span>
    <span class="macos-code-dot macos-code-dot-green"></span>
    <span class="macos-code-title">Snippet: return by value correction</span>
  </div>

```cpp
int make_value() {
    return 42;
}
```
</div>

解释局部对象的生命周期、引用不拥有对象、返回后引用悬空，以及以后如何从“返回局部引用或指针”识别同类问题。
