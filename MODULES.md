# 模块 Modules

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](SPEC.md)，MVP 冻结见其附录 A。

```text
# lib.aicl
EXPORT FUNCTION greet(name) { RETURN "你好, " + name }
EXPORT LET version = "0.1.0"
# main.aijs（导入 .aicl 与导入 .aijs 完全等价，可混合、互导入）
IMPORT "lib.aicl" AS lib
PRINT lib.greet("AICL"), lib.version
MODULE Inner { EXPORT LET two = 2 }
```
- 自定义模块：任意 .aijs/.aicl 文件 EXPORT 后即可 IMPORT；后缀不决定模块体系。
- .aicpkg 模块分发包 / .aiclib 原生库 / 模块管理器（安装更新）：格式与工具随打包演进，MVP 为 PARTIAL/PLANNED，以 PACKAGING.md 与实现为准，不冒充完整生态。
- 导入路径相对当前文件解析（以实现为准）；循环导入应报错或安全处理（以测试为准）。
