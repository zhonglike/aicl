# AICL — 完整立项与开发执行指令（规格全文）

> 本文件为所有者 2026-12-16 立项规格的落盘版，逐条保留、不得删减降格。
> 文末附「MVP 实施冻结」：今日（2026-12-16）Windows MVP 的具体语法/CLI/架构决定，
> 以及哪些条目属于后续验收（未实现/未验证的必须如实标注，禁止虚构）。

## 1. 项目身份

- 项目名称：AICL
- 全称：AI-Native Universal Computing Language
- 项目性质：从零研发的独立 AI 原生通用编程语言。
- AICL 不是 Python、JavaScript 或其他现有语言的修改版、封装版或套壳。必须拥有独立的语言规范、语法、词法分析器、解析器、语义系统、编译器、中间表示、运行时和标准库。
- 项目独立研发，拥有自己的仓库（`~/workspace/aicl/`）、版本管理和技术规范。

## 2. 核心源码格式——最高优先级规范

`.aijs` 和 `.aicl` 是完全相同的源码格式。两者：

- 使用完全相同的语法。
- 使用完全相同的编译器。
- 使用完全相同的运行时。
- 使用完全相同的标准库。
- 使用完全相同的 AI 接口。
- 使用完全相同的语法高亮。
- 可以互相导入、调用和混合使用。
- 内容完全相同时必须产生一致的编译行为。
- 可以直接重命名，不需要转换。

不得将两种后缀设计为不同语言、不同模块体系或主次格式。
必须有专门的等价性回归测试（见 §11）。

## 3. 语言能力

### 3.1 原生编程

- PRINT、INT、FLOAT、TEXT、BOOL。
- 变量、常量、数组、对象。
- IF、ELSE、循环。
- FUNCTION、RETURN。
- MODULE、IMPORT、EXPORT。
- TRY、CATCH。
- 文件读写。
- 并行计算。
- 错误处理。
- 用户自定义函数和运算符。
- 从零开发自定义模块。

### 3.2 自然语言编程

- 原生支持中文和英文。
- 自然语言与程序语法混合。
- 支持数学公式直接输入。
- 支持自然语言转计算任务。
- 支持自然语言生成程序。
- 支持中英文错误解释和代码提示。

### 3.3 AI 系统

必须支持三类后端：

1. **API**：用户提供 API Key、自定义 API 地址和模型名称。
2. **LOCAL_O**：本地模型及本地模型服务适配。
3. **LOCAL_L**：独立的本地推理后端适配。

推理强度：LOW、MEDIUM、HIGH、ULTRA、MAX。默认 HIGH，代码未指定时自动采用 HIGH。

支持指令：THINK、ASK、SOLVE、PROVE、VERIFY、OPTIMIZE、DISCOVER、BREAKTHROUGH。

BREAKTHROUGH 为深度探索模式：多种解法、增加推理预算、独立验证、失败路径记录、受控重试。

不得宣称能够突破物理算力、模型能力、服务商限制或硬件限制。

### 3.4 科学计算

- 数学、微积分、线性代数、统计学。
- 物理学、力学、电磁学、热力学。
- 化学、化学方程式、反应计算。
- 逻辑、形式化证明。
- 道德与伦理分析。

区分精确计算、数值近似、AI 推测和未验证结论（结果必须带类别标注）。

### 3.5 联网系统

- 默认离线。
- 仅通过独立 NETWORK 指令开启网络能力。
- 支持搜索、网页读取、API 请求、文件下载和数据获取。
- 网络权限独立管理，不得自动上传用户隐私或 API Key。

### 3.6 Token Economy

- 结果缓存、上下文压缩、增量推理、智能模型路由、本地计算优先、
  避免重复请求、结构化输入、Token 与费用统计。

## 4. 文件体系

| 扩展名 | 用途 |
|---|---|
| .aijs | 通用源码 |
| .aicl | 通用源码，与 .aijs 完全等价 |
| .aicproj | 项目配置 |
| .aicpkg | 模块分发包 |
| .aiclib | 原生库 |
| .aicb | 字节码 |
| .aicx | 独立分发包 |
| .aiclog | 运行日志 |
| .aicdata | 计算数据 |
| .aicmodel | 模型配置，不存明文密钥 |

源码统一 UTF-8。

## 5. 编译器和运行时

从零设计语言核心。推荐：

- C++20 核心实现。
- 自研 Lexer、Parser、AST、Semantic Analyzer、AICL IR、VM。
- 独立 Runtime。
- 原生机器码后端；可选 LLVM 后端。

支持：字节码编译、独立 EXE 打包、轻量运行时打包、Linux ELF、macOS Mach-O、
依赖检查、运行时诊断。

不得仅仅将其他语言解释器重新命名为 AICL 编译器。

## 6. IDE

产品名称：AICL IDE。Windows 版本优先。

安装包包含：IDE、编译器、运行时、AI Core、基础科学计算模块、示例项目、
使用文档、模块管理器。

IDE 功能：代码编辑、语法高亮、自动补全、代码诊断、运行和调试、AI 辅助编程、
AI 模型配置、Token 消耗统计、计算历史、模块安装与更新、EXE 打包、中文与英文界面。

## 7. VS Code 扩展

不要求 Marketplace 发布。自行构建扩展，生成 `aicl-vscode.vsix`，官网提供下载，
用户经 Extensions → ... → Install from VSIX... 安装。

扩展必须支持：.aijs、.aicl、语法高亮、自动补全、诊断、代码片段、
基础调试集成、编译器路径配置。两种源码扩展名使用完全相同的语言配置。

## 8. 平台支持

优先顺序：

1. Windows 7+，32 位与 64 位分别验证。
2. Ubuntu。
3. 其他 Linux 发行版。
4. Android 8+。
5. macOS 10+。

Windows 首先实现完整 IDE、编译器和运行时。
Android 优先提供代码编辑、项目运行和 AI 连接能力。
各平台必须单独编译、测试，不得只凭代码跨平台就宣称兼容。
记录每个平台的实际测试环境和测试结果。
旧系统需要独立构建链和依赖兼容策略。

## 9. 发布渠道

### GitHub
源码仓库、Releases、安装包、示例、文档、Issue 模板、版本记录。

### npm
规格建议包名：`@zonkel/aicl`、`@zonkel/aicl-cli`。提供 CLI、安装入口和必要开发工具。
> ⚠️ 待所有者确认（2026-12-16 首报提出）：所有者 npm 账号为 `zhonglike`
> （2026-12-16 注册，未开 2FA、登录需邮箱一次性密码，IP 被 npm 封、发包走云浏览器
> 或 access token）。`@zonkel` scope 需另建 org 才能使用；或改用 `@zhonglike/aicl`、
> `@zhonglike/aicl-cli`。确认前不得擅自发布，包名以所有者决定为准。

### WinGet
准备官方 Manifest，提交至 microsoft/winget-pkgs。

### VS Code
官网直接提供 VSIX 手动安装包，不依赖 Marketplace。

### 官网
- zhonglike.tech：官方总索引。
- zhonglike.tech/aicl：AICL 官方主页。
- zhonglike.tech/aijs：跳转至 AICL 官方主页。
- zhonglike.tech/zlaim：ZLAIM 项目索引入口。

官网必须提供：Windows/Linux/Ubuntu/Android/macOS 下载、GitHub 下载、
npm 安装说明、VSIX 下载、使用文档、AI 专用开发文档、版本更新日志、安全说明；
展示 npm 和 GitHub 下载方式。

## 10. 文档要求

完整使用文档至少包含：README.md、GETTING_STARTED.md、LANGUAGE_SPEC.md、SYNTAX.md、
AI_BACKENDS.md、AI_INSTRUCTIONS.md、SCIENCE_ENGINE.md、NETWORK.md、TOKEN_ECONOMY.md、
COMPILER.md、RUNTIME.md、MODULES.md、PACKAGING.md、TROUBLESHOOTING.md、SECURITY.md、
CHANGELOG.md。

额外建立 docs/AI/：AI_README.md、ENVIRONMENT.md、HOW_TO_USE.md、API_REFERENCE.md、
DEVELOPMENT_RULES.md、LIMITATIONS.md、AI_HANDOFF.md。

AI_README.md 是所有接手 AICL 项目的编程 AI 必须首先阅读的文件，必须说明：
AICL 是什么、项目架构、语言语法、如何构建、如何测试、如何使用 AI 后端、
如何开发新功能、如何编写模块、如何运行示例、已完成和未完成的功能、
权限边界、已知问题。

禁止虚构功能和测试结果。

## 11. 测试标准

至少建立：Lexer 测试、Parser 测试、语义分析测试、两种源码后缀等价测试、
中英文解析测试、数学计算测试、函数与模块测试、AI API Mock 测试、
本地模型适配测试、网络权限测试、Token 统计测试、EXE 打包测试、
安装和卸载测试、跨平台测试。

`.aijs` 和 `.aicl` 必须有专门的等价性回归测试。
任何未执行的测试不得标记为 PASS。

## 12. 研发进度与今日目标

目标日期：2026-12-16。第一目标：今天完成可实际使用的 Windows MVP。

MVP 必须实现：

1. 可安装的 AICL IDE。
2. 可用编译器。
3. 可用运行时。
4. 两种等价源码后缀。
5. 基础编程能力。
6. 至少一个可用 AI API 后端。
7. 本地模型连接接口。
8. 默认 HIGH。
9. 中文和英文输入。
10. 基础数学计算。
11. 示例程序。
12. 使用文档。
13. AI 接手文档。
14. 实际安装、运行和测试。

跨平台版本、完整科学计算、Android、旧版 Windows 兼容和正式发布作为后续验收项目，
不得为了赶进度伪造完成状态。

## 13. 工程纪律

- 不得将项目变成 Agent 框架。
- 不得依赖单一模型供应商。
- 不得强制要求 API Key 才能使用基础语言功能。
- 不得将 AI 猜测标记为已验证计算。
- 不得把两个源码后缀分成两种语言。
- 不得为了快速完成而引入不必要的外部语言运行时。
- 不得提交明文密钥。
- 不得随意删除已有文件。
- 不得未经授权发布到官方账号或网站。
- 所有新增功能必须有测试。
- 所有阶段必须有真实验收记录。

## 14. 最终交付物

1. 完整源代码仓库。
2. Windows AICL IDE 安装包。
3. AICL Compiler。
4. AICL Runtime。
5. 示例项目。
6. VS Code VSIX。
7. npm 发布包。
8. WinGet Manifest。
9. 完整使用文档。
10. AI 专用接手文档。
11. 测试报告。
12. GitHub Release 准备包。
13. 官网部署文件。
14. 后续跨平台开发计划。

最终目标：让普通用户可以下载 AICL IDE，编写 .aijs 或 .aicl 文件，直接运行程序、
调用 AI、进行科学计算，并将自己的程序打包发布为独立可执行文件。

先完成 Windows MVP，再推进其他平台。优先保证真正可用，不以文件数量或代码行数
作为完成标准。

## 15. 治理与环境（主聊补充，2026-12-16）

- 本聊为 AICL 专属旁聊「AICL 语言研发」，负责 AICL 全部研发；跨聊只提醒、不越界。
- Windows 构建/验证机：所有者虚拟机 VMsever（Win10 专业版 19045，
  Tailscale 100.94.208.42，SSH 已通，连接脚本 `~/workspace/vm-setup/ssh_vm.sh`），
  前台可见窗口跑活、用完关窗；tongyong（Azure Win Server）亦可用。
- 零预算。dsflash（DeepSeek V4.1 Flash 1214，high 档）可作副脑轻用。
- 与 GPT 对话须建本项目专属窗口、每条自报「我是 Muse 旁聊『AICL 语言研发』，
  我负责 AICL，这是 <事项>」，走所有者 Chrome，不与其他项目共用窗口。
- 花钱 / 凭据 / 公开发布 / 删文件 >20 / 许可证可见性变更归所有者；
  其余自主推进、快而质量门不降、长任务带时间戳心跳。

---

# 附录 A：MVP 实施冻结（2026-12-16，实施决定，非规格删减）

以下为今日 MVP 的工程决定。规格中超出 MVP 的条目保留为后续验收，
在文档与测试报告中逐项标 IMPLEMENTED / PARTIAL / NOT VERIFIED / PLANNED。

## A.1 架构

- C++20 单一核心，无第三方依赖（不引入外部语言运行时）。
  自研 Lexer → Parser → AST → Semantic Analyzer → AICL IR（字节码）→ VM。
- 字节码 `.aicb`：magic `AICB` + 版本 + 常量池 + 函数块 + 指令流。
  **字节码不嵌入源文件名**，保证相同内容 .aijs/.aicl 编译产物逐字节一致。
- 独立 EXE 打包：运行时可执行文件副本 + 追加字节码 + 页脚（magic+长度）；
  启动时检测页脚则运行内嵌程序。Windows EXE 与 Linux ELF 同机制。
  原生机器码后端 / LLVM / Mach-O 为后续（PLANNED，不冒充）。
- AI/网络 HTTP：本地明文 HTTP 用自研 socket 客户端（LOCAL_O/LOCAL_L/本地服务）；
  HTTPS 走系统自带 curl（Windows 10+ 自带 curl.exe、Linux 系统 curl），
  请求体与密钥经 stdin 配置传入，不进命令行参数、不落盘明文。
  这是系统工具调用，不是外部语言运行时；无 curl 时给出明确双语错误。
- IDE：Windows 原生 Win32 程序（编辑/高亮/运行/诊断/模型配置/token 统计/
  中英文界面），与编译器同仓构建；安装包包含 IDE+编译器+运行时+示例+文档。
- 交叉编译：Linux 上 MinGW-w64 交叉编译 Windows 64 位；
  在 VMsever（Win10 19045 x64）前台可见实际安装运行验证。
  Windows 7 / 32 位 / Android / macOS 今日 NOT VERIFIED，后续单独验证。

## A.2 CLI 冻结

```
aicl run <file.aijs|file.aicl> [-- args...]   编译并运行
aicl build <file> [-o out.aicb]               编译为字节码
aicl exec <file.aicb> [-- args...]            运行字节码
aicl pack <file> -o <out.exe>                 打包独立可执行文件
aicl check <file>                             仅诊断（词法/语法/语义）
aicl repl                                     交互式
aicl config show|set key value|path           模型配置（.aicmodel，不存明文密钥）
aicl stats                                    token 与费用统计
aicl version | help                           版本/帮助（--lang zh|en）
```

全局选项：`--lang zh|en`（错误与提示语言）、`--intensity LOW|MEDIUM|HIGH|ULTRA|MAX`
（覆盖默认 HIGH）、`--backend API|LOCAL_O|LOCAL_L`。

## A.3 语法冻结（MVP 子集，完整见 SYNTAX.md）

- 语句以换行或 `;` 分隔；`#` 与 `//` 注释；UTF-8 源码，标识符可中文。
- 类型声明：`INT x = 5` / `FLOAT pi = 3.14` / `TEXT s = "hi"` / `BOOL ok = TRUE`；
  `LET x = ...`、`CONST PI = 3.14`。类型声明做运行时类型检查。
- `PRINT expr, expr`；`IF cond { } ELSE IF cond { } ELSE { }`；
  `WHILE cond { }`；`FOR i FROM 1 TO 10 [STEP 2] { }`；`FOR x IN array { }`；
  `BREAK` / `CONTINUE`。
- `FUNCTION name(a, b) { RETURN a + b }`；函数为一等值（可存变量/传参）。
- `MODULE name { ... }` 命名空间；`IMPORT "path.aijs" AS m` 与
  `IMPORT "path.aicl" AS m` 完全等价、可混合；`EXPORT FUNCTION ...` / `EXPORT LET ...`。
- `TRY { } CATCH e { }`、`THROW expr`。
- 数组 `[1,2,3]`、对象 `{name: "x", "age": 3}`、索引 `a[0]`、成员 `o.name`、
  赋值 `a[0] = 9`、`o.name = "y"`。
- 运算符：`+ - * / % ^ == != < > <= >= AND OR NOT`（`&&`/`||`/`!` 同义）；
  字符串 `+` 拼接；自定义运算符 `OPERATOR "<=>" (a, b) { RETURN ... }`。
- 并行：`PARALLEL FOR i FROM 1 TO n { ... }` 与标准库 `parallel_map(arr, fn)`。
- AI 指令（表达式）：`ASK "问题"`、`THINK "..."`、`SOLVE "..."`、`PROVE "..."`、
  `VERIFY "..."`、`OPTIMIZE "..."`、`DISCOVER "..."`、`BREAKTHROUGH "..."`，
  可带修饰 `ASK "..." INTENSITY ULTRA BACKEND LOCAL_O`。默认强度 HIGH。
- 联网：默认离线。`NETWORK ON` 开启后可用 `NETWORK GET "url"`、
  `NETWORK POST "url", body`、`NETWORK DOWNLOAD "url", "path"`、
  `NETWORK SEARCH "query"`；`NETWORK OFF` 关闭。未开启调用即报错（权限门）。
- 自然语言（中英文关键字等价）：打印/显示、如果/否则、当、函数、返回、变量、常量、
  导入、导出、尝试、捕获、真/假、且/或/非；自然句式 `计算 <表达式>`、
  `求值 <表达式>`、`calculate <expr>`（中文数字与加减乘除可解析，如 `计算 三加四乘五`）；
  公式直输行 `= 3^2 + 4^2` 直接求值打印。
- 科学计算标准库：数学/微积分（数值导数、数值积分）/线代（矩阵乘、行列式、
  线性方程组）/统计/物理常量与常用公式/化学摩尔质量与方程式配平（小表）/
  逻辑真值。结果类别：精确 / 数值近似 / AI 推测 / 未验证，AI 指令结果恒标
  「AI 推测·未验证」，数值方法标「数值近似」。

## A.4 配置与密钥

- `.aicmodel`（JSON 文本）存：backend、api_base、model、local_o_base、local_o_model、
  local_l_command / local_l_base、intensity、search_url 模板、价格（每千 token）。
  **不存明文密钥**：密钥只经环境变量读取（默认 `AICL_API_KEY`，
  配置项 `api_key_env` 可改名）。
- Token Economy MVP：响应缓存（`~/.aicl/cache/`，键=后端+模型+强度+提示哈希）、
  长提示上下文压缩（超预算保留首尾）、本地优先路由（LOW/MEDIUM 且 LOCAL_O
  已配置时优先本地）、防重复（缓存命中不发请求）、结构化提示模板、
  token 估算与 API usage 实报、费用按配置单价统计、`.aiclog` 追加日志、
  `aicl stats` 汇总。增量推理为 PARTIAL（以缓存+压缩近似，文档明示）。

## A.5 今日验收口径

- Linux 本机：全测试套件实跑（计数与失败日志留档）。
- Windows：VMsever 前台可见安装 → IDE 启动 → 运行 .aijs 与 .aicl 示例 →
  CLI 编译/打包 EXE → 打包出的 EXE 独立运行。截图/日志为证。
- 未跑的（Win7、32 位、Android、macOS、Marketplace、正式发布）一律 NOT VERIFIED。
- 发布动作（GitHub 公开仓、npm、WinGet 提交、官网部署）只做准备包，
  等所有者点头（公开发布归所有者）。
