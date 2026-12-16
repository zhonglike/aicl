# npm 包（准备包，未发布）
> ⚠️ scope 待所有者定：规格建议名 `@zonkel/aicl`、`@zonkel/aicl-cli`，但所有者 npm 账号为 `zhonglike`；`@zonkel` 需另建 org，或改用 `@zhonglike/aicl`（本模板占位）。确认前不得发布。
用法（发布后）：`npm install -g @zhonglike/aicl` 然后 `aicl run hello.aijs`（.aicl 等价）。
结构：bin/aicl.js 启动器按平台选 binaries/<platform>-<arch>/aicl(.exe) 原生二进制，透传参数与退出码；发布前把各平台实测二进制放入 binaries/ 并核对。许可证待所有者定（package.json 暂 UNLICENSED 占位）。
