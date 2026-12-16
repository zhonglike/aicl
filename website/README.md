# 官网部署文件

目标：GitHub Pages 仓库 `zhonglike/zhonglike.github.io`（zhonglike.tech）。

## 目录对应

| 本地文件 | 部署位置 | 线上地址 |
|---|---|---|
| `aicl/index.html` | 仓库 `aicl/index.html` | https://zhonglike.tech/aicl/ |
| `aicl/tutorial.html` | 仓库 `aicl/tutorial.html` | https://zhonglike.tech/aicl/tutorial.html |
| `aijs/index.html` | 仓库 `aijs/index.html` | https://zhonglike.tech/aijs/（跳转 /aicl/） |

## 说明

- 黑白简约、中文、自包含（内联 CSS，无外部 CDN/框架），移动端可读。
- `aicl/tutorial.html` 由 `docs/TUTORIAL.md`《AICL 入门到精通》转换生成；
  教程更新后需重新转换并同步部署。
- 下载链接指向 https://github.com/zhonglike/aicl/releases/latest
  （Windows 安装包/便携版/Linux/VSIX）；npm 命令 `npm install -g @zhonglike/aicl`。
- zhonglike.tech 总索引与 /zlaim 入口由主站维护，部署时确保总索引含 AICL 入口。
- 部署即公开发布，须经所有者确认后执行；未部署前不得宣称已上线。
