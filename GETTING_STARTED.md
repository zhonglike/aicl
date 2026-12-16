# 快速入门 Getting Started

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](SPEC.md)，MVP 冻结见其附录 A。

## 1. 安装（MVP）
Windows：运行 AICL IDE 安装包（包含 IDE、编译器、运行时、示例、文档），安装后可用 `aicl` 命令（以安装包实际行为与验收报告为准；正式发布前为准备包）。Linux/Ubuntu：使用构建产物 `aicl` 可执行文件。Android/macOS：PLANNED，NOT VERIFIED。

## 2. 第一个程序（.aijs 与 .aicl 任选，完全等价）
`hello.aijs`（改名为 `hello.aicl` 内容不变、行为一致）：
```text
PRINT "你好，AICL"
INT answer = 40 + 2
PRINT answer
```
```bash
aicl run hello.aijs
aicl check hello.aijs      # 仅诊断
aicl build hello.aijs -o hello.aicb
aicl exec hello.aicb
aicl pack hello.aijs -o hello.exe   # 独立可执行文件
aicl repl
```

## 3. 中英文与自然语言
```text
打印 "中文关键字与英文等价"
计算 三加四乘五
= 3^2 + 4^2
如果 5 大于 3 { 打印 "大" } 否则 { 打印 "小" }
```
注：`大于` 等自然比较词以 SYNTAX.md 与实测为准；不确定时用 `>`。

## 4. 配置 AI（可选；基础功能不强制 Key）
密钥只经环境变量读取，`.aicmodel` 不存明文密钥：
```bash
# Windows: setx AICL_API_KEY "你的key"（新开终端生效）；Linux: export AICL_API_KEY=...
aicl config set backend API
aicl config set api_base https://api.example.com/v1
aicl config set model your-model-name
aicl config show
aicl stats
```
程序中：`LET ans = ASK "用一句话解释重力"`（默认强度 HIGH；可加 `INTENSITY ULTRA BACKEND LOCAL_O`）。无 Key/未配置时给出双语友好错误，不影响基础编程。本地模型见 [AI_BACKENDS.md](AI_BACKENDS.md)。

## 5. 联网（默认离线）
```text
NETWORK ON
LET page = NETWORK GET "https://example.com"
NETWORK OFF
```
未 `NETWORK ON` 调用网络即报错（权限门）。见 [NETWORK.md](NETWORK.md)。

## 6. 示例
`examples/` 下 .aijs/.aicl 混合示例，逐个 `aicl run examples/<文件>`。示例实跑结果以主代理测试报告为准。
