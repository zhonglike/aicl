# AICL 0.1.0 测试报告（2026-12-16）

未执行的测试不标 PASS。状态词：PASS（实跑通过）/ NOT VERIFIED（未跑）/ PARTIAL。

## Linux 本机（Ubuntu 24.04, g++ 13.3, C++20）

`tests/run_tests.sh ./dist/aicl` → **43 passed, 0 failed**（-O2 正式构建复跑一致；含 LOCAL_L 命令协议测试替身引擎）。

覆盖：基础编程（类型/控制流/函数递归/数组对象）、中英文与自然句
（`计算 三加四乘五`=23、公式直输、中文标识符/比较词）、数学科学
（导数/积分/矩阵/行列式/线性方程组/摩尔质量/方程式配平）、TRY/CATCH、
自定义运算符、并行（parallel_map）、模块混合导入（.aijs 主文件导入
.aicl 模块与 .aijs 模块）、文件与 .aicdata 读写、诊断与中英文错误、
.aicpkg 打包列举。

**双后缀等价性专门回归（SPEC §2）**：
- 相同内容 hello.aijs / hello.aicl 编译产物 .aicb **逐字节一致**（cmp）；
- 两者运行输出完全一致；
- basics.aicl 改名 basics.aijs 直接运行正常。
- 首跑曾失败（字节码嵌源文件名），已修复并回归通过。

**AI 后端（Mock 服务器，tests/mock_ai.py）**：
- API 后端（OpenAI 兼容 /v1/chat/completions）ASK 返回并带
  「AI 推测 · 未验证」标注；usage token 计入统计；
- LOCAL_O（Ollama /api/generate）ASK INTENSITY LOW 返回；
- BREAKTHROUGH MEDIUM 多策略 + 独立验证输出；
- 缓存命中计入 `aicl stats`（缓存命中无需 Key，属 Token Economy 预期行为）；
- 无 Key 时双语明确报错（指明环境变量名，基础功能不受影响）；
- `aicl config set api_key ...` 被拒绝（.aicmodel 不存明文密钥）。

**网络权限**：默认离线，NETWORK GET 未开启时抛 E_NETWORK_PERMISSION；
NETWORK ON 后对本地 Mock 服务器 GET 成功，NETWORK OFF 关闭。

**打包**：`aicl pack` 生成独立可执行文件并直接运行输出正确；
`aicl build` + `aicl exec` 字节码运行正确。

**示例**：examples/ 全部 13 个源码文件逐个实跑通过（ai_ask 无 Key 时
按设计友好报错并退出码 0）。

## Windows（VMsever，Win10 专业版 19045 x64，前台可见窗口）

- MinGW-w64 posix 交叉编译 `aicl.exe`（3,464,876 字节，静态链接）、
  原生 Win32 `AICL-IDE.exe`（785,169 字节）。
- NSIS 用户级安装包 `AICL-Setup-0.1.0.exe`（1,044,341 字节，
  SHA256 A771EA441CE459F1719C1E308B7735EF59A9FF009C077BEDBCC0984BE5B596F3）
  传至 VMsever，前台 Windows Terminal 窗口中静默安装，退出码 0，
  装到 `%LOCALAPPDATA%\Programs\AICL`（IDE+编译器+示例+文档+卸载器）。
- CLI 实测（输出重定向文件核对 UTF-8 字节）：version、hello.aijs、
  hello.aicl、fibonacci.aicl、check、config show、build+exec、
  pack 独立 EXE 运行，全部正确。
- IDE 前台启动打开 hello.aijs，中文菜单/语法高亮/状态栏正常
  （截图 docs/evidence/windows-ide-vmsever-2026-12-16.png）。
- 文件关联：.aijs 与 .aicl 注册表均指向同一 ProgID `AICL.Source`。
- 卸载：前台窗口运行 Uninstall.exe /S 后安装目录清除（UNINSTALLED-OK）；
  随后重装并重新打开 IDE，停留在可用状态。
- 注：PowerShell transcript 中中文曾出现重影，系 PS 5.1 记录编码假象；
  重定向文件字节核对为正确 UTF-8。SSH 会话内直接跑卸载器无效
  （会话隔离），须前台交互会话。

## NOT VERIFIED / PARTIAL（不得宣称完成）

- Windows 7：NOT VERIFIED。Windows 32 位：aicl32.exe 与 AICL-IDE32.exe 已构建，
  aicl32.exe 在 VMsever Win10 x64（WOW64）实跑 hello.aicl 输出正确；
  32 位操作系统本身与 IDE32 启动 NOT VERIFIED。
- Ubuntu 以外 Linux 发行版、Android 8+、macOS 10+：NOT VERIFIED。
- VSIX 在真实 VS Code 中安装：NOT VERIFIED（仅结构/JSON/语法校验）。
- 真实云端 AI API（HTTPS 经系统 curl）：PARTIAL——代码路径已实现，
  本机仅 Mock HTTP 实测；真实 Key 未测（不擅自使用所有者凭据）。
- LOCAL_L 独立推理引擎实测：PARTIAL——命令协议已用测试替身引擎实测通过
  （stdin 提示→stdout 回答），未接真实本地模型引擎验证。
- 原生机器码后端 / LLVM / Mach-O：PLANNED（当前为字节码 VM +
  运行时打包 EXE/ELF）。
- 完整科学计算（符号微积分、形式化证明引擎、伦理分析引擎）：
  PARTIAL——数值方法与常用公式已实现，符号/证明走 AI 指令并标未验证。
- GitHub 公开仓 / npm 发布 / WinGet 提交 / 官网部署：仅准备包，
  等所有者点头（npm scope 待定：@zonkel 需建 org 或改 @zhonglike）。
- 许可证：待所有者定，未选。

- Linux 静态版 dist/aicl-linux-static 已构建并实跑（getaddrinfo 有 glibc
  静态链接警告，DNS 解析在异版 glibc 上可能受限）；其他发行版 NOT VERIFIED。

## 0.1.1 追加验证（2026-12-16）
- Linux 测试套件 47 passed, 0 failed（新增 conversions/MODULE 导出回归 4 项）。
- 教程 55 个 aicl 代码块实跑：除 AI 无 Key 预期报错与联网示意块外全部通过，预期输出已校对。
- VMsever Win10 前台实测：0.1.1 安装包覆盖安装（自动关闭旧 IDE）退出码 0；IDE 高亮颜色正确；F5 单独控制台窗口运行 hello.aijs 输出正确、退出码 0 显示。截图 docs/evidence/aicl_ide_011_colors.png、aicl_ide_011_runwindow.png。
