# AICL 入门到精通

> AICL（AI-Native Universal Computing Language）是从零独立研发的 AI 原生通用编程语言。
> 本教程面向零基础读者，循序渐进到进阶用法。当前版本 0.1.1。
> 语言事实以 [SPEC.md](../SPEC.md) 附录 A、[SYNTAX.md](../SYNTAX.md) 与
> [TEST_REPORT.md](../TEST_REPORT.md) 为准；未验证项在文中如实标注。

## 目录

- [第 1 章 认识 AICL 与双后缀等价](#ch1)
- [第 2 章 安装与第一个程序](#ch2)
- [第 3 章 变量、类型与运算](#ch3)
- [第 4 章 条件与循环](#ch4)
- [第 5 章 函数](#ch5)
- [第 6 章 数组、对象与文本](#ch6)
- [第 7 章 模块与导入](#ch7)
- [第 8 章 错误处理](#ch8)
- [第 9 章 自然语言与中文编程](#ch9)
- [第 10 章 数学与科学计算](#ch10)
- [第 11 章 文件与数据](#ch11)
- [第 12 章 并行与自定义运算符](#ch12)
- [第 13 章 AI 指令与三后端配置](#ch13)
- [第 14 章 联网 NETWORK 与权限](#ch14)
- [第 15 章 打包发布](#ch15)
- [第 16 章 综合实战：成绩统计与 AI 点评](#ch16)
- [第 17 章 进阶、已知限制与后续路线](#ch17)
- [附录：速查表](#appendix)

<a id="ch1"></a>
## 第 1 章 认识 AICL 与双后缀等价

AICL 有自己独立的语言规范、词法分析器、解析器、语义系统、编译器、中间表示（字节码）、
虚拟机、运行时和标准库，不是任何现有语言的修改版或套壳。它的三个特点：

1. **原生编程 + 自然语言**：既有严谨的程序语法，也能用中文/英文自然句式计算。
2. **AI 是一等公民**：`ASK`、`SOLVE` 等 AI 指令直接写在程序里（第 13 章）。
3. **双后缀完全等价**：这是 AICL 的最高优先级规范。

### .aijs 与 .aicl 是同一种格式

`.aijs` 和 `.aicl` 使用完全相同的语法、编译器、运行时、标准库、AI 接口和语法高亮；
可以互相导入、混合使用；内容相同时编译产物逐字节一致（有专门的等价性回归测试）；
**直接改扩展名就能用，不需要任何转换**。它们不是两种语言，也没有主次之分。

下面这段程序存成 `hello.aijs` 或 `hello.aicl`，运行结果完全一样：

```aicl
PRINT "你好，AICL！"
INT answer = 40 + 2
PRINT "answer =", answer
```

预期输出：

```text
你好，AICL！
answer = 42
```

### 练习

把上面的程序分别存为 `a.aijs` 和 `a.aicl` 运行，确认输出一致。

<details><summary>参考答案</summary>

两份文件内容相同、输出相同。把任意一份改名成另一个后缀再运行，结果不变——
这正是双后缀等价的含义。

</details>

<a id="ch2"></a>
## 第 2 章 安装与第一个程序

三种方式任选其一：

### 方式一：Windows IDE 安装包（推荐新手）

从官网或 GitHub Releases 下载 `AICL-Setup-<版本>.exe`，双击安装（用户级安装，
免管理员权限）。安装包含 AICL IDE、编译器、运行时、示例和文档；
`.aijs`/`.aicl` 文件会关联到 IDE（同一处理程序）。打开 IDE，新建文件，
输入代码，按运行即可，输出显示在下方窗格。

### 方式二：命令行

安装后（或解压便携版后）在终端使用 `aicl` 命令：

```bash
aicl run hello.aijs        # 运行（.aicl 同样可以）
aicl check hello.aijs      # 只做诊断，不运行
aicl build hello.aijs -o hello.aicb   # 编译为字节码
aicl exec hello.aicb       # 运行字节码
aicl pack hello.aijs -o hello.exe     # 打包独立可执行文件
aicl repl                  # 交互式环境
aicl version
```

### 方式三：npm

```bash
npm install -g @zhonglike/aicl
aicl run hello.aicl
```

### 第一个程序

```aicl
# 这是注释，# 或 // 开头
PRINT "Hello, AICL!"
打印 "中文关键字也可以"
```

预期输出：

```text
Hello, AICL!
中文关键字也可以
```

说明：源码是 UTF-8；语句以换行或 `;` 分隔；标识符（变量名）可以用中文。

### 练习

写一个程序，打印你的名字和一句问候。

<details><summary>参考答案</summary>

```aicl
PRINT "你好，我是小明"
```

</details>

<a id="ch3"></a>
## 第 3 章 变量、类型与运算

### 声明变量

四种基本类型 `INT`（整数）、`FLOAT`（小数）、`TEXT`（文本）、`BOOL`（布尔），
声明时做运行时类型检查；`LET` 不写类型自动推断；`CONST` 是常量，不可重新赋值。

```aicl
INT age = 18
FLOAT pi = 3.14
TEXT name = "AICL"
BOOL ok = TRUE
LET score = 95
CONST LIMIT = 100
PRINT name, age, pi, ok, score, LIMIT
```

预期输出：

```text
AICL 18 3.14 TRUE 95 100
```

类型写错会报错（中英文双语提示），例如 `INT x = "abc"` 会报类型不符。
中文写法等价：`变量 名字 = "AICL"`、`常量 上限 = 10`、`整数 年龄 = 18`。

### 运算

```aicl
PRINT 7 + 2, 7 - 2, 7 * 2, 7 / 2, 7 % 3, 2 ^ 10
PRINT "ab" + "cd", "ab" * 3
PRINT 3 > 2, 3 == 3, 3 != 3
PRINT TRUE AND FALSE, TRUE OR FALSE, NOT FALSE
```

预期输出：

```text
9 5 14 3.5 1 1024
abcd ababab
TRUE TRUE FALSE
FALSE TRUE TRUE
```

要点：`/` 是真除法（7/2=3.5）；`%` 取余；`^` 是乘方；文本 `+` 拼接、`*` 重复；
`AND/OR/NOT` 也可以写 `&&`/`||`/`!` 或中文 `且/或/非`。
复合赋值 `x += 1`、`x -= 1`、`x *= 2`、`x /= 2` 可用。
三元表达式 `条件 ? 值1 : 值2`：

```aicl
INT score = 85
PRINT score >= 60 ? "及格" : "不及格"
```

预期输出：`及格`

### 类型转换与查看

```aicl
PRINT type(42), type("hi"), type(3.14), type(TRUE)
PRINT int("42") + 1, float("2.5") * 2, str(100) + "分"
```

预期输出：

```text
INT TEXT FLOAT BOOL
43 5.0 100分
```

### 练习

声明半径 `FLOAT r = 2.0`，打印圆面积 `PI * r ^ 2`（`PI` 是内置常量）。

<details><summary>参考答案</summary>

```aicl
FLOAT r = 2.0
PRINT PI * r ^ 2
```

预期输出约为 `12.566370614`。

</details>

<a id="ch4"></a>
## 第 4 章 条件与循环

### 条件 IF / ELSE

```aicl
INT score = 85
IF score >= 90 {
    PRINT "优秀"
} ELSE IF score >= 60 {
    PRINT "及格"
} ELSE {
    PRINT "不及格"
}
```

预期输出：`及格`。中文等价：`如果 score >= 60 { 打印 "及格" } 否则 { 打印 "不及格" }`。

### 循环

```aicl
LET total = 0
FOR i FROM 1 TO 100 {
    total += i
}
PRINT total
```

预期输出：`5050`。`FOR i FROM a TO b STEP s` 可指定步长（可为负）：

```aicl
FOR i FROM 10 TO 1 STEP -3 {
    PRINT i
}
```

预期输出依次为 `10`、`7`、`4`、`1`（每行一个）。

遍历数组用 `FOR x IN 数组`；条件循环用 `WHILE`；`BREAK` 跳出、`CONTINUE` 继续下一轮：

```aicl
LET i = 0
WHILE i < 10 {
    i += 1
    IF i == 3 { CONTINUE }
    IF i == 6 { BREAK }
    PRINT i
}
```

预期输出依次为 `1`、`2`、`4`、`5`。

### 练习

用循环打印 1 到 20 之间的偶数。

<details><summary>参考答案</summary>

```aicl
FOR i FROM 2 TO 20 STEP 2 {
    PRINT i
}
```

</details>

<a id="ch5"></a>
## 第 5 章 函数

```aicl
FUNCTION add(a, b) {
    RETURN a + b
}
PRINT add(20, 22)
```

预期输出：`42`。中文等价：`函数 平方(n) { 返回 n * n }`。

函数可以递归。经典的斐波那契：

```aicl
FUNCTION fib(n) {
    IF n < 2 { RETURN n }
    RETURN fib(n - 1) + fib(n - 2)
}
PRINT fib(15)
```

预期输出：`610`

函数是一等值：可以存进变量、作为参数传给别的函数（第 12 章并行映射会用到）：

```aicl
FUNCTION square(n) { RETURN n * n }
LET f = square
PRINT f(9)
```

预期输出：`81`

注意：函数体可以访问全局变量和自己的参数/局部变量，但不捕获外层函数的局部变量
（无闭包捕获），写嵌套函数时请把需要的值通过参数传入。

### 练习

写函数 `is_even(n)`，偶数返回 `TRUE`，否则返回 `FALSE`，并测试 4 和 7。

<details><summary>参考答案</summary>

```aicl
FUNCTION is_even(n) {
    RETURN n % 2 == 0
}
PRINT is_even(4), is_even(7)
```

预期输出：`TRUE FALSE`

</details>

<a id="ch6"></a>
## 第 6 章 数组、对象与文本

### 数组

```aicl
LET nums = [5, 3, 8, 1]
PRINT nums, len(nums), nums[0], nums[-1]
nums[0] = 9
push(nums, 7)
PRINT nums
PRINT sort(nums)
```

预期输出：

```text
[5, 3, 8, 1] 4 5 1
[9, 3, 8, 1, 7]
[1, 3, 7, 8, 9]
```

要点：索引从 0 开始，负索引从尾部数（`nums[-1]` 是最后一个）；
`len` 取长度（也可写 `nums.length`）；`push(arr, v)` 尾部添加，`pop(arr)` 弹出尾部；
`sort`/`reverse` 返回排序/反转后的数组；`contains(arr, v)` 判断包含；
`range(5)` 生成 `[0, 1, 2, 3, 4]`，`range(1, 10, 2)` 生成 `[1, 3, 5, 7, 9]`。

```aicl
LET scores = [88, 92, 79, 95]
FOR s IN scores { PRINT "score:", s }
PRINT contains(scores, 92), sum(scores)
```

预期输出：

```text
score: 88
score: 92
score: 79
score: 95
TRUE 354
```

### 对象

```aicl
LET person = {name: "小明", "age": 18}
person.age = 19
PRINT person.name, person.age, person["age"]
PRINT keys(person)
```

预期输出：

```text
小明 19 19
["name", "age"]
```

`keys(obj)` / `values(obj)` 取键/值数组。

### 文本

```aicl
LET s = "Hello, AICL"
PRINT len(s), upper(s), lower(s)
PRINT contains(s, "AICL"), starts_with(s, "Hello"), ends_with(s, "AICL")
PRINT replace(s, "AICL", "世界")
PRINT split("a,b,c", ",")
PRINT join(["x", "y", "z"], "-")
PRINT trim("  空格  ")
```

预期输出：

```text
11 HELLO, AICL hello, aicl
TRUE TRUE TRUE
Hello, 世界
["a", "b", "c"]
x-y-z
空格
```

`substr(s, start, len)` 取子串。文本可以用 `+` 拼接（第 3 章）；
AICL 没有字符串插值语法，拼接请用 `+` 或 `PRINT` 多参数。

### 练习

给定 `LET words = ["苹果", "香蕉", "橙子"]`，用 `join` 以 `、` 连接打印。

<details><summary>参考答案</summary>

```aicl
LET words = ["苹果", "香蕉", "橙子"]
PRINT join(words, "、")
```

预期输出：`苹果、香蕉、橙子`

</details>

<a id="ch7"></a>
## 第 7 章 模块与导入

把可复用的代码放进模块文件，用 `EXPORT` 导出，别的程序用 `IMPORT` 导入。
**.aijs 与 .aicl 混合导入完全等价**：主文件是 .aijs、模块是 .aicl 可以，
反过来也可以。

模块文件 `greet_module.aicl`：

```aicl
EXPORT FUNCTION greet(name) {
    RETURN "你好, " + name + "！"
}
EXPORT LET version = "0.1.1"
```

主文件 `main.aijs`（与模块同目录）：

```aicl
IMPORT "greet_module.aicl" AS greet
PRINT greet.greet("AICL")
PRINT "module version:", greet.version
```

预期输出：

```text
你好, AICL！
module version: 0.1.1
```

没有 `EXPORT` 的名字不会被导入方看到（模块内部私有）。
也可以在同一文件里用 `MODULE` 定义命名空间：

```aicl
MODULE Math2 {
    EXPORT LET two = 2
}
PRINT Math2.two
```

预期输出：`2`

内置模块可直接导入，如 `IMPORT math AS m` 后用 `m.sqrt(16)`；
还有 `science`、`text`、`json` 模块（成员见 API 参考）。

### 练习

写模块 `calc.aicl` 导出 `triple(n)`（返回三倍），主文件 `use.aijs` 导入并打印 `triple(14)`。

<details><summary>参考答案</summary>

`calc.aicl`：

```aicl
EXPORT FUNCTION triple(n) { RETURN n * 3 }
```

`use.aijs`：

```aicl
IMPORT "calc.aicl" AS calc
PRINT calc.triple(14)
```

预期输出：`42`

</details>

<a id="ch8"></a>
## 第 8 章 错误处理

用 `TRY`/`CATCH` 捕获错误，用 `THROW` 主动抛出：

```aicl
FUNCTION divide(a, b) {
    IF b == 0 { THROW "除数不能为零" }
    RETURN a / b
}
TRY {
    PRINT divide(10, 2)
    PRINT divide(1, 0)
} CATCH e {
    PRINT "捕获错误:", e
}
PRINT "程序继续运行"
```

预期输出：

```text
5.0
捕获错误: 除数不能为零
程序继续运行
```

运行时错误（如除以零、类型不符）被捕获时，`e` 是带字段的对象：
`e.code` 错误代码、`e.message` 中文说明、`e.message_en` 英文说明、`e.line` 行号。

```aicl
TRY {
    LET x = 1 / 0
} CATCH e {
    PRINT "错误代码:", e.code
    PRINT "说明:", e.message
}
```

预期输出：

```text
错误代码: E_MATH
说明: 不能除以零
```

中文等价写法：`尝试 { ... } 捕获 e { ... }`。错误提示语言可用
`aicl --lang en run file.aijs` 切换为英文。

### 练习

写一段程序：尝试把文本 `"abc"` 转成整数 `int("abc")`，捕获错误并打印 `e.code`。

<details><summary>参考答案</summary>

```aicl
TRY {
    PRINT int("abc")
} CATCH e {
    PRINT "转换失败:", e.code
}
```

</details>

<a id="ch9"></a>
## 第 9 章 自然语言与中文编程

AICL 原生支持中英文混合：关键字有中文等价词，标识符可用中文，
还有自然句式直接计算。

### 中文关键字与标识符

```aicl
打印 "中文关键字与英文等价"
变量 名字 = "AICL"
如果 5 > 3 { 打印 名字, "：五大于三" } 否则 { 打印 "不可能" }
函数 平方(n) { 返回 n * n }
打印 平方(12)
```

预期输出：

```text
中文关键字与英文等价
AICL ：五大于三
144
```

常用对照：打印/显示=PRINT、变量=LET、常量=CONST、如果=IF、否则=ELSE、
当=WHILE、函数=FUNCTION、返回=RETURN、导入=IMPORT、导出=EXPORT、
尝试=TRY、捕获=CATCH、真/假=TRUE/FALSE、且/或/非=AND/OR/NOT。

### 自然句式计算

`计算`、`求值` 后跟表达式（中文数字与加减乘除可直接写），英文用 `calculate`：

```aicl
计算 三加四乘五
计算 (十减二)乘三
求值 10 / 4
calculate 2 + 3 * 4
```

预期输出：

```text
23
24
2.5
14
```

### 公式直输

以 `= ` 开头的行直接求值打印：

```aicl
= 3^2 + 4^2
= 2^10
```

预期输出：

```text
25
1024
```

### 练习

用自然句式计算「一百减三十六除以四」，并用公式行算 `5^3`。

<details><summary>参考答案</summary>

```aicl
计算 一百减三十六除以四
= 5^3
```

预期输出：`91` 与 `125`。

</details>

<a id="ch10"></a>
## 第 10 章 数学与科学计算

内置常量 `PI`、`E`，以及物理常量 `SPEED_OF_LIGHT`、`GRAVITY`、
`PLANCK`、`BOLTZMANN`、`AVOGADRO`。

### 基础数学与统计

```aicl
PRINT sqrt(144), abs(-5), floor(3.7), ceil(3.2), round(3.14159, 2)
PRINT sin(PI / 2), cos(0), log10(1000)
LET data = [2, 4, 4, 4, 5, 5, 7, 9]
PRINT sum(data), mean(data), median(data), stdev(data)
PRINT max(data), min(data)
```

预期输出：

```text
12.0 5 3.0 4.0 3.14
1.0 1.0 3.0
40 5.0 4.5 2.0
9 2
```

`random()` 返回 [0,1) 随机小数，`random_int(a, b)` 返回区间内随机整数，
`seed(n)` 固定随机种子便于复现。

### 微积分（数值近似）

`derivative(fn, x)` 数值导数、`integrate(fn, a, b)` 数值积分，
结果是**数值近似**，不是符号精确解：

```aicl
FUNCTION square(x) { RETURN x * x }
PRINT round(derivative(square, 3), 4)
PRINT round(integrate(square, 0, 1), 4)
```

预期输出约为：

```text
6.0
0.3333
```

### 线性代数

矩阵用数组的数组表示：

```aicl
PRINT mat_mul([[1, 2], [3, 4]], [[5, 6], [7, 8]])
PRINT det([[1, 2], [3, 4]])
PRINT solve_linear([[2, 1], [1, 3]], [5, 10])
```

预期输出：

```text
[[19, 22], [43, 50]]
-2
[1, 3]
```

### 物理与化学

```aicl
PRINT kinetic_energy(2, 3)
PRINT potential_energy(1, 10)
PRINT ohm_voltage(2, 5)
PRINT molar_mass("H2O")
PRINT balance_equation("H2 + O2 -> H2O")
```

预期输出：

```text
9.0
98.0665
10.0
18.015
2H2 + O2 -> 2H2O
```

说明：`molar_mass` 内置 30 种常见元素表；`balance_equation` 配平简单方程式，
给出正整数系数。结果类别要分清：公式计算是精确计算，导数/积分是数值近似，
AI 回答是推测未验证（第 13 章）。符号微积分、形式化证明引擎为 PARTIAL/后续路线，
不要把数值近似当精确结论。

### 练习

计算数据 `[10, 20, 30, 40]` 的平均值与最大值，并算 `molar_mass("CO2")`。

<details><summary>参考答案</summary>

```aicl
LET d = [10, 20, 30, 40]
PRINT mean(d), max(d)
PRINT molar_mass("CO2")
```

预期输出：`25.0 40` 与约 `44.009`。

</details>

<a id="ch11"></a>
## 第 11 章 文件与数据

```aicl
LET path = "aicl_example_output.txt"
write_file(path, "AICL 文件读写示例\n第二行\n")
PRINT "exists:", file_exists(path)
PRINT read_file(path)
append_file(path, "追加一行\n")
PRINT read_file(path)
```

预期输出：

```text
exists: TRUE
AICL 文件读写示例
第二行

AICL 文件读写示例
第二行
追加一行

```

结构化数据用 JSON 互转，或 `.aicdata` 数据文件：

```aicl
LET user = {name: "小明", age: 18, tags: ["a", "b"]}
LET text = json_stringify(user)
PRINT text
LET back = json_parse(text)
PRINT back.name, back.age
write_data("user.aicdata", user)
LET loaded = read_data("user.aicdata")
PRINT loaded.name
```

预期输出：

```text
{"name":"小明","age":18,"tags":["a","b"]}
小明 18
小明
```

读一行键盘输入用 `input("提示: ")`；命令行参数用 `args()`（`aicl run x.aijs -- a b`）；
环境变量用 `env("PATH")`（不存在返回 NULL）。

### 练习

把数组 `[1, 2, 3]` 以 JSON 写入 `nums.aicdata`，再读回打印第二个元素。

<details><summary>参考答案</summary>

```aicl
write_data("nums.aicdata", [1, 2, 3])
LET nums = read_data("nums.aicdata")
PRINT nums[1]
```

预期输出：`2`

</details>

<a id="ch12"></a>
## 第 12 章 并行与自定义运算符

### 并行映射与并行循环

`parallel_map(数组, 函数)` 多线程并行处理，结果顺序与输入一致：

```aicl
FUNCTION square(n) { RETURN n * n }
LET nums = [1, 2, 3, 4, 5, 6, 7, 8]
PRINT parallel_map(nums, square)
```

预期输出：`[1, 4, 9, 16, 25, 36, 49, 64]`

`PARALLEL FOR` 并行执行循环体（各轮输出顺序不保证）：

```aicl
PARALLEL FOR i FROM 1 TO 4 {
    PRINT "parallel task", i
}
```

预期输出为 4 行 `parallel task N`，顺序可能任意。注意：并行循环体只能访问
全局变量，不能依赖外层局部变量；多线程同时改同一全局变量结果不确定，
适合互不干扰的计算任务。

### 自定义运算符

用 `OPERATOR "符号" (a, b) { ... }` 定义自己的中缀运算符，
定义之后即可在后续代码中使用：

```aicl
OPERATOR "<=>" (a, b) { RETURN a - b }
PRINT "5 <=> 3 =", 5 <=> 3
PRINT "3 <=> 5 =", 3 <=> 5
OPERATOR "%%" (a, b) { RETURN a * 100 + b }
PRINT 3 %% 4
```

预期输出：

```text
5 <=> 3 = 2
3 <=> 5 = -2
304
```

### 练习

定义运算符 `"@@"` 表示两数平均，并打印 `10 @@ 20`。

<details><summary>参考答案</summary>

```aicl
OPERATOR "@@" (a, b) { RETURN (a + b) / 2 }
PRINT 10 @@ 20
```

预期输出：`15.0`

</details>

<a id="ch13"></a>
## 第 13 章 AI 指令与三后端配置

> 本章代码需要先配置 AI 后端才能运行；预期输出为示意。
> 基础编程不强制要求 API Key。AI 结果恒标注「AI 推测 · 未验证」，
> 不能当作已验证结论。

### 八条 AI 指令

AI 指令是表达式，返回文本：

| 指令 | 用途 |
|---|---|
| `ASK "问题"` | 提问 |
| `THINK "问题"` | 思考分析 |
| `SOLVE "问题"` | 求解 |
| `PROVE "命题"` | 证明（未证明步骤须标明） |
| `VERIFY "内容"` | 独立验证 |
| `OPTIMIZE "内容"` | 优化建议 |
| `DISCOVER "主题"` | 探索可能性 |
| `BREAKTHROUGH "难题"` | 深度探索：多策略、增预算、独立验证、失败路径记录、受控重试 |

```aicl
TRY {
    LET ans = ASK "用一句话解释什么是重力"
    PRINT ans
} CATCH e {
    PRINT "AI 未配置或调用失败:", e.code
}
```

配置好后端后预期输出示意（内容因模型而异）：

```text
[AI 推测 · 未验证]
重力是物体之间相互吸引的力……
```

未配置时不会崩溃：错误被 `CATCH` 捕获，打印错误代码，
其余程序照常运行。中文指令词等价：问/思考/求解/证明/验证/优化/发现/突破。

### 推理强度：默认 HIGH

强度五档 `LOW < MEDIUM < HIGH < ULTRA < MAX`，**默认 HIGH**，
可用修饰语逐条指定，也可用命令行 `--intensity` 全局覆盖：

```aicl
LET a = SOLVE "求 x^2 - 5x + 6 = 0 的根" INTENSITY ULTRA
LET b = ASK "1+1 等于几" INTENSITY LOW
```

强度越高，预算（最大输出 token 等）越大、越慢越贵。`BREAKTHROUGH`
不会突破物理算力、模型能力、服务商或硬件限制——它只是更充分地使用预算。

### 三后端

| 后端 | 说明 | 配置要点 |
|---|---|---|
| `API` | 云端 API（OpenAI 兼容接口），用户自备 Key、地址、模型名 | `api_base`、`model`、Key 走环境变量 |
| `LOCAL_O` | 本地模型服务适配（如 Ollama） | `local_o_base`（默认 http://127.0.0.1:11434）、`local_o_model` |
| `LOCAL_L` | 独立本地推理后端适配（本地 HTTP 服务或本地命令） | `local_l_base` 或 `local_l_command` |

逐条指定后端：`ASK "..." BACKEND LOCAL_O`。

程序内直接填 Key（密钥仅存内存、不落盘），并单独改强度：

```aicl
aiapi(https://api.deepseek.com, sk-你的密钥, high)
think(max)
LET ans = ASK "用一句话解释重力"
```

强度 `low/medium/high/ultra/max`。CLI REPL 里 Shift+Enter 换行不执行，Enter 提交。默认后端与参数用
`aicl config` 管理，存放在 `.aicmodel` 配置文件：

```bash
aicl config show
aicl config set backend API
aicl config set api_base https://api.example.com/v1
aicl config set model your-model-name
aicl config set intensity HIGH
```

### 安全：Key 只走环境变量

**`.aicmodel` 不存明文密钥**，`aicl config set api_key ...` 会被拒绝。
密钥只从环境变量读取（默认 `AICL_API_KEY`，可用 `api_key_env` 改名）：

```bash
# Windows（新开终端生效）
setx AICL_API_KEY "你的key"
# Linux
export AICL_API_KEY="你的key"
```

不要把 Key 写进源码、提交到仓库或发给他人。IDE 里的模型配置对话框同样只填
环境变量名。拒绝通过明文 HTTP 向非本地地址发送 Key（须用 https）。

### Token Economy

相同请求会命中本地缓存（`~/.aicl/cache/`），不重复花钱；
长提示自动上下文压缩；`aicl stats` 查看调用次数、缓存命中、token 与估算费用
（单价用 `price_in_per_1k` / `price_out_per_1k` 配置，未配置费用为 0）。
增量推理目前为 PARTIAL（以缓存+压缩近似）。

### 练习

配置任一后端后，用 `SOLVE` 解一道一元一次方程，并观察输出开头的未验证标注；
再运行 `aicl stats` 看统计。

<details><summary>参考答案</summary>

```aicl
PRINT SOLVE "解方程 2x + 6 = 14"
```

预期：输出带「[AI 推测 · 未验证]」标注，内容应给出 x = 4 的求解过程（措辞因模型而异）。

</details>

<a id="ch14"></a>
## 第 14 章 联网 NETWORK 与权限

> 本章代码需要联网；预期输出为示意。

AICL **默认离线**。只有显式执行 `NETWORK ON` 后才能联网，
`NETWORK OFF` 关闭；未开启就调用会抛 `E_NETWORK_PERMISSION` 错误。
网络权限独立管理，不会自动上传隐私或 API Key。

```aicl
NETWORK ON
LET page = NETWORK GET "https://example.com"
PRINT len(page)
NETWORK OFF
```

预期输出示意：一个正整数（网页字节数，因站点而异）。

其他操作（下面地址为示意，换成你自己的接口再运行；请求有 60 秒超时）：

```aicl
NETWORK ON
LET r = NETWORK POST "https://example.com/api", "{\"k\":1}"
NETWORK DOWNLOAD "https://example.com/f.txt", "f.txt"
LET hits = NETWORK SEARCH "AICL language"
NETWORK OFF
```

- `NETWORK GET url`：读取网页/API，返回文本。
- `NETWORK POST url, body`：发送 POST，返回响应文本。
- `NETWORK DOWNLOAD url, path`：下载到本地文件。
- `NETWORK SEARCH query`：搜索（搜索引擎模板可用配置 `search_url` 自定义，
  含 `{q}` 占位符；查询词会发送给该搜索引擎，仅在你显式调用时）。

权限门演示（不联网也能跑）：

```aicl
TRY {
    LET page = NETWORK GET "https://example.com"
    PRINT "不应该到这里"
} CATCH e {
    PRINT "已拦截:", e.code
}
```

预期输出：`已拦截: E_NETWORK_PERMISSION`

### 练习

写程序：先不开启网络尝试 GET 并捕获错误代码，再 `NETWORK ON` 后 GET
一个你信任的地址并打印响应长度，最后 `NETWORK OFF`。

<details><summary>参考答案</summary>

```aicl
TRY {
    LET p = NETWORK GET "https://example.com"
} CATCH e {
    PRINT "离线拦截:", e.code
}
NETWORK ON
LET page = NETWORK GET "https://example.com"
PRINT "响应长度:", len(page)
NETWORK OFF
```

</details>

<a id="ch15"></a>
## 第 15 章 打包发布

### 编译为字节码 .aicb

```bash
aicl build hello.aijs -o hello.aicb
aicl exec hello.aicb
```

字节码不嵌入源文件名：相同内容的 .aijs/.aicl 编译产物逐字节一致。
`.aiclib` 是可被 `IMPORT` 的字节码库（同格式）。

### 打包独立可执行文件

```bash
aicl pack hello.aijs -o hello.exe
hello.exe
```

打包产物是运行时 + 内嵌字节码的单文件，对方无需安装 AICL 即可运行
（Windows 为 EXE，Linux 为 ELF 同机制）。程序参数照常可用：
打包程序里 `args()` 取得全部命令行参数。

### 模块分发包 .aicpkg

```bash
aicl pkg pack -o mymod.aicpkg greet_module.aicl README.md
aicl pkg list mymod.aicpkg
aicl pkg unpack mymod.aicpkg ./out
```

### 项目配置 .aicproj

项目根目录放 `project.aicproj`（JSON），`aicl run project.aicproj` 按入口运行：

```json
{"entry": "main.aijs", "intensity": "HIGH", "backend": "API"}
```

### 文件体系速览

| 扩展名 | 用途 |
|---|---|
| .aijs / .aicl | 通用源码，完全等价 |
| .aicproj | 项目配置 |
| .aicpkg | 模块分发包 |
| .aiclib | 原生库（字节码） |
| .aicb | 字节码 |
| .aicx | 独立分发包 |
| .aiclog | 运行日志 |
| .aicdata | 计算数据（JSON） |
| .aicmodel | 模型配置（不存明文密钥） |

### 练习

把第 5 章斐波那契程序打包成独立可执行文件并运行。

<details><summary>参考答案</summary>

```bash
aicl pack fib.aicl -o fib.exe
fib.exe
```

预期输出与直接 `aicl run fib.aicl` 一致。

</details>

<a id="ch16"></a>
## 第 16 章 综合实战：成绩统计与 AI 点评

把前面学的组合起来：数据、函数、统计、文件、错误处理、AI 点评。
AI 部分用 `TRY/CATCH` 包裹——没配置 AI 时程序照常完成统计。

```aicl
# 成绩统计与 AI 点评（.aijs / .aicl 均可）
FUNCTION grade(score) {
    IF score >= 90 { RETURN "优秀" }
    IF score >= 60 { RETURN "及格" }
    RETURN "不及格"
}

LET students = [
    {name: "小明", score: 92},
    {name: "小红", score: 85},
    {name: "小刚", score: 58},
    {name: "小丽", score: 76}
]

LET scores = []
FOR s IN students {
    push(scores, s.score)
    PRINT s.name, s.score, grade(s.score)
}
PRINT "平均分:", mean(scores)
PRINT "最高分:", max(scores), "最低分:", min(scores)
PRINT "中位数:", median(scores)

write_data("report.aicdata", {average: mean(scores), count: len(scores)})
PRINT "报告已写入 report.aicdata"

TRY {
    LET comment = ASK "用一句话点评这组成绩：" + str(scores)
    PRINT "AI 点评:", comment
} CATCH e {
    PRINT "AI 未配置，跳过点评（", e.code, "）"
}
```

预期输出（AI 部分因配置而异）：

```text
小明 92 优秀
小红 85 及格
小刚 58 不及格
小丽 76 及格
平均分: 77.75
最高分: 92 最低分: 58
中位数: 80.5
报告已写入 report.aicdata
AI 未配置，跳过点评（ E_AI_KEY ）
```

配置好 AI 后最后一行变为带「AI 推测 · 未验证」标注的点评文本。

### 练习

给实战程序加一列：统计及格人数并打印。

<details><summary>参考答案</summary>

在统计部分加入：

```aicl
# students 沿用本章实战的定义；单独运行时先定义：
LET students = [{name: "小明", score: 92}, {name: "小红", score: 85},
                {name: "小刚", score: 58}, {name: "小丽", score: 76}]
LET passed = 0
FOR s IN students {
    IF s.score >= 60 { passed += 1 }
}
PRINT "及格人数:", passed
```

预期输出：`及格人数: 3`

</details>

<a id="ch17"></a>
## 第 17 章 进阶、已知限制与后续路线

### 进阶方向

- **模块化**：把程序拆成多个 .aijs/.aicl 模块混合导入（第 7 章），
  用 `.aicpkg` 分发，用 `.aicproj` 管理项目入口与默认强度/后端。
- **AI 工作流**：用 `SOLVE` 求解、`VERIFY` 独立验证、`BREAKTHROUGH`
  深度探索难题；用 `ai_generate("需求")` 让 AI 生成 AICL 代码草稿再人工审查；
  盯住 `aicl stats` 控制 token 成本。
- **科学计算**：数值导数/积分、线代、统计、化学配平（第 10 章），
  并始终区分精确计算 / 数值近似 / AI 推测 / 未验证。
- **VS Code**：安装官网提供的 `aicl-vscode.vsix`（Extensions →
  Install from VSIX），.aijs/.aicl 同一语言配置、高亮、补全、诊断、片段。

### 已知限制（如实标注）

- 平台：Windows 10 x64 与 Ubuntu 已实测；Windows 32 位构建已在
  Win10 x64（WOW64）实跑核心程序。Windows 7、32 位操作系统本身、
  Android、macOS、其他 Linux 发行版：NOT VERIFIED。
- VSIX 未在真实 VS Code 中安装验证（仅结构/语法校验）：NOT VERIFIED。
- 真实云端 AI API 与 LOCAL_L 真实模型引擎：PARTIAL
  （Mock 与命令协议已实测，真实服务未测）。
- 原生机器码后端 / LLVM / Mach-O：PLANNED（当前为字节码 VM + 打包运行时）。
- 函数无闭包捕获；无类与面向对象语法；无字符串插值（用 `+` 拼接）。
- 符号微积分、形式化证明引擎、伦理分析引擎：PARTIAL，
  目前数值方法 + AI 指令（标未验证）。
- 增量推理：PARTIAL（缓存 + 上下文压缩近似）。

### 后续路线（按规格顺序）

Windows 7+（32/64 分别验证）→ Ubuntu → 其他 Linux → Android 8+
（编辑/运行/AI 连接优先）→ macOS 10+。各平台单独编译测试，
不凭跨平台宣称兼容。

### 练习

选一个你自己的小需求（如记账、单词本、数据统计），用模块 + 文件 +
统计写成程序，再打包成独立可执行文件分享给朋友。

<a id="appendix"></a>
## 附录：速查表

### 语法速查

| 写法 | 含义 |
|---|---|
| `PRINT a, b` / `打印 a` | 输出 |
| `INT/FLOAT/TEXT/BOOL x = v` | 类型声明（运行时检查） |
| `LET x = v` / `变量 x = v` | 变量 |
| `CONST X = v` / `常量 X = v` | 常量 |
| `IF c { } ELSE IF c { } ELSE { }` | 条件（如果/否则） |
| `WHILE c { }` | 条件循环（当） |
| `FOR i FROM a TO b STEP s { }` | 计数循环 |
| `FOR x IN arr { }` | 遍历 |
| `BREAK` / `CONTINUE` | 跳出 / 继续 |
| `FUNCTION f(a) { RETURN a }` | 函数（函数/返回） |
| `IMPORT "m.aicl" AS m` / `EXPORT ...` | 模块导入/导出（导入/导出） |
| `TRY { } CATCH e { }` / `THROW v` | 错误处理（尝试/捕获） |
| `OPERATOR "%%" (a, b) { }` | 自定义运算符 |
| `PARALLEL FOR i FROM a TO b { }` | 并行循环 |
| `ASK/SOLVE/... "提示" INTENSITY HIGH BACKEND API` | AI 指令（默认 HIGH） |
| `NETWORK ON` / `NETWORK GET url` / `NETWORK OFF` | 联网（默认离线） |
| `计算 三加四乘五` / `= 3^2+4^2` | 自然句式 / 公式直输 |

### 命令速查

```bash
aicl run <file.aijs|file.aicl> [-- 参数...]
aicl build <file> [-o out.aicb]
aicl exec <file.aicb>
aicl pack <file> -o <out.exe>
aicl check <file>
aicl repl
aicl config show | set <键> <值> | path
aicl stats
aicl pkg pack|list|unpack ...
aicl version | help        # --lang zh|en --intensity ... --backend ...
```

### 标准库速查

- 通用：`print len type str int float bool input range args env`
- 数组/对象：`push pop sort reverse keys values contains`
- 文本：`upper lower trim split join replace substr starts_with ends_with`
- 数学：`abs sqrt pow exp log log10 sin cos tan asin acos atan floor ceil round min max random random_int seed`
- 统计/微积分/线代：`sum mean median stdev variance derivative integrate mat_mul det solve_linear`
- 科学：`kinetic_energy potential_energy force ohm_voltage wave_speed celsius_to_kelvin molar_mass balance_equation`
- 文件/数据：`read_file write_file append_file file_exists json_parse json_stringify read_data write_data`
- 数组进阶/文本进阶：`shuffle unique flatten slice repeat pad_left pad_right`
- 编码/时间：`base64_encode base64_decode url_encode url_decode uuid today format_time`
- 数学进阶：`clamp sign gcd lcm factorial is_prime mode product`
- 查找/计数：`index_of last_index_of count_of`（数组或文本；未找到返回 -1，文本位置按字符计）
- 数组/文本进阶：`zip`（两数组配对）、`title_case capitalize`（英文大小写）
- 并行/AI：`parallel_map ai_ask ai_generate`
- 常量：`PI E SPEED_OF_LIGHT GRAVITY PLANCK BOLTZMANN AVOGADRO`

完整签名见 [docs/AI/API_REFERENCE.md](AI/API_REFERENCE.md)，
语法细节见 [SYNTAX.md](../SYNTAX.md)，规格全文见 [SPEC.md](../SPEC.md)。
