# AICL 语法 Syntax（MVP 冻结）

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](SPEC.md)，MVP 冻结见其附录 A。

`.aijs` 与 `.aicl` 语法完全相同。UTF-8，标识符可中文；语句以换行或 `;` 分隔；`#`、`//` 为注释。

## 变量与类型
```text
INT x = 5
FLOAT pi = 3.14
TEXT s = "hi"
BOOL ok = TRUE
LET y = x + 1
CONST LIMIT = 100
变量 名字 = "AICL"
常量 上限 = 10
```
类型声明做运行时类型检查；CONST 不可重赋值。真/假 = TRUE/FALSE。

## 输出与表达式
```text
PRINT "x =", x
打印 "你好"
= 3^2 + 4^2
计算 三加四乘五
calculate 2 + 3 * 4
```
运算符：`+ - * / % ^ == != < > <= >= AND OR NOT`（`&&`/`||`/`!` 同义；且/或/非同义）。字符串 `+` 拼接。

## 数组与对象
```text
LET a = [1, 2, 3]
PRINT a[0], len(a)
a[0] = 9
LET o = {name: "x", "age": 3}
PRINT o.name, o["age"]
o.name = "y"
```

## 控制流
```text
IF x > 3 { PRINT "big" } ELSE IF x == 3 { PRINT "eq" } ELSE { PRINT "small" }
如果 x > 3 { 打印 "大" } 否则 { 打印 "小" }
WHILE x < 10 { x = x + 1 }
当 x < 10 { x = x + 1 }
FOR i FROM 1 TO 10 { PRINT i }
FOR i FROM 10 TO 1 STEP -2 { PRINT i }
FOR v IN a { PRINT v }
BREAK / CONTINUE
```

## 函数与自定义运算符
```text
FUNCTION add(a, b) { RETURN a + b }
函数 平方(n) { 返回 n * n }
LET f = add
PRINT f(2, 3)
OPERATOR "<=>" (a, b) { RETURN a - b }
PRINT 5 <=> 3
```
函数为一等值，可存变量、传参（如 parallel_map）。

## 模块
```text
# greet.aicl
EXPORT FUNCTION greet(name) { RETURN "你好, " + name }
# main.aijs —— 与导入 .aijs 完全等价，可混合
IMPORT "greet.aicl" AS greet
PRINT greet.greet("AICL")
MODULE Math2 { EXPORT LET two = 2 }
```
见 [MODULES.md](MODULES.md)。

## 错误处理
```text
TRY { THROW "出错了" } CATCH e { PRINT "捕获:", e }
尝试 { 抛出 "x" } 捕获 e { 打印 e }
```
注：`抛出` 等中文别名以实现与实测为准；英文 THROW 为准绳。

## 并行
```text
PARALLEL FOR i FROM 1 TO 4 { PRINT i }
LET squares = parallel_map([1,2,3], 平方)
```

## AI 指令（表达式，默认 HIGH）
```text
LET a = ASK "用一句话解释重力"
LET b = SOLVE "求 x^2-5x+6=0 的根" INTENSITY ULTRA
LET c = THINK "分析这个问题" BACKEND LOCAL_O
```
八指令 THINK/ASK/SOLVE/PROVE/VERIFY/OPTIMIZE/DISCOVER/BREAKTHROUGH，见 [AI_INSTRUCTIONS.md](AI_INSTRUCTIONS.md)。

## 联网（默认离线）
```text
NETWORK ON
LET page = NETWORK GET "https://example.com"
LET r = NETWORK POST "https://example.com/api", "{\"k\":1}"
NETWORK DOWNLOAD "https://example.com/f.txt", "f.txt"
LET hits = NETWORK SEARCH "AICL language"
NETWORK OFF
```
未开启调用即报错。见 [NETWORK.md](NETWORK.md)。
