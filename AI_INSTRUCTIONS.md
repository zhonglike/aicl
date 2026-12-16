# AI 指令 AI Instructions

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](SPEC.md)，MVP 冻结见其附录 A。

均为表达式，可赋值/打印；修饰 `INTENSITY LOW|MEDIUM|HIGH|ULTRA|MAX`（默认 HIGH）、`BACKEND API|LOCAL_O|LOCAL_L`。

| 指令 | 语义 | 结果类别 |
|---|---|---|
| ASK | 直接提问 | AI 推测·未验证 |
| THINK | 分步推理分析 | AI 推测·未验证 |
| SOLVE | 求解问题（数学/逻辑等） | AI 推测·未验证（精确计算请用标准库） |
| PROVE | 给出证明尝试 | AI 推测·未验证（非形式化验证） |
| VERIFY | 独立核查给定结论/解法 | AI 推测·未验证 |
| OPTIMIZE | 优化方案/代码/表达式 | AI 推测·未验证 |
| DISCOVER | 探索性发现/多角度 | AI 推测·未验证 |
| BREAKTHROUGH | 深度探索：多解法、增预算、独立验证、失败路径记录、受控重试 | AI 推测·未验证 |

```text
LET a = ASK "什么是熵"
LET b = BREAKTHROUGH "给出三种解法并互相验证: ..." INTENSITY MAX
```
纪律：不得宣称突破物理算力/模型能力/服务商限制/硬件限制；AI 猜测不得标已验证；生成程序须人工审阅再运行。强度只影响预算/重试/提示结构，不保证正确性。缓存命中不重复请求（见 TOKEN_ECONOMY.md）。
