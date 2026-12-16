# API_REFERENCE — CLI 与标准库
> 签名为 MVP 约定，最终以核心实现与测试为准；不一致处须回改本文，禁止文档冒充实现。
## CLI
`aicl run|build|exec|pack|check|repl|config show/set/path|stats|version|help`，全局 `--lang zh|en --intensity ... --backend API|LOCAL_O|LOCAL_L`（默认 HIGH）。详见 ../../GETTING_STARTED.md。
## 常量
PI、E。
## 标准库函数
| 函数 | 签名 | 说明 |
|---|---|---|
| print | `print(...)` | 输出（PRINT 语句等价入口，以实现为准） |
| len | `len(x)` | 长度：文本/数组/对象 |
| type | `type(x)` | 类型名 |
| str/int/float/bool | `str(x) 等` | 转换 |
| input | `input([prompt])` | 读一行输入 |
| range | `range(n) / range(a,b[,step])` | 整数数组 |
| push/pop | `push(arr,v) / pop(arr)` | 数组尾加/弹出 |
| sort/reverse | `sort(arr) / reverse(arr)` | 排序/反转 |
| keys/values | `keys(obj) / values(obj)` | 对象键/值数组 |
| contains | `contains(x,v)` | 包含判断 |
| upper/lower/trim | `upper(s) 等` | 文本大小写/去空白 |
| split/join | `split(s,sep) / join(arr,sep)` | 拆分/连接 |
| replace | `replace(s,old,new)` | 替换 |
| substr | `substr(s,start[,len])` | 子串 |
| starts_with/ends_with | `starts_with(s,p) 等` | 前后缀判断 |
| abs/sqrt/pow/exp/log/log10 | `abs(x) 等` | 数学函数 |
| sin/cos/tan/asin/acos/atan | `sin(x) 等（弧度）` | 三角函数 |
| floor/ceil/round | `floor(x) 等` | 取整 |
| min/max | `min(...) / max(...)` | 最小/最大 |
| random/seed | `random() / seed(n)` | 随机数/种子 |
| now/sleep | `now() / sleep(ms)` | 时间/休眠 |
| read_file/write_file/append_file/file_exists | `read_file(path) 等` | 文件读写 |
| args/env | `args() / env(name)` | 命令行参数/环境变量 |
| sum/mean/median/stdev/variance | `mean(arr) 等` | 统计 |
| derivative/integrate | `derivative(fn,x) / integrate(fn,a,b)` | 数值导数/积分（数值近似） |
| mat_mul/det/solve_linear | `mat_mul(A,B) 等` | 线代（数组矩阵） |
| molar_mass/balance_equation | `molar_mass(formula) 等` | 化学小表 |
| parallel_map | `parallel_map(arr,fn)` | 并行映射 |
| json_parse/json_stringify | `json_parse(s) / json_stringify(x)` | JSON 互转 |
## AI 指令
THINK/ASK/SOLVE/PROVE/VERIFY/OPTIMIZE/DISCOVER/BREAKTHROUGH `"提示" [INTENSITY x] [BACKEND y]`，返回文本，结果标 AI 推测·未验证。
## 联网
NETWORK ON/OFF、NETWORK GET/POST/DOWNLOAD/SEARCH（默认离线，未开启报错）。
