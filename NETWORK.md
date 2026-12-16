# 联网 Network

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](SPEC.md)，MVP 冻结见其附录 A。

默认离线。仅独立 `NETWORK` 指令开启，权限独立管理；不自动上传用户隐私或 API Key（Key 只用于用户配置的 AI API 请求头，经 stdin 传给系统 curl，不进命令行）。

```text
NETWORK ON
LET page = NETWORK GET "https://example.com"
LET r = NETWORK POST "https://example.com/api", "body"
NETWORK DOWNLOAD "https://example.com/f.txt", "f.txt"
LET hits = NETWORK SEARCH "query"
NETWORK OFF
```
- 未 `NETWORK ON` 调用任何网络操作即报错（权限门，有专门测试，结果以报告为准）。
- SEARCH 经配置的 search_url 模板（.aicmodel）；未配置时友好报错，不内置偷偷联网。
- HTTPS 走系统 curl；本地 HTTP 自研 socket。下载路径由程序指定，运行前请审阅来源（见 SECURITY.md）。
