# Item 41 Project

    本项目演示 Effective Modern C++ 的 Item 41：Consider pass by value when a copy will be made。

    ## Build

    ```bash
cmake -S . -B build
cmake --build build --target emcpp_item_41_pass_by_value_when_copying
./build/path/to/emcpp_item_41_pass_by_value_when_copying
```

    ## Observe

    运行后观察输出，同时回到源码中判断类型推导、对象构造、资源所有权或并发行为是否符合预期。

    ## Practice

    改动一处类型、引用、捕获或所有权表达，先预测编译器行为，再重新构建。
