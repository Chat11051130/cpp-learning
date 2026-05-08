# Item 23 Project

    本项目演示 Effective Modern C++ 的 Item 23：Understand std::move and std::forward。

    ## Build

    ```bash
cmake -S . -B build
cmake --build build --target emcpp_item_23_std_move_std_forward
./build/path/to/emcpp_item_23_std_move_std_forward
```

    ## Observe

    运行后观察输出，同时回到源码中判断类型推导、对象构造、资源所有权或并发行为是否符合预期。

    ## Practice

    改动一处类型、引用、捕获或所有权表达，先预测编译器行为，再重新构建。
