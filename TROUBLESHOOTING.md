# 排障 Troubleshooting

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](SPEC.md)，MVP 冻结见其附录 A。

| 现象 | 处理 |
|---|---|
| `aicl` 命令找不到 | 确认安装目录在 PATH；或用完整路径运行 aicl.exe；重开终端 |
| AI 指令报未配置/无 Key | 设环境变量 AICL_API_KEY；`aicl config show` 核对 backend/api_base/model；或改用 LOCAL_O。基础功能无需 Key |
| HTTPS 失败/无 curl | Win10+ 自带 curl.exe；Linux 装系统 curl；检查网络与 api_base |
| NETWORK 报错 | 先 `NETWORK ON`；SEARCH 需配置 search_url |
| .aijs/.aicl 行为不一致 | 属最高优先级缺陷：保留两文件与 `aicl build` 产物哈希，提 Issue（等价性回归） |
| 中文乱码 | 源码须 UTF-8；Windows 终端切 UTF-8 代码页（chcp 65001）后重试 |
| 类型错误 | INT/FLOAT/TEXT/BOOL 声明做运行时检查；改声明或用 int()/float()/str() 转换 |
| 打包 EXE 无法运行 | 确认目标机同平台/架构；杀毒软件拦截未签名 exe 时核对来源哈希；跨平台 NOT VERIFIED |
错误语言：`aicl --lang en run app.aijs` / `--lang zh`。
