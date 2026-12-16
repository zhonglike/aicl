# AI_HANDOFF — 交接记录
- 2026-12-16：立项，SPEC.md 落盘（含附录 A MVP 冻结）。分工：主代理核心 src/+IDE ide/；并行子代理文档/示例/VSIX/发布准备包（本文所在批次）。
- 待主代理实跑：examples/ 全部示例、等价性回归、AI Mock、网络权限、token 统计、EXE 打包、VMsever 安装运行；结果写入测试/验收报告，未跑不标 PASS。
- 待所有者定：npm scope（@zonkel 建 org vs @zhonglike）、许可证、公开发布点头（GitHub/npm/WinGet/官网）。
- 接手顺序：读 AI_README.md → SPEC.md → SYNTAX.md/API_REFERENCE.md → 本文件 → LIMITATIONS.md。

## 2026-12-16 MVP 验收状态（主代理补记）

- Linux 测试套件 42/42 PASS；Windows VMsever（Win10 19045 x64）前台实测
  安装/IDE/CLI/打包 EXE/文件关联/卸载/重装通过。详见根目录 TEST_REPORT.md。
- 产物：dist/AICL-Setup-0.1.0.exe、dist/AICL-0.1.0-portable.zip、
  dist/aicl.exe、dist/AICL-IDE.exe、dist/aicl（Linux）、dist/aicl-vscode.vsix。
- 待所有者定：npm scope（@zonkel 建 org 或 @zhonglike）、许可证、
  公开发布（GitHub/npm/WinGet/官网）点头。
- NOT VERIFIED：Win7/32 位/Android/macOS/其他 Linux/VS Code 真机装 VSIX/
  真实云端 API Key/LOCAL_L 真实引擎。不得宣称完成。
