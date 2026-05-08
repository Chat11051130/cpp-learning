# Item 32 Project

    本项目演示 Effective Modern C++ 的 Item 32：Use init capture to move objects into closures。

    ## Build

    ```bash
cmake -S . -B build
cmake --build build --target emcpp_item_32_init_capture
./build/path/to/emcpp_item_32_init_capture
```

    ## Observe

    运行后观察输出，同时回到源码中判断类型推导、对象构造、资源所有权或并发行为是否符合预期。

    ## Practice

    改动一处类型、引用、捕获或所有权表达，先预测编译器行为，再重新构建。
