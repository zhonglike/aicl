# 打包 Packaging

> 状态口径：IMPLEMENTED=已实现（仍须以测试报告为准） · PARTIAL=部分实现 · PLANNED=计划中 · NOT VERIFIED=未在目标环境实测。未执行的测试不得标 PASS。规格全文见 [SPEC.md](SPEC.md)，MVP 冻结见其附录 A。

## 程序打包
```bash
aicl build app.aijs -o app.aicb     # 字节码
aicl pack app.aijs -o app.exe       # 独立 EXE（运行时+内嵌字节码）
aicl pack app.aicl -o app.exe       # 与 .aijs 完全等价
```
机制：运行时可执行文件副本 + 追加字节码 + 页脚（magic+长度），启动检测页脚运行内嵌程序。Windows EXE 与 Linux ELF 同机制；macOS Mach-O PLANNED。跨平台交叉打包 NOT VERIFIED。

## 文件体系状态
| 扩展名 | 用途 | MVP 状态 |
|---|---|---|
| .aijs/.aicl | 通用源码（等价） | IMPLEMENTED（测试为准） |
| .aicb | 字节码 | IMPLEMENTED |
| .aicmodel | 模型配置（无明文密钥） | IMPLEMENTED |
| .aiclog | 运行日志 | IMPLEMENTED/PARTIAL |
| .aicproj | 项目配置 | PARTIAL/PLANNED |
| .aicpkg/.aiclib/.aicx/.aicdata | 分发包/原生库/独立分发/数据 | PLANNED/PARTIAL |

## 发布打包（准备包，未发布）
IDE 安装包、VSIX、npm、WinGet、GitHub Release、官网文件均只做准备，等所有者点头。见 packaging/README.md。
