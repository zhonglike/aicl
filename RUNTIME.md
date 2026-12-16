# 运行时 Runtime

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](SPEC.md)，MVP 冻结见其附录 A。

独立 VM 执行 AICL IR：值系统（INT/FLOAT/TEXT/BOOL/数组/对象/函数）、作用域、模块、TRY/CATCH、并行（PARALLEL FOR / parallel_map）、文件读写、AI 后端调用、NETWORK 权限门、token 统计与 .aiclog 日志。
- 轻量运行时打包：`aicl pack` 生成独立可执行文件（运行时副本+内嵌字节码+页脚），目标机无需装 AICL（同平台/架构；跨平台打包 NOT VERIFIED）。
- 运行时诊断：双语错误（--lang zh|en），含位置信息（以实现为准）。
- 平台：Win10 x64 以 VMsever 实测为准；Win7/32 位/Android/macOS NOT VERIFIED，不得凭跨平台宣称兼容。
