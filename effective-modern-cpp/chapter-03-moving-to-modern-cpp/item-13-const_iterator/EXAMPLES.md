# Item 13: Examples

## Good Example

查看 `project/src/main.cpp`。它用一个很小的程序展示本条规则的安全写法，并且可以独立编译。

## Counterexample

反例通常是把旧习惯直接搬过来：手写裸 `new`、用 `0` 表示空指针、不写 `override`、默认捕获所有变量、或者在需要保留值类别时无条件 `std::move`。

## Compiler or Output Explanation

好例子的重点是让编译器替你检查意图：类型更准确、重载更稳定、生命周期更清楚、资源释放更自动。输出只是观察点，真正要看的还有编译器选择了哪个类型和哪个函数。

## Modification Task

修改示例，让它先产生一个编译错误或错误输出，再修复它。写下错误属于类型推导、生命周期、所有权、异常保证还是并发同步问题。
