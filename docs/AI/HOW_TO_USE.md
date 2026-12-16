# HOW_TO_USE — 使用指南（AI 速查）
```bash
aicl run app.aijs            # 与 app.aicl 完全等价
aicl run app.aicl -- arg1
aicl check app.aijs
aicl build app.aijs -o app.aicb && aicl exec app.aicb
aicl pack app.aijs -o app.exe
aicl repl
aicl config show|set <key> <value>|path
aicl stats
aicl version | help
# 全局: --lang zh|en --intensity LOW|MEDIUM|HIGH|ULTRA|MAX --backend API|LOCAL_O|LOCAL_L
```
写程序要点见 ../../SYNTAX.md；AI 指令默认 HIGH、结果未验证；联网先 NETWORK ON；密钥只走环境变量。示例在 ../../examples/。
