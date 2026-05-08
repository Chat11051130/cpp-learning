# Item 4 Project

    本项目演示 Effective Modern C++ 的 Item 4：Know how to view deduced types。

    ## Build

    ```bash
cmake -S . -B build
cmake --build build --target emcpp_item_04_view_deduced_types
./build/path/to/emcpp_item_04_view_deduced_types
```

    ## Observe

    运行后观察输出，同时回到源码中判断类型推导、对象构造、资源所有权或并发行为是否符合预期。

    ## Practice

    改动一处类型、引用、捕获或所有权表达，先预测编译器行为，再重新构建。
