// AICL command line: run / build / exec / pack / check / repl / config / stats / pkg
#include "aicl.hpp"
#include <cstdio>
#include <cstdlib>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#include <conio.h>
#else
#include <unistd.h>
#include <sys/stat.h>
#include <limits.h>
#include <termios.h>
#endif

using namespace aicl;

static Runtime g_runtime;
static std::string selfPath(const char* argv0) {
#ifdef _WIN32
  char buf[MAX_PATH];
  DWORD n = GetModuleFileNameA(nullptr, buf, MAX_PATH);
  if (n) return std::string(buf, n);
#else
  char buf[PATH_MAX];
  ssize_t n = readlink("/proc/self/exe", buf, sizeof buf - 1);
  if (n > 0) { buf[n] = 0; return buf; }
#endif
  return argv0;
}
// Standalone package footer: bytecode + "AICXPK01" + uint64 bytecode size
static std::optional<std::string> embeddedBytecode(const std::string& exe) {
  bool ok = false;
  std::string data = readFileBytes(exe, ok);
  if (!ok || data.size() < 16) return std::nullopt;
  std::string magic = data.substr(data.size() - 16, 8);
  if (magic != "AICXPK01") return std::nullopt;
  uint64_t size = 0;
  for (int i = 0; i < 8; i++)
    size |= (uint64_t)(uint8_t)data[data.size() - 8 + i] << (i * 8);
  if (size > data.size() - 16) return std::nullopt;
  return data.substr(data.size() - 16 - (size_t)size, (size_t)size);
}
static std::string stripEmbedded(const std::string& data) {
  if (data.size() < 16 || data.substr(data.size() - 16, 8) != "AICXPK01") return data;
  uint64_t size = 0;
  for (int i = 0; i < 8; i++)
    size |= (uint64_t)(uint8_t)data[data.size() - 8 + i] << (i * 8);
  if (size > data.size() - 16) return data;
  return data.substr(0, data.size() - 16 - (size_t)size);
}

static std::shared_ptr<Chunk> loadSource(const std::string& path) {
  bool ok = false;
  std::string src = readFileBytes(path, ok);
  if (!ok) fail("E_FILE", "无法读取文件: " + path, "cannot read file: " + path);
  std::string ext = extOf(path);
  if (ext == ".aicb" || ext == ".aiclib") return deserializeChunk(src);
  if (ext != ".aijs" && ext != ".aicl")
    fail("E_FILE", "源码文件必须是 .aijs 或 .aicl（两者完全等价）: " + path,
         "source file must be .aijs or .aicl (fully equivalent): " + path);
  auto toks = lex(src, path);
  auto ast = parse(toks, path);
  auto diags = semanticCheck(ast, path);
  if (!diags.empty()) throw diags[0];
  return compile(ast, "<main>"); // no filename in bytecode: .aijs/.aicl equivalence
}
static int runFile(const std::string& path) {
  std::string ext = extOf(path);
  if (ext == ".aicproj") {
    bool ok = false;
    std::string data = readFileBytes(path, ok);
    if (!ok) fail("E_FILE", "无法读取项目文件: " + path, "cannot read project file: " + path);
    Value j = jsonParse(data);
    std::string entry = "main.aijs";
    if (j.type == Value::Object) {
      if (auto* p = objFind(j.obj, "entry"); p) entry = p->display();
      if (auto* p = objFind(j.obj, "intensity"); p && g_runtime.intensity == "HIGH")
        g_runtime.intensity = p->display();
      if (auto* p = objFind(j.obj, "backend"); p && g_runtime.backend.empty())
        g_runtime.backend = p->display();
    }
    return runFile(joinPath(dirOf(path), entry));
  }
  auto chunk = loadSource(path);
  auto globals = makeGlobals(dirOf(path));
  runChunk(chunk, globals);
  return 0;
}
static void printHelp() {
  if (g_runtime.lang == "en") {
    std::printf(
      "AICL %s — AI-Native Universal Computing Language\n"
      ".aijs and .aicl are the exact same source format.\n\n"
      "Usage:\n"
      "  aicl run <file.aijs|file.aicl|project.aicproj> [-- args...]\n"
      "  aicl build <file> [-o out.aicb]     compile to bytecode\n"
      "  aicl exec <file.aicb> [-- args...]  run bytecode\n"
      "  aicl pack <file> -o <out.exe>       standalone executable\n"
      "  aicl check <file>                   diagnostics only\n"
      "  aicl repl                           interactive\n"
      "  aicl config show|set <k> <v>|path   model config (.aicmodel, no plaintext keys)\n"
      "  aicl stats                          token & cost statistics\n"
      "  aicl pkg pack|list|unpack ...       .aicpkg module packages\n"
      "  aicl version | help\n\n"
      "Options: --lang zh|en  --intensity LOW|MEDIUM|HIGH|ULTRA|MAX (default HIGH)\n"
      "         --backend API|LOCAL_O|LOCAL_L\n\n"
      "AI setup (in code or REPL): aiapi(api-url, sk-key, high)  think(max)  [low/high/max]\n"
      "Website: https://zhonglike.tech/aicl/\n"
      "GitHub:  https://github.com/zhonglike/aicl\n", VERSION);
  } else {
    std::printf(
      "AICL %s — AI 原生通用编程语言\n"
      ".aijs 与 .aicl 是完全相同的源码格式。\n\n"
      "用法：\n"
      "  aicl run <file.aijs|file.aicl|project.aicproj> [-- 参数...]\n"
      "  aicl build <file> [-o out.aicb]     编译为字节码\n"
      "  aicl exec <file.aicb> [-- 参数...]  运行字节码\n"
      "  aicl pack <file> -o <out.exe>       打包独立可执行文件\n"
      "  aicl check <file>                   仅诊断\n"
      "  aicl repl                           交互式\n"
      "  aicl config show|set <键> <值>|path 模型配置（.aicmodel，不存明文密钥）\n"
      "  aicl stats                          token 与费用统计\n"
      "  aicl pkg pack|list|unpack ...       .aicpkg 模块包\n"
      "  aicl version | help\n\n"
      "选项：--lang zh|en  --intensity LOW|MEDIUM|HIGH|ULTRA|MAX（默认 HIGH）\n"
      "      --backend API|LOCAL_O|LOCAL_L\n\n"
      "AI 设置（写在代码或 REPL 里）：填 Key 用 aiapi(api地址, sk-密钥, high)，改思考强度用 think(max)，强度 low/high/max\n"
      "官网：https://zhonglike.tech/aicl/\n"
      "GitHub 仓库：https://github.com/zhonglike/aicl\n", VERSION);
  }
}

// REPL line reader: Shift+Enter inserts a newline instead of submitting.
// Windows: _getwch + shift key state. POSIX terminals: kitty/CSI sequences
// for Shift+Enter (ESC[13;2u, ESC[13;2~, ESC[27;2;13~). Plain Enter submits.
// Returns false on EOF. `continued` is set when Shift+Enter ended the line.
static bool replReadLine(std::string& out, bool& continued) {
  continued = false;
  out.clear();
#ifdef _WIN32
  if (!_isatty(_fileno(stdin))) return (bool)std::getline(std::cin, out);
  while (true) {
    int c = _getwch();
    if (c == 0x1A) return false;                       // Ctrl+Z
    if (c == 3) { std::printf("^C\n"); out.clear(); return true; }
    if (c == '\r' || c == '\n') {
      std::printf("\n"); std::fflush(stdout);
      continued = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
      return true;
    }
    if (c == '\b') {
      if (!out.empty()) { out.pop_back(); std::printf("\b \b"); std::fflush(stdout); }
      continue;
    }
    if (c == 0 || c == 0xE0) { _getwch(); continue; }  // function keys
    // encode wide char as UTF-8
    wchar_t w = (wchar_t)c;
    char buf[8];
    int n = WideCharToMultiByte(CP_UTF8, 0, &w, 1, buf, sizeof buf, nullptr, nullptr);
    if (n > 0) { out.append(buf, n); std::fwrite(buf, 1, n, stdout); std::fflush(stdout); }
  }
#else
  if (!isatty(STDIN_FILENO)) return (bool)std::getline(std::cin, out);
  termios oldt; tcgetattr(STDIN_FILENO, &oldt);
  termios raw = oldt; raw.c_lflag &= ~(ICANON | ECHO); raw.c_cc[VMIN] = 1; raw.c_cc[VTIME] = 0;
  tcsetattr(STDIN_FILENO, TCSANOW, &raw);
  auto restore = [&] { tcsetattr(STDIN_FILENO, TCSANOW, &oldt); };
  while (true) {
    char c;
    if (read(STDIN_FILENO, &c, 1) <= 0) { restore(); return false; }
    if (c == 4) { restore(); return false; }           // Ctrl+D
    if (c == 3) { std::printf("^C\n"); out.clear(); restore(); return true; }
    if (c == '\r' || c == '\n') { std::printf("\n"); restore(); return true; }
    if (c == 0x7F || c == '\b') {
      if (!out.empty()) { out.pop_back(); std::printf("\b \b"); std::fflush(stdout); }
      continue;
    }
    if (c == 0x1B) {                                    // escape sequence
      std::string seq;
      char b;
      // read available sequence bytes (short timeout via VTIME)
      termios t2 = raw; t2.c_cc[VMIN] = 0; t2.c_cc[VTIME] = 1;
      tcsetattr(STDIN_FILENO, TCSANOW, &t2);
      while (read(STDIN_FILENO, &b, 1) == 1) { seq += b; if (std::isalpha((unsigned char)b) || b == '~') break; }
      tcsetattr(STDIN_FILENO, TCSANOW, &raw);
      if (seq == "[13;2u" || seq == "[13;2~" || seq == "[27;2;13~") {
        std::printf("\n"); continued = true; restore(); return true;
      }
      continue;
    }
    out += c;
    std::fputc(c, stdout); std::fflush(stdout);
  }
#endif
}

static int repl() {
  auto globals = makeGlobals(".");
  std::printf("AICL %s REPL (.aijs/.aicl) — exit / 退出 to quit, Shift+Enter newline / 换行\n", VERSION);
  std::printf("填 Key: aiapi(api地址, sk-密钥, high)   改强度: think(max)  [low/high/max]\n");
  std::printf("官网: https://zhonglike.tech/aicl/   GitHub: https://github.com/zhonglike/aicl\n");
  std::string buffer;
  while (true) {
    std::printf(buffer.empty() ? "aicl> " : "...> ");
    std::fflush(stdout);
    std::string line;
    bool continued = false;
    if (!replReadLine(line, continued)) break;
    std::string t = trim(line);
    if (buffer.empty() && (t == "exit" || t == "quit" || t == "退出")) break;
    buffer += line + "\n";
    if (continued) continue;  // Shift+Enter: newline, do not submit
    int depth = 0;
    for (char c : buffer) { if (c == '{') depth++; if (c == '}') depth--; }
    if (depth > 0) continue;
    std::string input = buffer;
    buffer.clear();
    if (trim(input).empty()) continue;
    try {
      // single expression -> print its value
      std::string src = input;
      std::string head = trim(input);
      bool configLine = head.rfind("think", 0) == 0 || head.rfind("aiapi", 0) == 0 ||
                        head.rfind("AIAPI", 0) == 0;
      if (!configLine) try {
        auto toks = lex("PRINT (" + trim(input) + ")", "<repl>");
        auto ast = parse(toks, "<repl>");
        (void)ast;
        src = "PRINT (" + trim(input) + ")";
      } catch (...) { src = input; }
      auto toks = lex(src, "<repl>");
      auto ast = parse(toks, "<repl>");
      auto chunk = compile(ast, "<repl>");
      runChunk(chunk, globals);
    } catch (Error& e) {
      std::fprintf(stderr, "%s\n", e.render(g_runtime.lang).c_str());
    }
  }
  return 0;
}
static void makeDirsCli(const std::string& path) {
  std::string cur;
  for (size_t i = 0; i < path.size(); i++) {
    cur += path[i];
    if (path[i] == '/' || path[i] == '\\') {
#ifdef _WIN32
      _mkdir(cur.c_str());
#else
      mkdir(cur.c_str(), 0755);
#endif
    }
  }
}
static int pkgCommand(const std::vector<std::string>& args) {
  if (args.empty()) fail("E_USAGE", "aicl pkg pack|list|unpack", "aicl pkg pack|list|unpack");
  if (args[0] == "pack") {
    std::string out;
    std::vector<std::string> files;
    for (size_t i = 1; i < args.size(); i++) {
      if (args[i] == "-o" && i + 1 < args.size()) out = args[++i];
      else files.push_back(args[i]);
    }
    if (out.empty() || files.empty())
      fail("E_USAGE", "用法: aicl pkg pack -o out.aicpkg <文件...>", "usage: aicl pkg pack -o out.aicpkg <files...>");
    std::string data = "AICPKG1\n";
    auto put32 = [&](uint32_t v) { for (int i = 0; i < 4; i++) data += (char)(v >> (i * 8)); };
    put32((uint32_t)files.size());
    for (auto& f : files) {
      bool ok = false;
      std::string content = readFileBytes(f, ok);
      if (!ok) fail("E_FILE", "无法读取文件: " + f, "cannot read file: " + f);
      std::string name = baseOf(f);
      put32((uint32_t)name.size()); data += name;
      put32((uint32_t)content.size()); data += content;
    }
    if (!writeFileBytes(out, data)) fail("E_FILE", "无法写入: " + out, "cannot write: " + out);
    std::printf("%s (%zu files)\n", out.c_str(), files.size());
    return 0;
  }
  if (args[0] == "list" || args[0] == "unpack") {
    if (args.size() < 2) fail("E_USAGE", "用法: aicl pkg list|unpack <file.aicpkg> [目录]",
                               "usage: aicl pkg list|unpack <file.aicpkg> [dir]");
    bool ok = false;
    std::string data = readFileBytes(args[1], ok);
    if (!ok || data.rfind("AICPKG1\n", 0) != 0)
      fail("E_FILE", "不是有效的 .aicpkg 文件: " + args[1], "not a valid .aicpkg file: " + args[1]);
    size_t pos = 8;
    auto get32 = [&]() {
      uint32_t v = 0;
      for (int i = 0; i < 4; i++) v |= (uint32_t)(uint8_t)data[pos + i] << (i * 8);
      pos += 4; return v;
    };
    uint32_t count = get32();
    std::string destDir = args.size() > 2 ? args[2] : ".";
    for (uint32_t i = 0; i < count; i++) {
      uint32_t nameLen = get32();
      std::string name = data.substr(pos, nameLen); pos += nameLen;
      uint32_t size = get32();
      std::string content = data.substr(pos, size); pos += size;
      if (args[0] == "list") std::printf("%s\t%u bytes\n", name.c_str(), size);
      else {
        std::string dest = joinPath(destDir, baseOf(name));
        makeDirsCli(dirOf(dest) + "/");
        if (!writeFileBytes(dest, content)) fail("E_FILE", "无法写入: " + dest, "cannot write: " + dest);
        std::printf("%s\n", dest.c_str());
      }
    }
    return 0;
  }
  fail("E_USAGE", "未知 pkg 子命令: " + args[0], "unknown pkg subcommand: " + args[0]);
}

int main(int argc, char** argv) {
#ifdef _WIN32
  SetConsoleOutputCP(65001);
  SetConsoleCP(65001);
#endif
  g_rt = &g_runtime;
  std::vector<std::string> args(argv + 1, argv + argc);
  // global options anywhere before --
  std::vector<std::string> rest;
  bool afterDashDash = false;
  for (size_t i = 0; i < args.size(); i++) {
    if (afterDashDash) { g_runtime.args.push_back(args[i]); continue; }
    if (args[i] == "--") { afterDashDash = true; continue; }
    if (args[i] == "--lang" && i + 1 < args.size()) { g_runtime.lang = args[++i]; continue; }
    if (args[i] == "--intensity" && i + 1 < args.size()) { g_runtime.intensity = args[++i]; continue; }
    if (args[i] == "--backend" && i + 1 < args.size()) { g_runtime.backend = args[++i]; continue; }
    rest.push_back(args[i]);
  }
  try {
    // standalone packaged program?
    if (auto embedded = embeddedBytecode(selfPath(argv[0]))) {
      if (rest.empty() || rest[0] != "__aicl_cli") {
        auto chunk = deserializeChunk(*embedded);
        auto globals = makeGlobals(".");
        // program args = all original args
        g_runtime.args.assign(argv + 1, argv + argc);
        runChunk(chunk, globals);
        return 0;
      }
      rest.erase(rest.begin());
    }
    if (rest.empty() || rest[0] == "help" || rest[0] == "--help" || rest[0] == "-h") {
      printHelp();
      return rest.empty() ? 0 : 0;
    }
    const std::string& cmd = rest[0];
    if (cmd == "version" || cmd == "--version") {
      std::printf("AICL %s\n", VERSION);
      return 0;
    }
    if (cmd == "repl") return repl();
    if (cmd == "stats") { std::fputs(statsReport().c_str(), stdout); return 0; }
    if (cmd == "config") {
      if (rest.size() < 2 || rest[1] == "show") {
        AiConfig cfg = loadConfig();
        std::printf("config: %s\nbackend=%s\napi_base=%s\nmodel=%s\napi_key_env=%s\n"
                    "local_o_base=%s\nlocal_o_model=%s\nlocal_o_protocol=%s\n"
                    "local_l_base=%s\nlocal_l_model=%s\nlocal_l_command=%s\n"
                    "intensity=%s\nsearch_url=%s\nprice_in_per_1k=%g\nprice_out_per_1k=%g\n",
                    configPath().c_str(), cfg.backend.c_str(), cfg.apiBase.c_str(),
                    cfg.model.c_str(), cfg.apiKeyEnv.c_str(), cfg.localOBase.c_str(),
                    cfg.localOModel.c_str(), cfg.localOProtocol.c_str(), cfg.localLBase.c_str(),
                    cfg.localLModel.c_str(), cfg.localLCommand.c_str(), cfg.intensity.c_str(),
                    cfg.searchUrl.c_str(), cfg.priceInPer1k, cfg.priceOutPer1k);
        const char* key = std::getenv(cfg.apiKeyEnv.c_str());
        std::printf("%s: %s\n", cfg.apiKeyEnv.c_str(),
                    key && *key ? (g_runtime.lang == "en" ? "set" : "已设置")
                                : (g_runtime.lang == "en" ? "not set" : "未设置"));
        return 0;
      }
      if (rest[1] == "path") { std::printf("%s\n", configPath().c_str()); return 0; }
      if (rest[1] == "set" && rest.size() >= 4) {
        saveConfigValue(rest[2], rest[3]);
        std::printf("%s = %s\n", rest[2].c_str(), rest[3].c_str());
        return 0;
      }
      fail("E_USAGE", "用法: aicl config show|set <键> <值>|path",
           "usage: aicl config show|set <key> <value>|path");
    }
    if (cmd == "pkg") return pkgCommand(std::vector<std::string>(rest.begin() + 1, rest.end()));
    if (cmd == "run" || cmd == "exec") {
      if (rest.size() < 2) fail("E_USAGE", "用法: aicl run <文件>", "usage: aicl run <file>");
      return runFile(rest[1]);
    }
    if (cmd == "check") {
      if (rest.size() < 2) fail("E_USAGE", "用法: aicl check <文件>", "usage: aicl check <file>");
      bool ok = false;
      std::string src = readFileBytes(rest[1], ok);
      if (!ok) fail("E_FILE", "无法读取文件: " + rest[1], "cannot read file: " + rest[1]);
      auto toks = lex(src, rest[1]);
      auto ast = parse(toks, rest[1]);
      auto diags = semanticCheck(ast, rest[1]);
      for (auto& d : diags) std::fprintf(stderr, "%s\n", d.render(g_runtime.lang).c_str());
      if (!diags.empty()) return 1;
      std::printf(g_runtime.lang == "en" ? "OK: %s\n" : "检查通过：%s\n", rest[1].c_str());
      return 0;
    }
    if (cmd == "build") {
      if (rest.size() < 2) fail("E_USAGE", "用法: aicl build <文件> [-o out.aicb]",
                                 "usage: aicl build <file> [-o out.aicb]");
      std::string out;
      for (size_t i = 2; i < rest.size(); i++)
        if (rest[i] == "-o" && i + 1 < rest.size()) out = rest[++i];
      if (out.empty()) {
        out = rest[1];
        size_t dot = out.find_last_of('.');
        if (dot != std::string::npos) out = out.substr(0, dot);
        out += ".aicb";
      }
      auto chunk = loadSource(rest[1]);
      std::string bytes = serializeChunk(*chunk);
      if (!writeFileBytes(out, bytes)) fail("E_FILE", "无法写入: " + out, "cannot write: " + out);
      std::printf("%s (%zu bytes)\n", out.c_str(), bytes.size());
      return 0;
    }
    if (cmd == "pack") {
      if (rest.size() < 2) fail("E_USAGE", "用法: aicl pack <文件> -o <out.exe>",
                                 "usage: aicl pack <file> -o <out.exe>");
      std::string out;
      for (size_t i = 2; i < rest.size(); i++)
        if (rest[i] == "-o" && i + 1 < rest.size()) out = rest[++i];
      if (out.empty()) fail("E_USAGE", "pack 需要 -o 输出文件", "pack needs -o output file");
      auto chunk = loadSource(rest[1]);
      std::string bytecode = serializeChunk(*chunk);
      bool ok = false;
      std::string exe = readFileBytes(selfPath(argv[0]), ok);
      if (!ok) fail("E_FILE", "无法读取运行时可执行文件", "cannot read runtime executable");
      exe = stripEmbedded(exe);
      std::string packed = exe + bytecode + "AICXPK01";
      uint64_t size = bytecode.size();
      for (int i = 0; i < 8; i++) packed += (char)(size >> (i * 8));
      if (!writeFileBytes(out, packed)) fail("E_FILE", "无法写入: " + out, "cannot write: " + out);
#ifndef _WIN32
      chmod(out.c_str(), 0755);
#endif
      std::printf("%s (%zu bytes)\n", out.c_str(), packed.size());
      return 0;
    }
    // aicl <file.aijs> shorthand
    std::string ext = extOf(cmd);
    if (ext == ".aijs" || ext == ".aicl" || ext == ".aicb" || ext == ".aicproj")
      return runFile(cmd);
    std::fprintf(stderr, "%s: %s\n", g_runtime.lang == "en" ? "unknown command" : "未知命令", cmd.c_str());
    printHelp();
    return 2;
  } catch (Error& e) {
    std::fprintf(stderr, "%s\n", e.render(g_runtime.lang).c_str());
    return 1;
  } catch (std::exception& e) {
    std::fprintf(stderr, "E_INTERNAL %s\n", e.what());
    return 1;
  }
}
