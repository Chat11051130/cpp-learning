# Minimal Code Template

Use this asset for compact, safe, copyable C++ patterns.

## Snippet Form

Use `Snippet:` when the code is conceptual and not tied to a verified repository path.

**Snippet:** automatic object lifetime

```cpp
#include <iostream>

int main() {
    const int score = 42;
    std::cout << score << '\n';
}
```

## Template Form

Use `Template:` when the code is a reusable pattern and the assumptions are stated.

**Template:** RAII owner skeleton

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

## Assumptions

- The snippet is intentionally minimal.
- The ownership model is explicit.
- The code comments, identifiers, and runtime strings are English.
- Additional project-specific includes, namespaces, and build targets must be verified before using a real path.
