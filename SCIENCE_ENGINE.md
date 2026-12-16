# 科学计算 Science Engine

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](SPEC.md)，MVP 冻结见其附录 A。

## MVP 已纳入（以测试报告为准）
- 数学：abs/sqrt/pow/exp/log/log10/三角/ floor/ceil/round/min/max，常量 PI/E。
- 数值微积分：derivative（数值导数）、integrate（数值积分）——**数值近似**，签名见 API_REFERENCE。
- 线性代数：mat_mul、det、solve_linear（数组表示矩阵/向量）。
- 统计：sum/mean/median/stdev/variance。
- 物理：常用常量与公式经标准库/示例提供（具体清单以实现为准，未列明的不宣称）。
- 化学：molar_mass、balance_equation（小表：常见元素/方程式），超出小表应报错而非猜测。
- 逻辑：AND/OR/NOT 与真值判断；形式化证明引擎 PLANNED（PROVE 仅 AI 尝试，未验证）。
- 道德伦理分析：经 AI 指令讨论，标 AI 推测·未验证；独立框架 PLANNED。

## 结果类别（强制区分）
精确计算（整数/有理运算与标准库确定性函数在浮点精度内）· 数值近似（导数/积分/迭代法）· AI 推测 · 未验证结论。文档与输出不得把后三者写成已验证。
完整科学计算（符号微积分、偏微分、电磁/热力学全套、反应动力学）为后续验收，PARTIAL/PLANNED。
