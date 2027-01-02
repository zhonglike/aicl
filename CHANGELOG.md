# 更新日志 Changelog

## 0.2.16 — 2027-01-02
- 标准库新增 3 个函数：`iqr(数字数组)` 返回四分位距（Q3-Q1，线性插值，空数组报错）；`mad(数字数组)` 返回中位数绝对偏差（空数组报错）；`trimmed_mean(数字数组, 比例)` 返回截尾平均（比例须在 0 到 0.5 之间、不含 0.5，空数组报错）。
- 新增示例 examples/stdlib0216.aijs 与回归测试。

## 0.2.15 — 2027-01-01
- 标准库新增 3 个函数：`covariance(数字数组, 数字数组)` 返回总体协方差（两数组长度须相同，空数组报错）；`correlation(数字数组, 数字数组)` 返回皮尔逊相关系数（长度须相同，常量数组报错）；`weighted_mean(数字数组, 权重数组)` 返回加权平均（长度须相同，权重和不能为 0）。
- 新增示例 examples/stdlib0215.aijs 与回归测试。

## 0.2.14 — 2026-12-31
- 标准库新增 3 个函数：`geometric_mean(数字数组)` 返回几何平均（元素须为正数，空数组报错）；`harmonic_mean(数字数组)` 返回调和平均（元素须为正数，空数组报错）；`rms(数字数组)` 返回均方根（空数组报错）。
- 新增示例 examples/stdlib0214.aijs 与回归测试。

## 0.2.13 — 2026-12-30
- 标准库新增 3 个函数：`argmin(数字数组)` 返回最小值的下标（并列取先出现者，空数组报错）；`argmax(数字数组)` 返回最大值的下标（并列取先出现者，空数组报错）；`normalize(数字数组)` 返回最小-最大归一化到 0–1 的数组（空数组返回空数组，常量数组全为 0）。
- 新增示例 examples/stdlib0213.aijs 与回归测试。

## 0.2.12 — 2026-12-29
- 标准库新增 3 个函数：`dot(数字数组, 数字数组)` 返回点积（两数组长度须相同，空数组返回 0）；`transpose(数组的数组)` 返回转置（各行长度须相同，空数组返回空数组）；`moving_average(数字数组, 窗口)` 返回滑动窗口平均数组（窗口须为正整数，窗口大于长度返回空数组）。
- 新增示例 examples/stdlib0212.aijs 与回归测试。

## 0.2.11 — 2026-12-28
- 标准库新增 3 个函数：`cumprod(数字数组)` 返回前缀积数组（空数组返回空数组）；`quantile(数字数组, q)` 返回 q 分位数（q 在 0 到 1 之间，排序后线性插值，空数组报错）；`linspace(起点, 终点, 个数)` 返回含两端的等距数列（个数须为 0 到 1000000 的整数，个数为 1 时返回 [起点]）。
- 新增示例 examples/stdlib0211.aijs 与回归测试。

## 0.2.10 — 2026-12-27
- 标准库新增 3 个函数：`cumsum(数字数组)` 返回前缀和数组（空数组返回空数组）；`diff(数字数组)` 返回相邻元素之差（少于 2 个元素返回空数组）；`argsort(数组)` 返回按升序排序后的原下标数组（元素须全为数字或全为文本，相等元素保持原顺序，空数组返回空数组）。
- 新增示例 examples/stdlib0210.aijs 与回归测试。

## 0.2.9 — 2026-12-26
- 标准库新增 3 个函数：`sliding_window(数组或文本, 窗口大小)` 返回所有连续窗口（文本按字符计、返回文本数组，窗口大于长度返回空数组）；`unzip(二元数组的数组)` 拆成两组数组（zip 的逆操作，空数组返回 [[], []]）；`is_sorted(数组或文本)` 判断是否已升序（元素须全为数字或全为文本，空值与单元素为 TRUE）。
- 新增示例 examples/stdlib029.aijs 与回归测试。

## 0.2.8 — 2026-12-25
- 标准库新增 3 个函数：`enumerate(数组或文本)` 把每个元素/字符配上从 0 开始的下标，返回二元数组的数组；`pairwise(数组或文本)` 把相邻元素/字符两两配对（少于 2 个返回空数组）；`replicate(个数, 值)` 把一个值重复成数组（个数须为 0 到 1000000 的整数）。文本均按字符计。
- 新增示例 examples/stdlib028.aijs 与回归测试。

## 0.2.7 — 2026-12-24
- 标准库新增 3 个函数：`take_last(数组或文本, 个数)` 取末尾若干个（超出长度取全部）；`drop_last(数组或文本, 个数)` 去掉末尾若干个（超出长度返回空值）；`intersperse(数组或文本, 分隔值)` 在相邻元素/字符之间插入分隔值（文本分隔值须为文本，空值返回空值）。文本均按字符计。
- 新增示例 examples/stdlib027.aijs 与回归测试。

## 0.2.6 — 2026-12-23
- 标准库新增 3 个函数：`rotate(数组或文本, 位移)` 循环左移（负数右移，文本按字符计，空值返回空值）；`take(数组或文本, 个数)` 取前若干个（超出长度取全部）；`drop(数组或文本, 个数)` 去掉前若干个（超出长度返回空值）。
- 新增示例 examples/stdlib026.aijs 与回归测试。

## 0.2.5 — 2026-12-22
- 标准库新增 3 个函数：`chunk(数组, 大小)` 按大小分块成数组的数组（空数组返回空数组，大小须为正整数）；`swap_case(文本)` 英文字母大小写互换（非 ASCII 字符不变）；`is_palindrome(文本)` 回文判断（按字符计，支持中文）。
- 新增示例 examples/stdlib025.aijs 与回归测试。

## 0.2.4 — 2026-12-21
- 标准库新增 3 个函数：`product(数组)` 连乘（空数组返回 1，元素须为数字）；`zip(数组, 数组)` 按位置配对成二元数组的数组（取较短长度）；`capitalize(文本)` 第一个字符为英文时大写、其余英文小写（非 ASCII 字符不变）。
- 新增示例 examples/stdlib024.aijs 与回归测试。

## 0.2.3 — 2026-12-20
- 标准库新增 3 个函数：`last_index_of(数组或文本, 值)` 返回末次出现位置（文本按字符计，未找到 -1）；`mode(数组)` 返回众数（并列时取先出现者，空数组报错）；`title_case(文本)` 英文每词首字母大写、其余小写（非 ASCII 字符不变）。
- 新增示例 examples/stdlib023.aijs 与回归测试。

## 0.2.2 — 2026-12-19
- 标准库新增 3 个函数：`is_prime(n)` 素数判断；`index_of(数组或文本, 值)` 返回首次出现位置（文本按字符计，未找到 -1）；`count_of(数组或文本, 值)` 返回出现次数（文本为不重叠计数）。
- 新增示例 examples/stdlib022.aijs 与回归测试。

## 0.2.1 — 2026-12-17
- 终端提示（aicl help / REPL 启动 / IDE 输出）加入官网链接 https://zhonglike.tech/aicl/ 、GitHub 仓库链接 https://github.com/zhonglike/aicl ，以及 aiapi 填 Key 与 think 改思考强度的说明。

## 0.2.0 — 2026-12-17
- 标准库新增 18 个函数：clamp/sign/gcd/lcm/factorial、shuffle/unique/flatten/slice、repeat/pad_left/pad_right、base64_encode/base64_decode、url_encode/url_decode、uuid、today/format_time。
- 新增示例 examples/stdlib020.aijs 与回归测试，测试套件 56/56。

## 0.1.5 — 2026-12-16
- 修复 Windows 上 curl 配置路径反斜杠被转义导致 AI 请求失败（用户实测报错）。
- 启动提示行加入 aiapi/think 指令说明（REPL 与 IDE）。
- 语法定版单括号：`aiapi(api地址, sk-密钥, high)`、`think(max)`（双括号写法仍兼容）。修复 REPL 里 think(max) 被误判为 AI 指令。

## 0.1.4 — 2026-12-16（待发布）
- 版本对齐：核心 / IDE / 安装器 / npm 双包 / VSIX / 官网 / WinGet manifest 统一为 0.1.4（0.1.3 的 npm 包内二进制自报 0.1.2、GitHub 安装包与官网页脚停在 0.1.2，一并修正）。WinGet InstallerSha256 待 0.1.4 安装包构建后更新。

## 0.1.3 — 2026-12-16
- npm 双包（@zhonglike/aicl / @zhonglike/aicl-cli）内含 Windows IDE（AICL-IDE-win32-x64.exe），新增 `aicl-ide` 命令打开 IDE；官网置顶说明同步。注：包内二进制版本号当时未同步（自报 0.1.2），0.1.4 修正。

## 0.1.2 — 2026-12-16
- 新增 AICL 文件图标（assets/aicl.ico，多尺寸）：嵌入 IDE / aicl.exe / 安装器，.aijs 与 .aicl 双击用同一图标、同一 ProgID 在 IDE 打开；右键「Run with AICL」保留。
- 官网下载页置顶 npm 安装与可复制 Markdown 文本框。

## 0.1.1 — 2026-12-16
- 修复 IDE 语法高亮串色（RichEdit 换行字符计数漂移），打字颜色重置、高亮刷新加快。
- IDE「运行」改单独控制台窗口运行（输出与退出码保留，支持交互输入）；检查/编译/打包仍在输出面板。
- 安装器升级前自动关闭正在运行的旧 IDE，避免文件锁定替换失败。
- 修复 `int()/float()/str()/bool()` 转换调用被当类型声明、`LET text` 变量名、`MODULE` 命名空间导出变量为 NULL；NETWORK 请求超时收紧到 60 秒。
- 新增《AICL 入门到精通》教程（docs/TUTORIAL.md，17 章，55 个代码块实跑验证）。
- 测试套件 47/47。许可证 MIT。发布 GitHub / npm @zhonglike/aicl / 官网 zhonglike.tech/aicl。

## 0.1.0 — 2026-12-16（Windows MVP）
- 立项：独立 AI 原生通用编程语言 AICL，规格落盘 SPEC.md。
- .aijs/.aicl 完全等价源码格式（最高优先级）+ 等价性回归测试要求。
- C++20 自研 Lexer/Parser/AST/语义/IR 字节码/VM/运行时/标准库（MVP 子集，见 SYNTAX.md）。
- 中英文关键字与自然句式、公式直输、双语错误。
- AI 三后端 API/LOCAL_O/LOCAL_L、强度默认 HIGH、八指令；Token Economy 基础版；NETWORK 默认离线权限门。
- 基础科学计算标准库；字节码 .aicb 与独立 EXE 打包。
- Windows IDE（原生 Win32）+ 安装包、VS Code VSIX、示例与完整文档、AI 接手文档。
- 状态诚实标注：Win7/32 位/Android/macOS NOT VERIFIED；GitHub/npm/WinGet/官网为准备包，未发布；npm scope 待所有者定。
