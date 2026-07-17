# Error Diagnosis Table Template

Use this table to connect diagnostics to violated rules and corrections.

| Wrong Code or Action | Error Type | Diagnostic or Symptom | Violated Rule | Why It Fails | Correct Code or Action | Recognition Method |
| --- | --- | --- | --- | --- | --- | --- |
| Replace with wrong form | compile time / link time / runtime / undefined behavior / sanitizer / CMake / toolchain | Replace with observed diagnostic or symptom | Replace with the exact rule | Replace with mechanism-level cause | Replace with correction | Replace with future recognition cue |

## Example Error Entry

<div class="macos-code-window">
  <div class="macos-code-titlebar">
    <span class="macos-code-dot macos-code-dot-red"></span>
    <span class="macos-code-dot macos-code-dot-yellow"></span>
    <span class="macos-code-dot macos-code-dot-green"></span>
    <span class="macos-code-title">Snippet: invalid assignment to const object</span>
  </div>

```cpp
int main() {
    const int value = 42;
    value = 7;
}
```
</div>

<div class="macos-code-window">
  <div class="macos-code-titlebar">
    <span class="macos-code-dot macos-code-dot-red"></span>
    <span class="macos-code-dot macos-code-dot-yellow"></span>
    <span class="macos-code-dot macos-code-dot-green"></span>
    <span class="macos-code-title">Error: compiler</span>
  </div>

```txt
error C3892: 'value': you cannot assign to a variable that is const
```
</div>
