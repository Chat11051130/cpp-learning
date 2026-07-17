# Minimal Code Template

Use this asset for compact, safe, copyable C++ patterns.

## Snippet Form

Use `Snippet:` when the code is conceptual and not tied to a verified repository path.

<div class="macos-code-window">
  <div class="macos-code-titlebar">
    <span class="macos-code-dot macos-code-dot-red"></span>
    <span class="macos-code-dot macos-code-dot-yellow"></span>
    <span class="macos-code-dot macos-code-dot-green"></span>
    <span class="macos-code-title">Snippet: automatic object lifetime</span>
  </div>

```cpp
#include <iostream>

int main() {
    const int score = 42;
    std::cout << score << '\n';
}
```
</div>

## Template Form

Use `Template:` when the code is a reusable pattern and the assumptions are stated.

<div class="macos-code-window">
  <div class="macos-code-titlebar">
    <span class="macos-code-dot macos-code-dot-red"></span>
    <span class="macos-code-dot macos-code-dot-yellow"></span>
    <span class="macos-code-dot macos-code-dot-green"></span>
    <span class="macos-code-title">Template: RAII owner skeleton</span>
  </div>

```cpp
#include <memory>

class ResourceOwner {
public:
    explicit ResourceOwner(std::unique_ptr<int> resource)
        : resource_(std::move(resource)) {}

private:
    std::unique_ptr<int> resource_;
};
```
</div>

## Assumptions

- The snippet is intentionally minimal.
- The ownership model is explicit.
- The code comments, identifiers, and runtime strings are English.
- Additional project-specific includes, namespaces, and build targets must be verified before using a real path.
