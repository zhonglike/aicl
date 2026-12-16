# ENVIRONMENT — 环境
> 状态：以实测记录为准；未测环境标 NOT VERIFIED。
- 核心：C++20，无第三方依赖；HTTPS 依赖系统 curl（Win10+ 自带 curl.exe / Linux curl），本地 HTTP 自研 socket。
- Windows 验证机：VMsever（Win10 专业版 19045 x64），前台可见窗口跑活、用完关窗；交叉编译 MinGW-w64（Linux 侧）。
- Linux：Ubuntu 构建/测试核心；其他发行版 NOT VERIFIED。
- Windows 7 / 32 位 / Android 8+ / macOS 10+：PLANNED，NOT VERIFIED，旧系统需独立构建链与依赖策略。
- 密钥环境变量：AICL_API_KEY（api_key_env 可改名）；配置 ~/.aicl/ 下 .aicmodel、cache/、日志 .aiclog（确切路径以 `aicl config path` 为准）。
- 构建/测试命令：以仓库构建脚本/CMake 为准，运行后把环境、计数、失败日志写入验收记录；本文不预填结果。
