# DEVELOPMENT_RULES — 开发纪律
1. .aijs/.aicl 完全等价为最高优先级，任何改动跑等价性回归；字节码不嵌入源文件名。
2. 不做 Agent 框架、不依赖单一供应商、不强制 Key 用基础功能、不把 AI 猜测标已验证、不为赶工引入外部语言运行时。
3. 不提交明文密钥（.aicmodel 无密钥、Key 只走环境变量）；不随意删文件；未经授权不发布官方账号/网站。
4. 新功能必须有测试；未执行测试不得标 PASS；每阶段真实验收记录（环境/计数/失败日志）。
5. 状态诚实：IMPLEMENTED/PARTIAL/PLANNED/NOT VERIFIED 逐项标注；禁止虚构功能与测试结果。
6. 花钱/凭据/公开发布/删文件>20/许可证可见性变更归所有者；跨聊只提醒；GPT 对话专属窗口+自报家门。
7. 文档与实现同步：改语法/CLI/标准库须同步 SYNTAX.md、API_REFERENCE.md、CHANGELOG.md。
