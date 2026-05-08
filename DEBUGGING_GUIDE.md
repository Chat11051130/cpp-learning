# Debugging Guide

调试的第一步是分类，不是猜。

| Category | Typical symptom | Mechanism | Common fix | Diagnostic checklist |
| --- | --- | --- | --- | --- |
| compile error | 编译器指向源码行 | 语法、名字查找或类型检查失败 | 从第一条真实错误开始修 | 名字是否声明，类型是否匹配，头文件是否包含 |
| link error | undefined reference 或 multiple definition | 符号解析失败 | 加入源文件、修正定义、避免重复定义 | 声明和定义是否一致，目标是否链接 |
| runtime error | 程序崩溃或异常退出 | 运行时状态非法 | 加检查、修生命周期、处理异常 | 输入、索引、空指针、资源是否有效 |
| undefined behavior | 输出不稳定或偶发崩溃 | 程序违反标准规则 | 消除越界、悬空、重复释放等 | 是否越界、悬空、未初始化、错误 delete |
| logic error | 程序运行但结果错 | 业务条件或状态更新错误 | 写测试和断言 | 条件、循环边界、状态转换是否正确 |
| memory leak | 内存持续增长 | 获取资源后没有释放 | RAII、智能指针、容器 | 是否有裸 new，异常路径是否释放 |
| dangling pointer | 指针指向已销毁对象 | 对象生命周期结束但地址还被保存 | 延长所有者生命周期或改用值/智能指针 | 地址来自局部对象吗 |
| dangling reference | 引用绑定到已销毁对象 | 引用不拥有对象 | 不返回局部引用，不保存短生命周期引用 | 引用对象在哪里构造 |
| double delete | 重复释放同一资源 | 多个所有者管理同一裸指针 | 使用 unique_ptr 或明确所有权 | 是否浅拷贝了拥有资源的类 |
| uninitialized variable | 输出随机或条件异常 | 对象未获得确定初值 | 使用初始化列表和值初始化 | 每个变量创建时是否有值 |
| object slicing | 派生部分丢失 | 按值保存到基类对象 | 用指针或引用保存多态对象 | 是否把 derived 赋给 base value |
| wrong overload selected | 调用了意外函数 | 重载决议和隐式转换 | 加 const、explicit、nullptr、强类型 | 实参精确类型是什么 |
| missing virtual destructor | 基类指针删除派生对象不完整 | 析构非虚导致只析构基类 | 基类用于多态时写 virtual destructor | 是否通过 base pointer delete |
| missing header | 名字未声明 | 翻译单元看不到声明 | include 正确头文件 | 是声明缺失还是链接缺失 |
| multiple definition | 链接器发现重复符号 | 头文件放了非 inline 定义 | 头文件放声明，源文件放定义 | 定义是否被 include 到多个 `.cpp` |
| template error | 错误很长且在实例化处爆发 | 模板按使用点生成代码 | 缩小类型、加约束、读第一处实例化 | 哪个 T 导致表达式不合法 |

## Practical Method

先定位错误类别，再画出相关对象和符号。C++ 的错误经常跨越多个层次：一个头文件重复定义会表现为链接错误，一个悬空引用会表现为运行时随机结果。
