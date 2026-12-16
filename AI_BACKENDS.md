# AI 后端 AI Backends

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](SPEC.md)，MVP 冻结见其附录 A。

三后端，基础语言功能不强制 Key；不依赖单一供应商。默认强度 HIGH。

| 后端 | 用途 | 配置（.aicmodel） |
|---|---|---|
| API | 远程 API（用户 Key/自定义地址/模型名） | backend=API, api_base, model, api_key_env（默认 AICL_API_KEY） |
| LOCAL_O | 本地模型服务适配（如 Ollama 类本地服务） | local_o_base, local_o_model |
| LOCAL_L | 独立本地推理后端适配（本地引擎命令/本地服务） | local_l_command 或 local_l_base |

```bash
aicl config set backend API
aicl config set api_base https://api.example.com/v1
aicl config set model your-model
aicl config show
aicl config path
# 密钥只走环境变量，不进 .aicmodel、不进命令行、不落盘明文：
# Windows: setx AICL_API_KEY "..."；Linux: export AICL_API_KEY=...
aicl --backend LOCAL_O run hello.aijs
aicl --intensity ULTRA run hello.aijs
```
实现说明（MVP）：本地明文 HTTP 用自研 socket 客户端；HTTPS 走系统自带 curl（Win10+ curl.exe / Linux curl），请求体与密钥经 stdin 配置传入。无 curl 时双语报错。LOCAL_L 的具体引擎协议以实现与 [docs/AI/API_REFERENCE.md](docs/AI/API_REFERENCE.md) 为准，未接真实引擎前标 PARTIAL/NOT VERIFIED。
路由：LOW/MEDIUM 且 LOCAL_O 已配置时本地优先（Token Economy）。失败/未配置：双语友好错误，程序可用 TRY/CATCH 捕获。AI 输出恒标「AI 推测·未验证」。

## 程序内填 Key：AIAPI 与 think

```aicl
AIAPI((https://api.deepseek.com), sk-你的密钥, high)
think((max))
LET ans = ASK "用一句话解释重力"
```

- `AIAPI((地址), 密钥, 强度[, 模型])`：地址、密钥、强度都可不加引号；密钥仅存内存、不写入配置文件。强度 low/medium/high/ultra/max。
- `think((max))`：单独修改思考强度，之后所有 AI 指令生效。
- CLI REPL 中 Shift+Enter 换行不执行，Enter 提交。
