# 编译器 Compiler

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](SPEC.md)，MVP 冻结见其附录 A。

C++20 自研：Lexer → Parser → AST → Semantic Analyzer → AICL IR（字节码）→ VM。无第三方语言运行时；不得把其他语言解释器改名冒充。
- `aicl check <file>`：词法/语法/语义诊断（双语 --lang）。
- `aicl build <file> [-o out.aicb]`：字节码（magic AICB+版本+常量池+函数块+指令流）。**不嵌入源文件名**，相同内容 .aijs/.aicl 产物逐字节一致（等价性回归测试）。
- `aicl run`：编译并运行；`aicl exec <file.aicb>`：运行字节码；`aicl pack`：独立 EXE（见 PACKAGING.md）。
- 原生机器码后端 / LLVM 后端：PLANNED，不冒充已实现。依赖检查/运行时诊断随 MVP 基础版，完整版 PARTIAL。
构建方式以仓库构建脚本/CMake（主代理维护）与 docs/AI/ENVIRONMENT.md 为准；本文不虚构构建命令结果。
