# Error Diagnosis Table Template

Use this table to connect diagnostics to violated rules and corrections.

| Wrong Code or Action | Error Type | Diagnostic or Symptom | Violated Rule | Why It Fails | Correct Code or Action | Recognition Method |
| --- | --- | --- | --- | --- | --- | --- |
| Replace with wrong form | compile time / link time / runtime / undefined behavior / sanitizer / CMake / toolchain | Replace with observed diagnostic or symptom | Replace with the exact rule | Replace with mechanism-level cause | Replace with correction | Replace with future recognition cue |

## Example Error Entry

**Snippet:** invalid assignment to const object

```cpp
int main() {
    const int value = 42;
    value = 7;
}
```

**Error:** compiler

```txt
error C3892: 'value': you cannot assign to a variable that is const
```
