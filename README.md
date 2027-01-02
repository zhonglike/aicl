# AICL — AI-Native Universal Computing Language

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](SPEC.md)，MVP 冻结见其附录 A。

AICL 是从零研发的独立 AI 原生通用编程语言：独立语法、Lexer、Parser、AST、语义分析、AICL IR（字节码）、VM、运行时与标准库（C++20 核心，无第三方语言运行时依赖）。不是 Python/JavaScript 的修改版、封装或套壳。

## 最高优先级：.aijs 与 .aicl 完全等价
两种后缀是**完全相同的源码格式**：同语法、同编译器、同运行时、同标准库、同 AI 接口、同高亮；可互相导入混合使用；内容相同则编译行为一致（字节码不嵌入源文件名）；可直接重命名、无需转换。不得设计为不同语言/模块体系/主次格式。等价性有专门回归测试（结果以测试报告为准，未跑不标 PASS）。

## 快速开始
```text
PRINT "你好，AICL"
LET x = 3 + 4 * 5
PRINT x
计算 三加四乘五
= 3^2 + 4^2
```
保存为 `hello.aijs` 或 `hello.aicl`（任选，完全等价），运行：
```bash
aicl run hello.aijs
aicl run hello.aicl
```
详见 [GETTING_STARTED.md](GETTING_STARTED.md)，系统学习见 [《AICL 入门到精通》](docs/TUTORIAL.md)（[在线预览](https://zhonglike.tech/aicl/tutorial.html)）。

## 下载与安装
- Windows：[GitHub Releases](https://github.com/zhonglike/aicl/releases/latest) 下载 `AICL-Setup-0.2.16.exe`（用户级安装，免管理员）或便携 zip；VS Code 扩展 `aicl-vscode.vsix` 同页下载。
- npm：`npm install -g @zhonglike/aicl`（含 Windows x64 / Linux x64 原生二进制）。
- 官网：[zhonglike.tech/aicl](https://zhonglike.tech/aicl/)

## 能力概览（0.2.16，2027-01-02）
- 原生编程：PRINT/INT/FLOAT/TEXT/BOOL、变量常量数组对象、IF/ELSE/循环、FUNCTION/RETURN、MODULE/IMPORT/EXPORT、TRY/CATCH、文件读写、并行、自定义函数与运算符、自定义模块。
- 自然语言：中英文关键字等价、自然句式（计算/求值/calculate）、中文数字与加减乘除、公式直输行 `= ...`、中英文错误（`--lang zh|en`）。
- AI 三后端：API（用户 Key/自定义地址/模型名）、LOCAL_O（本地模型服务）、LOCAL_L（独立本地推理后端适配）；强度 LOW/MEDIUM/HIGH/ULTRA/MAX，**默认 HIGH**；指令 THINK/ASK/SOLVE/PROVE/VERIFY/OPTIMIZE/DISCOVER/BREAKTHROUGH。AI 结果恒标「AI 推测·未验证」，不宣称突破物理算力/模型/服务商/硬件限制。
- 科学计算：基础数学、数值微积分、线代、统计、物理常量与常用公式、化学小表；区分精确/数值近似/AI 推测/未验证。
- 联网默认离线，仅 `NETWORK` 指令开启；Token Economy：缓存/上下文压缩/本地优先路由/防重复/token 与费用统计。
- 标准库 0.2.2 新增：`is_prime`（素数判断）、`index_of`（数组/文本查找位置，未找到 -1）、`count_of`（数组/文本出现次数）。
- 标准库 0.2.3 新增：`last_index_of`（末次出现位置）、`mode`（众数）、`title_case`（英文标题大小写）。
- 标准库 0.2.4 新增：`product`（数组连乘，空数组为 1）、`zip`（两数组配对，取较短长度）、`capitalize`（首字符英文大写、其余英文小写）。
- 标准库 0.2.5 新增：`chunk`（数组按大小分块）、`swap_case`（英文大小写互换）、`is_palindrome`（回文判断，按字符计）。
- 标准库 0.2.6 新增：`rotate`（数组/文本循环移位，负数右移）、`take`（取前若干个）、`drop`（去掉前若干个），文本均按字符计。
- 标准库 0.2.7 新增：`take_last`（取末尾若干个）、`drop_last`（去掉末尾若干个）、`intersperse`（在元素/字符之间插入分隔值），文本均按字符计。
- 标准库 0.2.8 新增：`enumerate`（元素配下标成二元数组）、`pairwise`（相邻元素配对）、`replicate`（把一个值重复成数组），文本均按字符计。
- 标准库 0.2.9 新增：`sliding_window`（滑动窗口，文本按字符计）、`unzip`（二元数组拆成两组）、`is_sorted`（是否已升序）。
- 标准库 0.2.10 新增：`cumsum`（数字数组前缀和）、`diff`（相邻元素差）、`argsort`（返回升序排序后的原下标，元素须全为数字或全为文本）。
- 标准库 0.2.11 新增：`cumprod`（数字数组前缀积）、`quantile`（分位数，线性插值）、`linspace`（等距数列，含两端）。
- 标准库 0.2.12 新增：`dot`（两数字数组点积）、`transpose`（数组的数组转置）、`moving_average`（滑动窗口平均）。
- 标准库 0.2.13 新增：`argmin`（最小值下标，并列取先出现者）、`argmax`（最大值下标，并列取先出现者）、`normalize`（最小-最大归一化到 0–1，常量数组全为 0）。
- 标准库 0.2.14 新增：`geometric_mean`（几何平均，元素须为正数）、`harmonic_mean`（调和平均，元素须为正数）、`rms`（均方根）。
- 标准库 0.2.15 新增：`covariance`（两数字数组协方差，长度须相同）、`correlation`（皮尔逊相关系数，常量数组报错）、`weighted_mean`（加权平均，权重和不能为 0）。
- 标准库 0.2.16 新增：`iqr`（四分位距，线性插值）、`mad`（中位数绝对偏差）、`trimmed_mean`（截尾平均，截尾比例须在 0 到 0.5 之间）。
- 工具链：编译器+运行时 CLI、字节码 `.aicb`、独立 EXE 打包、Windows IDE（原生 Win32）、VS Code 扩展 VSIX（官网直供，不依赖 Marketplace）。

## 平台与发布状态（诚实标注）
| 平台/渠道 | 状态 |
|---|---|
| Windows 10 x64（VMsever 实测） | 以验收报告为准，本文不预先标 PASS |
| Windows 7 / 32 位 | NOT VERIFIED，后续单独构建验证 |
| Ubuntu/Linux | 核心可构建；以测试报告为准 |
| Android 8+ / macOS 10+ | PLANNED / NOT VERIFIED |
| GitHub | [github.com/zhonglike/aicl](https://github.com/zhonglike/aicl)，Releases 提供安装包/便携版/VSIX |
| npm | `npm install -g @zhonglike/aicl` |
| 官网 | [zhonglike.tech/aicl](https://zhonglike.tech/aicl/)（下载 + 《入门到精通》在线预览），/aijs 跳转至此 |
| WinGet | Manifest 准备包就绪（packaging/winget/），尚未提交 microsoft/winget-pkgs |

## 文档
[入门](GETTING_STARTED.md) · [语言规格](LANGUAGE_SPEC.md) · [语法](SYNTAX.md) · [AI 后端](AI_BACKENDS.md) · [AI 指令](AI_INSTRUCTIONS.md) · [科学计算](SCIENCE_ENGINE.md) · [联网](NETWORK.md) · [Token Economy](TOKEN_ECONOMY.md) · [编译器](COMPILER.md) · [运行时](RUNTIME.md) · [模块](MODULES.md) · [打包](PACKAGING.md) · [排障](TROUBLESHOOTING.md) · [安全](SECURITY.md) · [更新日志](CHANGELOG.md) · [AI 接手文档](docs/AI/AI_README.md)

许可证：MIT（见 LICENSE）。
