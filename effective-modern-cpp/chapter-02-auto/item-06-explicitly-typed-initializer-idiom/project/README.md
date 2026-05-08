# Item 6 Project

    本项目演示 Effective Modern C++ 的 Item 6：Use explicitly typed initializers when auto would deduce the wrong type。

    ## Build

    ```bash
cmake -S . -B build
cmake --build build --target emcpp_item_06_explicitly_typed_initializer_idiom
./build/path/to/emcpp_item_06_explicitly_typed_initializer_idiom
```

    ## Observe

    运行后观察输出，同时回到源码中判断类型推导、对象构造、资源所有权或并发行为是否符合预期。

    ## Practice

    改动一处类型、引用、捕获或所有权表达，先预测编译器行为，再重新构建。
