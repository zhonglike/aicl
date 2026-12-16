# AICL IDE（Windows 原生）

AICL IDE 0.1.0：单文件 Win32 原生程序（`aicl_ide.cpp`，无第三方依赖），
与同目录的 `aicl.exe`（编译器/运行时）配合工作。
`.aijs` 与 `.aicl` 在 IDE 中是同一语言：同一打开/保存过滤器、同一高亮、
同一运行路径，可直接重命名互换。

## 功能

- **编辑**：RichEdit 多行编辑器，UTF-8 读写（内部宽字符；读时容忍 BOM，
  写时不写 BOM）；关键字高亮（英文关键字大小写不敏感 + 中文关键字：
  打印/如果/函数/计算等；注释、字符串、数字分色），输入后 400ms 防抖重绘，
  保留光标与滚动位置。文件超过 20 万字符时跳过高亮以保证输入流畅。
- **文件**：新建 / 打开 / 保存 / 另存为（Ctrl+N/O/S），未保存关闭时提示；
  命令行传入文件路径直接打开（供文件关联双击使用）。
- **运行**：F5 运行、检查（诊断）、编译为 `.aicb`、打包独立 EXE，
  均调用同目录 `aicl.exe`，stdout+stderr 合并显示在下方输出窗格；
  异步执行不卡界面，120 秒超时自动终止并明示。已命名文件运行前先保存
  到原路径（保证相对 IMPORT 可解析）；未命名缓冲先存到系统临时目录的
  `aicl_ide_temp.aijs` 再运行。
- **模型配置**：对话框设置 backend（API / LOCAL_O / LOCAL_L）、api_base、
  model、local_o_base、local_o_model、local_l_command、intensity
  （LOW/MEDIUM/HIGH/ULTRA/MAX，默认 HIGH）、api_key_env；
  打开时经 `aicl config show` 读取现值（尽力解析 `key=value` 或 JSON 式输出，
  解析不到用默认值并在输出窗格明示），保存时逐项 `aicl config set` 写入，
  空字段表示不修改。**不存明文密钥**：界面只填环境变量名
  （默认 `AICL_API_KEY`），密钥本体由用户在系统环境变量中设置。
- **Token 统计**：调用 `aicl stats` 显示在输出窗格。
- **示例菜单**：扫描同目录 `examples/` 下的 `.aijs`/`.aicl` 文件；
  文件夹不存在或为空时菜单项灰显并注明。
- **中英文界面**：语言菜单切换整套菜单/对话框/状态栏文案；
  首次启动按系统 UI 语言默认（中文系统→中文，其余→英文）。
- **状态栏**：当前文件（含未保存 `*` 标记）、「.aijs 与 .aicl 完全等价」
  提示、就绪/运行中状态。编辑区与输出区之间的分隔条可拖动。

## 构建

在 Linux 上用 MinGW-w64 交叉编译（静态链接，产物无运行时 DLL 依赖）：

```bash
bash ide/build_ide.sh        # 产物 dist/AICL-IDE.exe
# 缺工具链时脚本会明确报错；安装：sudo apt-get install -y g++-mingw-w64-x86-64
```

等价手动命令：

```bash
x86_64-w64-mingw32-g++ -O2 -std=c++20 -static -mwindows -municode \
  ide/aicl_ide.cpp -o dist/AICL-IDE.exe \
  -lcomctl32 -lgdi32 -lcomdlg32 -lshell32 -luser32 -lkernel32
```

安装包与便携 zip 见 `packaging/windows/build_installer.sh`
（NSIS 脚本 `packaging/windows/installer.nsi`：安装到
`Program Files\AICL`、开始菜单快捷方式、`.aijs`/`.aicl` 同一 ProgID
`AICL.Source` 文件关联、可选加入系统 PATH、可选桌面快捷方式、卸载器）。

## 已知限制（如实标注）

- **验证状态**：目标 Windows 10 x64 先行；Windows 7、32 位 **NOT VERIFIED**，
  后续单独构建验证，不得凭交叉编译宣称兼容。
- 高亮为词法级着色（非语义级），超大文件（>20 万字符）跳过高亮；
  无自动补全、无断点调试（MVP 范围外，后续迭代；诊断经 `aicl check` 提供）。
- 运行/检查的输出在命令结束后一次性显示（非实时流式），长任务期间
  状态栏显示「运行中」，120 秒超时终止。
- 模型配置读取依赖 `aicl config show` 输出可被 `key=value`/JSON 式解析；
  若核心输出格式变更需同步更新 `cfgValue()` 解析。
- IDE 不向子进程传 `--lang`（避免与核心 CLI 参数位置约定冲突），
  `aicl.exe` 的输出语言由核心自身默认/配置决定。
- 无图标资源（使用系统默认图标）；文件关联图标同理，后续补 `.ico`。
- 未命名缓冲运行走临时文件，相对路径 IMPORT 在此情形下以临时目录为基准。
