# Dealing with Data Project

        这个项目演示 Chapter 3 的核心概念：`variable`, `integer`, `floating point`, `char`, `bool`, `const`。

        ## Build

        ```bash
cmake -S . -B build
cmake --build build --target chapter_03_dealing_with_data
./build/path/to/chapter_03_dealing_with_data
```

        ## What to Observe

        观察输出前，先预测对象什么时候创建、是否发生拷贝或移动、控制流会走哪条路径，以及是否有资源需要释放。

        ## Modify for Practice

        改动一个变量类型、一次函数调用或一个容器操作，再重新构建。记录这次改动影响的是编译期、运行期、内存、生命周期还是链接。
