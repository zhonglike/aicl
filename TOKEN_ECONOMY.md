# Token Economy

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](SPEC.md)，MVP 冻结见其附录 A。

目标：少花 token、少重复、可统计。MVP 机制：
- **结果缓存**：`~/.aicl/cache/`，键=后端+模型+强度+提示哈希；命中不发请求（防重复）。
- **上下文压缩**：长提示超预算保留首尾（PARTIAL：启发式截断，非语义压缩）。
- **本地优先路由**：LOW/MEDIUM 且 LOCAL_O 已配置时优先本地；智能路由完整版 PARTIAL。
- **结构化输入**：AI 指令按指令类型组装结构化提示模板。
- **增量推理**：PARTIAL，以缓存+压缩近似，文档明示，不冒充真增量。
- **统计**：token 估算 + API usage 实报（服务商返回时）、费用按 .aicmodel 配置单价（每千 token）估算、`.aiclog` 追加日志；`aicl stats` 汇总。估算与实报须区分标注。
```bash
aicl stats
aicl config set price_per_1k_tokens 0.01   # 键名以 aicl config show 实际输出为准
```
