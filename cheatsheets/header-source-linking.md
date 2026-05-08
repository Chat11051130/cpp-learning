# Header Source Linking

        ## Core Distinctions

        - `header files`: 用一个最小程序验证它的语法位置、编译期规则、运行时影响和生命周期边界。
- `source files`: 用一个最小程序验证它的语法位置、编译期规则、运行时影响和生命周期边界。
- `translation units`: 用一个最小程序验证它的语法位置、编译期规则、运行时影响和生命周期边界。
- `include guards`: 用一个最小程序验证它的语法位置、编译期规则、运行时影响和生命周期边界。
- `#pragma once`: 用一个最小程序验证它的语法位置、编译期规则、运行时影响和生命周期边界。
- `separate compilation`: 用一个最小程序验证它的语法位置、编译期规则、运行时影响和生命周期边界。
- `linker`: 用一个最小程序验证它的语法位置、编译期规则、运行时影响和生命周期边界。
- `symbols`: 用一个最小程序验证它的语法位置、编译期规则、运行时影响和生命周期边界。
- `multiple definition`: 用一个最小程序验证它的语法位置、编译期规则、运行时影响和生命周期边界。
- `undefined reference`: 用一个最小程序验证它的语法位置、编译期规则、运行时影响和生命周期边界。
- `templates in headers`: 用一个最小程序验证它的语法位置、编译期规则、运行时影响和生命周期边界。

        ## Mechanism View

        学这个主题时，不要只背定义。先判断它属于声明/定义、类型系统、对象生命周期、资源所有权、标准库抽象还是构建链接模型。再写一个可以编译的小程序，把正确示例和反例并排比较。

        ## Practice Checklist

        - 我能指出对象在哪里创建和销毁。
        - 我能指出编译器能检查什么，不能检查什么。
        - 我能说明错误会表现为 compile error、link error、runtime error、undefined behavior 还是 logic error。
        - 我能把旧写法改成更现代且语义清楚的写法。
