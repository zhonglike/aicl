# AI_README — 接手 AICL 的编程 AI 必读首文件

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](../../SPEC.md)，MVP 冻结见其附录 A。

## AICL 是什么
AI-Native Universal Computing Language：从零独立 AI 原生通用编程语言（C++20 自研 Lexer/Parser/AST/语义/IR/VM/运行时/标准库），不是任何现有语言的修改/封装/套壳。权威规格 [../../SPEC.md](../../SPEC.md)（含附录 A MVP 冻结），冲突以 SPEC 为准。

## 最高优先级不变量
`.aijs` 与 `.aicl` 完全相同源码格式：同语法/编译器/运行时/标准库/AI 接口/高亮，可互导入混合，内容相同编译行为一致（字节码不嵌入源文件名），直接重命名。**任何改动不得拆双后缀**，并须跑等价性回归测试。

## 架构
Lexer → Parser → AST → Semantic Analyzer → AICL IR（字节码 .aicb）→ VM；标准库、AI 三后端（API/LOCAL_O/LOCAL_L）、NETWORK 权限门、Token Economy 在运行时。HTTPS 走系统 curl（stdin 传密钥），本地 HTTP 自研 socket。IDE 为 Windows 原生 Win32；VSIX 在 vscode/。目录：src/ 核心、ide/ IDE（主代理维护）、examples/、docs/AI/、packaging/、website/、dist/ 产物。

## 语法速览
见 [../../SYNTAX.md](../../SYNTAX.md)。要点：INT/FLOAT/TEXT/BOOL/LET/CONST、PRINT、IF/ELSE、WHILE、FOR FROM..TO/FOR IN、FUNCTION/RETURN、MODULE/IMPORT/EXPORT、TRY/CATCH/THROW、数组/对象、OPERATOR 自定义运算符、PARALLEL FOR、AI 八指令（默认 HIGH）、NETWORK ON/OFF、中文关键字与 计算/公式直输。

## 构建与测试
构建命令以仓库构建脚本/CMake 与 [ENVIRONMENT.md](ENVIRONMENT.md) 为准（核心由主代理维护，勿虚构命令结果）。测试须覆盖 Lexer/Parser/语义/双后缀等价/中英文/数学/函数模块/AI Mock/本地模型适配/网络权限/token 统计/EXE 打包/安装卸载/跨平台；未执行不得标 PASS；新功能必须有测试；每阶段留真实验收记录（环境+计数+失败日志）。

## AI 后端
[../../AI_BACKENDS.md](../../AI_BACKENDS.md)：.aicmodel 不存明文密钥，Key 只经环境变量 AICL_API_KEY（api_key_env 可改名）。默认 HIGH。AI 输出标「AI 推测·未验证」。

## 开发新功能 / 写模块 / 跑示例
新功能：先对 SPEC 查条目→实现→加测试→更新 SYNTAX/API_REFERENCE/CHANGELOG→标注状态。模块：.aijs/.aicl 文件 EXPORT 后 IMPORT（见 ../../MODULES.md）。示例：`aicl run examples/<文件>`（.aijs/.aicl 等价）。

## 已完成 / 未完成（MVP 口径，细节以测试报告为准）
已纳入 MVP：核心语言子集、双后缀、基础数学科学库、AI API 后端+本地接口、默认 HIGH、中英输入、示例、文档、IDE+安装包、VSIX、EXE 打包。未完成/NOT VERIFIED：Win7、32 位、Android、macOS、原生机器码/LLVM、完整科学计算、正式发布（GitHub/npm/WinGet/官网只备包）、npm scope 待所有者定、许可证待所有者定。

## 权限边界
花钱/凭据/公开发布/删文件>20/许可证可见性变更归所有者，未经授权不发布到官方账号/网站、不提交明文密钥、不随意删文件、不把项目做成 Agent 框架、不依赖单一供应商、不强制 Key 用基础功能、不把 AI 猜测标已验证、不为赶工引入外部语言运行时。跨聊只提醒不越界；与 GPT 对话用本项目专属窗口并自报家门（见 SPEC §15）。

## 已知问题
见 [LIMITATIONS.md](LIMITATIONS.md) 与 [AI_HANDOFF.md](AI_HANDOFF.md)；发现新问题先记录再修，禁止虚构功能与测试结果。
