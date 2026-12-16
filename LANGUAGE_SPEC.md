# AICL 语言规格 Language Specification

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](SPEC.md)，MVP 冻结见其附录 A。

权威规格为 [SPEC.md](SPEC.md)；本文为 MVP（0.1.0）实施规格摘要，与 SPEC 附录 A 一致。冲突时以 SPEC.md 为准。

## 1. 身份与等价性（最高优先级）
独立 AI 原生通用编程语言，C++20 自研 Lexer/Parser/AST/语义/IR/VM/运行时/标准库。`.aijs` 与 `.aicl` 完全相同：同语法/编译器/运行时/标准库/AI 接口/高亮，可互导入混合，内容相同编译行为一致（字节码不嵌入源文件名），直接重命名可用。禁止拆成两种语言/模块体系/主次格式。

## 2. 源码与类型
UTF-8；标识符可中文；语句以换行或 `;` 分隔；`#`、`//` 注释。类型 INT/FLOAT/TEXT/BOOL（声明时运行时类型检查）、LET（推断）、CONST（常量，不可重赋值）。值含数组、对象、函数（一等值）、空值。字符串 `+` 拼接。

## 3. 控制与函数
IF/ELSE IF/ELSE、WHILE、FOR FROM..TO [STEP]、FOR IN、BREAK/CONTINUE、FUNCTION/RETURN、TRY/CATCH/THROW、MODULE 命名空间、IMPORT/EXPORT、OPERATOR 自定义运算符、PARALLEL FOR 与 parallel_map 并行。详见 [SYNTAX.md](SYNTAX.md)、[MODULES.md](MODULES.md)。

## 4. 自然语言
中英文关键字等价（打印/显示、如果/否则、当、函数、返回、变量、常量、导入、导出、尝试、捕获、真/假、且/或/非）；自然句式 计算/求值/calculate + 表达式（中文数字、加减乘除）；公式直输 `= 表达式`；中英文错误与提示（`--lang zh|en`）。更自由的自然语言转程序经 AI 指令生成（结果标 AI 推测·未验证，须人工审阅后运行）——PARTIAL。

## 5. AI 系统
三后端 API/LOCAL_O/LOCAL_L；强度 LOW/MEDIUM/HIGH/ULTRA/MAX 默认 HIGH；八指令 THINK/ASK/SOLVE/PROVE/VERIFY/OPTIMIZE/DISCOVER/BREAKTHROUGH。BREAKTHROUGH=多解法+增预算+独立验证+失败路径记录+受控重试。不宣称突破物理算力/模型/服务商/硬件限制。见 [AI_BACKENDS.md](AI_BACKENDS.md)、[AI_INSTRUCTIONS.md](AI_INSTRUCTIONS.md)。

## 6. 科学计算与结果类别
数学/数值微积分/线代/统计/物理/化学小表/逻辑。结果类别：精确计算、数值近似、AI 推测、未验证结论必须区分；AI 结果恒标「AI 推测·未验证」，数值方法标「数值近似」。完整科学计算（符号微积分、形式化证明引擎、伦理分析框架）为后续，PLANNED/PARTIAL，见 [SCIENCE_ENGINE.md](SCIENCE_ENGINE.md)。

## 7. 联网与 Token Economy
默认离线，NETWORK 指令独立开启（GET/POST/DOWNLOAD/SEARCH），权限独立管理，不自动上传隐私/Key。缓存/上下文压缩/本地优先路由/防重复/结构化输入/token 与费用统计；增量推理 PARTIAL（缓存+压缩近似）。见 [NETWORK.md](NETWORK.md)、[TOKEN_ECONOMY.md](TOKEN_ECONOMY.md)。

## 8. 文件体系
.aijs/.aicl 通用源码（等价）、.aicproj 项目配置、.aicpkg 模块分发包、.aiclib 原生库、.aicb 字节码、.aicx 独立分发包、.aiclog 日志、.aicdata 数据、.aicmodel 模型配置（不存明文密钥）。MVP 重点 .aijs/.aicl/.aicb/.aicmodel/.aiclog；其余格式随模块/打包演进，状态见 [PACKAGING.md](PACKAGING.md)。

## 9. 平台
顺序 Windows 7+（32/64 分别验证）→Ubuntu→其他 Linux→Android 8+→macOS 10+。各平台单独编译测试，不得凭跨平台宣称兼容。MVP 以 Win10 x64 实测为准；Win7/32 位/Android/macOS NOT VERIFIED。
