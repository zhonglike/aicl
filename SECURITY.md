# 安全 Security

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](SPEC.md)，MVP 冻结见其附录 A。

- **密钥**：.aicmodel 不存明文密钥；Key 只经环境变量（默认 AICL_API_KEY）读取，经 stdin 传给系统 curl，不进命令行参数、不落盘、不自动上传。切勿把 Key 写进源码/仓库/聊天。
- **联网**：默认离线，NETWORK 指令独立开启；不自动上传隐私。运行他人程序前审阅 NETWORK/DOWNLOAD/文件读写语句。
- **AI 输出**：恒为 AI 推测·未验证；生成代码须人工审阅再运行；不宣称突破算力/模型/服务商/硬件限制。
- **打包程序**：pack 生成的 exe 未签名（MVP），分发时附 SHA256 供核对；只运行可信来源程序。
- **发布**：GitHub/npm/WinGet/官网发布须所有者授权；npm scope 待定，防仿冒包名以官网公告为准（发布后）。
- 漏洞报告：经 GitHub Issue（仓库公开后）或所有者渠道；勿公开贴出密钥。
