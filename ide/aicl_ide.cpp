// AICL IDE — Windows native IDE for the AICL language (.aijs == .aicl).
// Single-file Win32 application, no third-party dependencies.
// Build: x86_64-w64-mingw32-g++ -O2 -std=c++20 -static -mwindows -municode
//        aicl_ide.cpp -o AICL-IDE.exe -lcomctl32 -lgdi32 -lcomdlg32 -lshell32
// The IDE drives the sibling aicl.exe (same directory) for run/check/pack/
// config/stats. Source files are UTF-8; the editor works in wide chars.
// API keys are never stored by the IDE: .aicmodel only records the name of
// the environment variable that holds the key (see SPEC.md appendix A.4).

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
#endif

#include <windows.h>
#include <commctrl.h>
#include <richedit.h>
#include <commdlg.h>
#include <shellapi.h>

#include <string>
#include <vector>
#include <algorithm>
#include <cwctype>
#include <cstring>
#include <cstdlib>

// ---------------------------------------------------------------- ids
enum {
    IDM_NEW = 1001, IDM_OPEN, IDM_SAVE, IDM_SAVEAS, IDM_EXIT,
    IDM_RUN, IDM_CHECK, IDM_BUILD, IDM_PACK, IDM_STATS, IDM_CONFIG,
    IDM_LANG_ZH, IDM_LANG_EN, IDM_ABOUT,
    IDM_EXAMPLE_NONE = 1999, IDM_EXAMPLE_BASE = 2000,
    IDC_EDITOR = 3001, IDC_OUTPUT, IDC_STATUS,
    IDC_CFG_BACKEND = 4001, IDC_CFG_API_BASE, IDC_CFG_MODEL,
    IDC_CFG_LOCAL_O_BASE, IDC_CFG_LOCAL_O_MODEL, IDC_CFG_LOCAL_L_CMD,
    IDC_CFG_INTENSITY, IDC_CFG_KEY_ENV, IDC_CFG_SAVE, IDC_CFG_CANCEL
};
#define WM_APP_CMD_DONE (WM_APP + 1)   // lParam: std::wstring* output text
#define TIMER_HIGHLIGHT 7
#define CMD_TIMEOUT_MS 120000

// ---------------------------------------------------------------- strings
struct Strings {
    const wchar_t *file, *newFile, *open, *save, *saveAs, *exitApp;
    const wchar_t *runMenu, *run, *check, *build, *pack, *stats, *config;
    const wchar_t *examples, *noExamples, *language, *help, *about;
    const wchar_t *untitled, *equivNote, *ready, *running;
    const wchar_t *savePrompt, *savePromptTitle;
    const wchar_t *aiclMissing, *doneExit, *timeoutMsg, *savedTo;
    const wchar_t *openTitle, *saveTitle, *packTitle;
    const wchar_t *cfgTitle, *cfgBackend, *cfgApiBase, *cfgModel;
    const wchar_t *cfgLocalOBase, *cfgLocalOModel, *cfgLocalLCmd;
    const wchar_t *cfgIntensity, *cfgKeyEnv, *cfgKeyNote;
    const wchar_t *cfgSave, *cfgCancel, *cfgSaved, *cfgReadFail;
    const wchar_t *aboutText;
};

static const Strings STR_ZH = {
    L"文件", L"新建\tCtrl+N", L"打开…\tCtrl+O", L"保存\tCtrl+S",
    L"另存为…", L"退出",
    L"运行", L"运行\tF5", L"检查（诊断）", L"编译为字节码 .aicb",
    L"打包独立 EXE…", L"Token 统计", L"模型配置…",
    L"示例", L"（无示例：examples 文件夹不存在或为空）", L"语言",
    L"帮助", L"关于 AICL IDE",
    L"未命名", L".aijs 与 .aicl 完全等价（同一语言）", L"就绪", L"运行中…",
    L"当前文件尚未保存，是否保存？", L"AICL IDE",
    L"找不到同目录下的 aicl.exe，无法执行。请确认 IDE 与 aicl.exe 在同一文件夹。",
    L"[完成，退出码 ", L"[超时：命令超过 120 秒，已终止]",
    L"已保存：",
    L"打开 AICL 源码", L"保存 AICL 源码", L"打包为独立 EXE",
    L"模型配置（.aicmodel，不存明文密钥）", L"后端", L"API 地址 api_base",
    L"模型 model", L"LOCAL_O 地址 local_o_base", L"LOCAL_O 模型 local_o_model",
    L"LOCAL_L 命令 local_l_command", L"推理强度 intensity（默认 HIGH）",
    L"密钥环境变量名 api_key_env",
    L"注意：这里只填环境变量名（如 AICL_API_KEY），不要填密钥本身。\n"
    L"密钥请在系统环境变量中设置，IDE 与 .aicmodel 都不保存明文密钥。",
    L"保存配置", L"取消", L"配置已写入（经 aicl config set）：",
    L"读取现有配置失败（aicl config show），以下为默认值。",
    L"AICL IDE 0.2.16\nAI-Native Universal Computing Language\n"
    L".aijs 与 .aicl 是完全相同的源码格式：同语法、同编译器、同运行时，可直接重命名。\n"
    L"基础编程不需要 API Key；AI 后端经「运行 → 模型配置」设置。"
};

static const Strings STR_EN = {
    L"File", L"New\tCtrl+N", L"Open…\tCtrl+O", L"Save\tCtrl+S",
    L"Save As…", L"Exit",
    L"Run", L"Run\tF5", L"Check (diagnostics)", L"Build bytecode .aicb",
    L"Pack standalone EXE…", L"Token statistics", L"Model configuration…",
    L"Examples", L"(none: examples folder missing or empty)", L"Language",
    L"Help", L"About AICL IDE",
    L"Untitled", L".aijs and .aicl are fully equivalent (one language)",
    L"Ready", L"Running…",
    L"Save changes to the current file?", L"AICL IDE",
    L"aicl.exe was not found next to the IDE. Keep AICL-IDE.exe and aicl.exe in the same folder.",
    L"[done, exit code ", L"[timeout: command exceeded 120s and was terminated]",
    L"Saved: ",
    L"Open AICL source", L"Save AICL source", L"Pack standalone EXE",
    L"Model configuration (.aicmodel, no plaintext key)", L"Backend",
    L"API base (api_base)", L"Model (model)",
    L"LOCAL_O base (local_o_base)", L"LOCAL_O model (local_o_model)",
    L"LOCAL_L command (local_l_command)",
    L"Intensity (default HIGH)", L"Key env var name (api_key_env)",
    L"Note: enter only the environment variable NAME (e.g. AICL_API_KEY), "
    L"never the key itself.\nSet the key in your system environment; "
    L"neither the IDE nor .aicmodel stores plaintext keys.",
    L"Save configuration", L"Cancel",
    L"Configuration written (via aicl config set):",
    L"Could not read current config (aicl config show); defaults shown.",
    L"AICL IDE 0.2.16\nAI-Native Universal Computing Language\n"
    L".aijs and .aicl are the exact same source format: same syntax, "
    L"compiler and runtime; rename freely.\nBasic programming needs no API "
    L"key; configure AI backends under Run > Model configuration."
};

// ---------------------------------------------------------------- globals
static HINSTANCE g_inst = nullptr;
static HWND g_main = nullptr, g_editor = nullptr, g_output = nullptr,
            g_status = nullptr;
static bool g_zh = true;
static const Strings* S() { return g_zh ? &STR_ZH : &STR_EN; }
static std::wstring g_filePath;          // empty = untitled
static bool g_dirty = false;
static bool g_suppressChange = false;    // loading / highlighting
static bool g_cmdRunning = false;
static double g_splitRatio = 0.65;       // editor share of client height
static bool g_draggingSplit = false;
static std::vector<std::wstring> g_examplePaths;
static HFONT g_font = nullptr;

// ---------------------------------------------------------------- helpers
static std::wstring exeDir() {
    wchar_t buf[MAX_PATH];
    DWORD n = GetModuleFileNameW(nullptr, buf, MAX_PATH);
    std::wstring p(buf, n);
    size_t pos = p.find_last_of(L"\\/");
    return pos == std::wstring::npos ? L"." : p.substr(0, pos);
}
static std::wstring aiclExe() { return exeDir() + L"\\aicl.exe"; }
static bool fileExists(const std::wstring& p) {
    return GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES;
}

static std::string wideToUtf8(const std::wstring& w) {
    if (w.empty()) return std::string();
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(),
                                nullptr, 0, nullptr, nullptr);
    std::string s(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(),
                        &s[0], n, nullptr, nullptr);
    return s;
}
static std::wstring utf8ToWide(const std::string& s) {
    if (s.empty()) return std::wstring();
    int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.c_str(),
                                (int)s.size(), nullptr, 0);
    UINT cp = CP_UTF8;
    if (n == 0) {  // not valid UTF-8: fall back to ANSI code page
        cp = CP_ACP;
        n = MultiByteToWideChar(cp, 0, s.c_str(), (int)s.size(), nullptr, 0);
    }
    std::wstring w(n, L'\0');
    MultiByteToWideChar(cp, 0, s.c_str(), (int)s.size(), &w[0], n);
    return w;
}
// Editor uses CRLF; files on disk are UTF-8 with LF.
static std::wstring toCrlf(std::wstring t) {
    std::wstring r; r.reserve(t.size() + 64);
    for (size_t i = 0; i < t.size(); ++i) {
        if (t[i] == L'\r') continue;
        if (t[i] == L'\n') r += L"\r\n"; else r += t[i];
    }
    return r;
}
static std::wstring fromCrlf(std::wstring t) {
    std::wstring r; r.reserve(t.size());
    for (size_t i = 0; i < t.size(); ++i) {
        if (t[i] == L'\r' && i + 1 < t.size() && t[i + 1] == L'\n') continue;
        r += t[i];
    }
    return r;
}

static std::wstring quoteArg(const std::wstring& a) {
    if (!a.empty() && a.find_first_of(L" \t\"") == std::wstring::npos)
        return a;
    std::wstring r = L"\"";
    for (wchar_t c : a) { if (c == L'"') r += L'\\'; r += c; }
    return r + L"\"";
}

// Run a command, capture merged stdout+stderr (UTF-8 -> wide), enforce a
// timeout. Returns false only if the process could not be started.
static bool runCapture(const std::wstring& cmdLine, DWORD timeoutMs,
                       std::wstring& out, int& exitCode, bool& timedOut) {
    out.clear(); exitCode = -1; timedOut = false;
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
    HANDLE rd = nullptr, wr = nullptr;
    if (!CreatePipe(&rd, &wr, &sa, 0)) return false;
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOW si{}; si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdOutput = wr; si.hStdError = wr;
    HANDLE nul = CreateFileW(L"NUL", GENERIC_READ,
                             FILE_SHARE_READ | FILE_SHARE_WRITE, &sa,
                             OPEN_EXISTING, 0, nullptr);
    si.hStdInput = nul;
    PROCESS_INFORMATION pi{};
    std::wstring cmd = cmdLine;  // CreateProcessW may modify the buffer
    BOOL ok = CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, TRUE,
                             CREATE_NO_WINDOW, nullptr,
                             exeDir().c_str(), &si, &pi);
    CloseHandle(wr);
    if (nul) CloseHandle(nul);
    if (!ok) { CloseHandle(rd); return false; }

    std::string bytes;
    char buf[4096];
    DWORD start = GetTickCount();
    for (;;) {
        DWORD avail = 0;
        if (PeekNamedPipe(rd, nullptr, 0, nullptr, &avail, nullptr) &&
            avail > 0) {
            DWORD got = 0;
            if (ReadFile(rd, buf, (DWORD)std::min<size_t>(sizeof(buf), avail),
                         &got, nullptr) && got > 0)
                bytes.append(buf, got);
            continue;
        }
        if (WaitForSingleObject(pi.hProcess, 30) == WAIT_OBJECT_0) {
            // drain whatever remains
            DWORD got = 0;
            while (ReadFile(rd, buf, sizeof(buf), &got, nullptr) && got > 0)
                bytes.append(buf, got);
            break;
        }
        if (GetTickCount() - start > timeoutMs) {
            timedOut = true;
            TerminateProcess(pi.hProcess, 1);
            WaitForSingleObject(pi.hProcess, 3000);
            break;
        }
    }
    DWORD ec = 0;
    if (GetExitCodeProcess(pi.hProcess, &ec)) exitCode = (int)ec;
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess); CloseHandle(rd);
    out = utf8ToWide(bytes);
    return true;
}

struct CmdJob { std::wstring cmdLine; };
static DWORD WINAPI cmdThread(LPVOID p) {
    CmdJob* job = static_cast<CmdJob*>(p);
    std::wstring out; int ec = -1; bool to = false;
    bool started = runCapture(job->cmdLine, CMD_TIMEOUT_MS, out, ec, to);
    delete job;
    auto* text = new std::wstring();
    if (!started) {
        *text = S()->aiclMissing;
    } else {
        *text = out;
        if (!text->empty() && text->back() != L'\n') *text += L"\r\n";
        if (to) *text += S()->timeoutMsg;
        else {
            *text += S()->doneExit;
            *text += std::to_wstring(ec);
            *text += L"]";
        }
    }
    PostMessageW(g_main, WM_APP_CMD_DONE, 0, (LPARAM)text);
    return 0;
}

static void appendOutput(const std::wstring& t) {
    int len = GetWindowTextLengthW(g_output);
    SendMessageW(g_output, EM_SETSEL, len, len);
    std::wstring crlf = toCrlf(t);
    SendMessageW(g_output, EM_REPLACESEL, FALSE, (LPARAM)crlf.c_str());
    SendMessageW(g_output, EM_SCROLLCARET, 0, 0);
}
static void setStatus(const std::wstring& left) {
    SendMessageW(g_status, SB_SETTEXTW, 0, (LPARAM)left.c_str());
    SendMessageW(g_status, SB_SETTEXTW, 1, (LPARAM)S()->equivNote);
    SendMessageW(g_status, SB_SETTEXTW, 2,
                 (LPARAM)(g_cmdRunning ? S()->running : S()->ready));
}
static void refreshTitleAndStatus() {
    std::wstring name = g_filePath.empty() ? S()->untitled : g_filePath;
    std::wstring title = L"AICL IDE - " + name + (g_dirty ? L" *" : L"");
    SetWindowTextW(g_main, title.c_str());
    setStatus(name + (g_dirty ? L" *" : L""));
}

// ---------------------------------------------------------------- editor IO
static std::wstring editorText() {
    int len = GetWindowTextLengthW(g_editor);
    std::wstring t(len, L'\0');
    if (len > 0) GetWindowTextW(g_editor, &t[0], len + 1);
    return fromCrlf(t);
}
static void setEditorText(const std::wstring& t) {
    g_suppressChange = true;
    SetWindowTextW(g_editor, toCrlf(t).c_str());
    SendMessageW(g_editor, EM_SETSEL, 0, 0);
    g_suppressChange = false;
    g_dirty = false;
    refreshTitleAndStatus();
    SetTimer(g_main, TIMER_HIGHLIGHT, 50, nullptr);
}
static bool readFileUtf8(const std::wstring& path, std::wstring& out) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                           nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                           nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    std::string bytes; char buf[8192]; DWORD got = 0;
    while (ReadFile(h, buf, sizeof(buf), &got, nullptr) && got > 0)
        bytes.append(buf, got);
    CloseHandle(h);
    if (bytes.size() >= 3 && (unsigned char)bytes[0] == 0xEF &&
        (unsigned char)bytes[1] == 0xBB && (unsigned char)bytes[2] == 0xBF)
        bytes.erase(0, 3);  // tolerate BOM on read; never write one
    out = utf8ToWide(bytes);
    return true;
}
static bool writeFileUtf8(const std::wstring& path, const std::wstring& text) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    std::string bytes = wideToUtf8(text);
    DWORD written = 0;
    bool ok = WriteFile(h, bytes.data(), (DWORD)bytes.size(), &written,
                        nullptr) && written == bytes.size();
    CloseHandle(h);
    return ok;
}

// ---------------------------------------------------------------- highlight
// Simple tokenizer highlighter over the RichEdit control. Skipped for very
// large files to keep typing responsive (documented limitation).
static bool isIdentStart(wchar_t c) {
    return iswalpha(c) || c == L'_' || c >= 0x2E80;
}
static bool isIdentChar(wchar_t c) {
    return iswalnum(c) || c == L'_' || c >= 0x2E80;
}
static bool isKeyword(const std::wstring& w) {
    static const wchar_t* kw[] = {
        L"PRINT", L"IF", L"ELSE", L"FOR", L"WHILE", L"FUNCTION", L"RETURN",
        L"LET", L"CONST", L"INT", L"FLOAT", L"TEXT", L"BOOL", L"IMPORT",
        L"EXPORT", L"TRY", L"CATCH", L"THROW", L"MODULE", L"BREAK",
        L"CONTINUE", L"TRUE", L"FALSE", L"AND", L"OR", L"NOT", L"FROM",
        L"TO", L"STEP", L"IN", L"AS", L"OPERATOR", L"PARALLEL",
        L"ASK", L"THINK", L"SOLVE", L"PROVE", L"VERIFY", L"OPTIMIZE",
        L"DISCOVER", L"BREAKTHROUGH", L"NETWORK", L"INTENSITY", L"BACKEND",
        L"打印", L"显示", L"如果", L"否则", L"函数", L"返回", L"变量",
        L"常量", L"导入", L"导出", L"尝试", L"捕获", L"模块", L"计算",
        L"求值", L"当", L"真", L"假", L"且", L"或", L"非", L"循环",
        L"整数", L"小数", L"文本", L"布尔", nullptr
    };
    std::wstring up = w;
    for (auto& c : up) if (c < 128) c = (wchar_t)towupper(c);
    for (int i = 0; kw[i]; ++i) if (up == kw[i]) return true;
    return false;
}
static void colorRange(long start, long end, COLORREF color, bool bold) {
    if (end <= start) return;
    CHARRANGE cr{start, end};
    SendMessageW(g_editor, EM_EXSETSEL, 0, (LPARAM)&cr);
    CHARFORMAT2W cf{};
    cf.cbSize = sizeof(cf);
    cf.dwMask = CFM_COLOR | CFM_BOLD;
    cf.dwEffects = bold ? CFE_BOLD : 0;
    cf.crTextColor = color;
    SendMessageW(g_editor, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
}
static void highlight() {
    int rawLen = GetWindowTextLengthW(g_editor);
    if (rawLen <= 0 || rawLen > 200000) return;
    std::wstring raw(rawLen, L'\0');
    GetWindowTextW(g_editor, &raw[0], rawLen + 1);
    // RichEdit counts a paragraph break as ONE character position, but
    // GetWindowText returns CRLF (two chars). Normalize CRLF/CR/LF to a
    // single '\r' so tokenizer indices match EM_EXSETSEL positions;
    // otherwise colors drift one column further on every line.
    std::wstring t;
    t.reserve(raw.size());
    for (size_t k = 0; k < raw.size(); ++k) {
        if (raw[k] == L'\r') {
            t += L'\r';
            if (k + 1 < raw.size() && raw[k + 1] == L'\n') ++k;
        } else if (raw[k] == L'\n') {
            t += L'\r';
        } else {
            t += raw[k];
        }
    }
    int len = (int)t.size();
    CHARRANGE sel{};
    SendMessageW(g_editor, EM_EXGETSEL, 0, (LPARAM)&sel);
    POINT scroll{};
    SendMessageW(g_editor, EM_GETSCROLLPOS, 0, (LPARAM)&scroll);

    g_suppressChange = true;
    SendMessageW(g_editor, WM_SETREDRAW, FALSE, 0);
    colorRange(0, len, RGB(30, 30, 30), false);  // reset
    const COLORREF C_KW = RGB(0, 0, 200), C_STR = RGB(160, 60, 0),
                   C_NUM = RGB(0, 120, 60), C_COM = RGB(120, 120, 120);
    long i = 0, n = len;
    while (i < n) {
        wchar_t c = t[i];
        if (c == L'#' || (c == L'/' && i + 1 < n && t[i + 1] == L'/')) {
            long j = i;
            while (j < n && t[j] != L'\r') ++j;
            colorRange(i, j, C_COM, false); i = j;
        } else if (c == L'"' || c == L'\'') {
            long j = i + 1;
            while (j < n && t[j] != c && t[j] != L'\r') {
                if (t[j] == L'\\') ++j;
                ++j;
            }
            if (j < n && t[j] == c) ++j;
            colorRange(i, j, C_STR, false); i = j;
        } else if (iswdigit(c)) {
            long j = i;
            while (j < n && (iswdigit(t[j]) || t[j] == L'.')) ++j;
            colorRange(i, j, C_NUM, false); i = j;
        } else if (isIdentStart(c)) {
            long j = i;
            while (j < n && isIdentChar(t[j])) ++j;
            if (isKeyword(t.substr(i, j - i))) colorRange(i, j, C_KW, true);
            i = j;
        } else {
            ++i;
        }
    }
    SendMessageW(g_editor, EM_EXSETSEL, 0, (LPARAM)&sel);
    if (sel.cpMin == sel.cpMax) {
        CHARFORMAT2W cf{};
        cf.cbSize = sizeof(cf);
        cf.dwMask = CFM_COLOR | CFM_BOLD;
        cf.dwEffects = 0;
        cf.crTextColor = RGB(30, 30, 30);
        SendMessageW(g_editor, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
    }
    SendMessageW(g_editor, EM_SETSCROLLPOS, 0, (LPARAM)&scroll);
    SendMessageW(g_editor, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(g_editor, nullptr, TRUE);
    g_suppressChange = false;
}

// ---------------------------------------------------------------- menus
static void scanExamples() {
    g_examplePaths.clear();
    const wchar_t* pats[2] = {L"\\examples\\*.aijs", L"\\examples\\*.aicl"};
    for (auto pat : pats) {
        WIN32_FIND_DATAW fd;
        HANDLE h = FindFirstFileW((exeDir() + pat).c_str(), &fd);
        if (h == INVALID_HANDLE_VALUE) continue;
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                g_examplePaths.push_back(exeDir() + L"\\examples\\" +
                                         fd.cFileName);
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    std::sort(g_examplePaths.begin(), g_examplePaths.end());
}
static HMENU buildMenu() {
    HMENU bar = CreateMenu();
    HMENU file = CreatePopupMenu();
    AppendMenuW(file, MF_STRING, IDM_NEW, S()->newFile);
    AppendMenuW(file, MF_STRING, IDM_OPEN, S()->open);
    AppendMenuW(file, MF_STRING, IDM_SAVE, S()->save);
    AppendMenuW(file, MF_STRING, IDM_SAVEAS, S()->saveAs);
    AppendMenuW(file, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(file, MF_STRING, IDM_EXIT, S()->exitApp);
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)file, S()->file);

    HMENU run = CreatePopupMenu();
    AppendMenuW(run, MF_STRING, IDM_RUN, S()->run);
    AppendMenuW(run, MF_STRING, IDM_CHECK, S()->check);
    AppendMenuW(run, MF_STRING, IDM_BUILD, S()->build);
    AppendMenuW(run, MF_STRING, IDM_PACK, S()->pack);
    AppendMenuW(run, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(run, MF_STRING, IDM_STATS, S()->stats);
    AppendMenuW(run, MF_STRING, IDM_CONFIG, S()->config);
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)run, S()->runMenu);

    scanExamples();
    HMENU ex = CreatePopupMenu();
    if (g_examplePaths.empty()) {
        AppendMenuW(ex, MF_STRING | MF_GRAYED, IDM_EXAMPLE_NONE,
                    S()->noExamples);
    } else {
        for (size_t i = 0; i < g_examplePaths.size() && i < 200; ++i) {
            std::wstring p = g_examplePaths[i];
            size_t pos = p.find_last_of(L"\\/");
            AppendMenuW(ex, MF_STRING, IDM_EXAMPLE_BASE + (UINT)i,
                        p.substr(pos + 1).c_str());
        }
    }
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)ex, S()->examples);

    HMENU lang = CreatePopupMenu();
    AppendMenuW(lang, MF_STRING | (g_zh ? MF_CHECKED : 0), IDM_LANG_ZH,
                L"中文");
    AppendMenuW(lang, MF_STRING | (!g_zh ? MF_CHECKED : 0), IDM_LANG_EN,
                L"English");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)lang, S()->language);

    HMENU help = CreatePopupMenu();
    AppendMenuW(help, MF_STRING, IDM_ABOUT, S()->about);
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)help, S()->help);
    return bar;
}
static void rebuildMenu() {
    HMENU old = GetMenu(g_main);
    SetMenu(g_main, buildMenu());
    if (old) DestroyMenu(old);
    DrawMenuBar(g_main);
}

// ---------------------------------------------------------------- file cmds
static const wchar_t* SRC_FILTER =
    L"AICL Source (*.aijs;*.aicl)\0*.aijs;*.aicl\0All Files (*.*)\0*.*\0";
static bool confirmDiscard() {
    if (!g_dirty) return true;
    int r = MessageBoxW(g_main, S()->savePrompt, S()->savePromptTitle,
                        MB_YESNOCANCEL | MB_ICONQUESTION);
    if (r == IDCANCEL) return false;
    if (r == IDYES) {
        SendMessageW(g_main, WM_COMMAND, IDM_SAVE, 0);
        return !g_dirty;
    }
    return true;
}
static bool saveTo(const std::wstring& path) {
    if (!writeFileUtf8(path, editorText())) {
        MessageBoxW(g_main, path.c_str(), S()->savePromptTitle,
                    MB_OK | MB_ICONERROR);
        return false;
    }
    g_filePath = path;
    g_dirty = false;
    refreshTitleAndStatus();
    appendOutput(S()->savedTo + path + L"\r\n");
    return true;
}
static bool saveAsDialog() {
    wchar_t buf[MAX_PATH] = L"untitled.aijs";
    OPENFILENAMEW ofn{}; ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_main;
    ofn.lpstrFilter = SRC_FILTER;
    ofn.lpstrFile = buf; ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = L"aijs";
    ofn.lpstrTitle = S()->saveTitle;
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
    if (!GetSaveFileNameW(&ofn)) return false;
    return saveTo(buf);
}
static void openPath(const std::wstring& path) {
    std::wstring text;
    if (!readFileUtf8(path, text)) {
        MessageBoxW(g_main, path.c_str(), S()->openTitle,
                    MB_OK | MB_ICONERROR);
        return;
    }
    g_filePath = path;
    setEditorText(text);
}
static void openDialog() {
    wchar_t buf[MAX_PATH] = L"";
    OPENFILENAMEW ofn{}; ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_main;
    ofn.lpstrFilter = SRC_FILTER;
    ofn.lpstrFile = buf; ofn.nMaxFile = MAX_PATH;
    ofn.lpstrTitle = S()->openTitle;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
    if (GetOpenFileNameW(&ofn)) openPath(buf);
}
// Path of a saved copy of the current buffer for run/check/pack. Named files
// are saved in place (so relative IMPORTs resolve); untitled buffers go to
// a temp .aijs file.
static std::wstring ensureSavedForRun() {
    if (!g_filePath.empty()) {
        if (g_dirty) saveTo(g_filePath);
        return g_filePath;
    }
    wchar_t tmp[MAX_PATH];
    GetTempPathW(MAX_PATH, tmp);
    std::wstring p = std::wstring(tmp) + L"aicl_ide_temp.aijs";
    writeFileUtf8(p, editorText());
    return p;
}
static void startCmd(const std::wstring& args) {
    if (g_cmdRunning) return;
    if (!fileExists(aiclExe())) {
        appendOutput(S()->aiclMissing + std::wstring(L"\r\n"));
        return;
    }
    g_cmdRunning = true;
    refreshTitleAndStatus();
    auto* job = new CmdJob{quoteArg(aiclExe()) + L" " + args};
    appendOutput(L"> aicl " + args + L"\r\n");
    HANDLE th = CreateThread(nullptr, 0, cmdThread, job, 0, nullptr);
    if (th) CloseHandle(th);
    else { delete job; g_cmdRunning = false; refreshTitleAndStatus(); }
}

// Run the current program in its own console window (owner request
// 2026-12-16): interactive input works, output stays visible after exit.
static void runInWindow(const std::wstring& src) {
    if (!fileExists(aiclExe())) {
        appendOutput(S()->aiclMissing + std::wstring(L"\r\n"));
        return;
    }
    std::wstring dir = src;
    size_t slash = dir.find_last_of(L"\\/");
    dir = (slash == std::wstring::npos) ? exeDir() : dir.substr(0, slash);
    std::wstring inner = L"chcp 65001 >nul & " + quoteArg(aiclExe()) +
                         L" run " + quoteArg(src) +
                         L" & echo. & echo [AICL exit code: %ERRORLEVEL%]";
    std::wstring cmd = L"cmd.exe /k \"" + inner + L"\"";
    STARTUPINFOW si{}; si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_SHOWNORMAL;
    PROCESS_INFORMATION pi{};
    std::wstring buf = cmd;
    BOOL ok = CreateProcessW(nullptr, &buf[0], nullptr, nullptr, FALSE,
                             CREATE_NEW_CONSOLE, nullptr, dir.c_str(),
                             &si, &pi);
    if (ok) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        appendOutput(L"> aicl run " + src +
                     L"  (separate window)\r\n");
    } else {
        appendOutput(S()->aiclMissing + std::wstring(L"\r\n"));
    }
}

// ---------------------------------------------------------------- config dlg
struct CfgDlg {
    HWND wnd = nullptr;
    HWND backend, apiBase, model, localOBase, localOModel, localLCmd,
         intensity, keyEnv;
    bool done = false;
};
static CfgDlg g_cfg;

static std::wstring getText(HWND h) {
    int len = GetWindowTextLengthW(h);
    std::wstring t(len, L'\0');
    if (len > 0) GetWindowTextW(h, &t[0], len + 1);
    return t;
}
static std::wstring trimVal(std::wstring v) {
    size_t a = v.find_first_not_of(L" \t\r\n\"',}");
    size_t b = v.find_last_not_of(L" \t\r\n\"',}");
    if (a == std::wstring::npos) return L"";
    return v.substr(a, b - a + 1);
}
// Best-effort parse of `aicl config show` output (key=value or JSON-ish).
static std::wstring cfgValue(const std::wstring& dump, const wchar_t* key) {
    size_t pos = 0;
    while ((pos = dump.find(key, pos)) != std::wstring::npos) {
        size_t after = pos + wcslen(key);
        size_t sep = dump.find_first_of(L"=:", after);
        size_t eol = dump.find(L'\n', after);
        if (sep != std::wstring::npos &&
            (eol == std::wstring::npos || sep < eol) && sep - after <= 4) {
            size_t end = (eol == std::wstring::npos) ? dump.size() : eol;
            return trimVal(dump.substr(sep + 1, end - sep - 1));
        }
        pos = after;
    }
    return L"";
}
static HWND addLabel(HWND parent, const wchar_t* text, int x, int y, int w) {
    return CreateWindowExW(0, L"STATIC", text,
                           WS_CHILD | WS_VISIBLE, x, y, w, 20,
                           parent, nullptr, g_inst, nullptr);
}
static HWND addEdit(HWND parent, int id, int x, int y, int w) {
    return CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
                           WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
                           x, y, w, 24, parent, (HMENU)(INT_PTR)id,
                           g_inst, nullptr);
}
static HWND addCombo(HWND parent, int id, int x, int y, int w,
                     const wchar_t* items[], int count, const wchar_t* sel) {
    HWND h = CreateWindowExW(0, L"COMBOBOX", L"",
                             WS_CHILD | WS_VISIBLE | WS_TABSTOP |
                                 CBS_DROPDOWNLIST | WS_VSCROLL,
                             x, y, w, 200, parent, (HMENU)(INT_PTR)id,
                             g_inst, nullptr);
    int selIdx = 0;
    for (int i = 0; i < count; ++i) {
        SendMessageW(h, CB_ADDSTRING, 0, (LPARAM)items[i]);
        if (sel && wcscmp(items[i], sel) == 0) selIdx = i;
    }
    SendMessageW(h, CB_SETCURSEL, selIdx, 0);
    return h;
}
static LRESULT CALLBACK cfgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_COMMAND) {
        int id = LOWORD(wp);
        if (id == IDC_CFG_CANCEL) { g_cfg.done = true; DestroyWindow(h); }
        if (id == IDC_CFG_SAVE) {
            struct KV { const wchar_t* key; HWND ctrl; };
            KV kvs[] = {
                {L"backend", g_cfg.backend}, {L"api_base", g_cfg.apiBase},
                {L"model", g_cfg.model},
                {L"local_o_base", g_cfg.localOBase},
                {L"local_o_model", g_cfg.localOModel},
                {L"local_l_command", g_cfg.localLCmd},
                {L"intensity", g_cfg.intensity},
                {L"api_key_env", g_cfg.keyEnv},
            };
            appendOutput(S()->cfgSaved + std::wstring(L"\r\n"));
            for (auto& kv : kvs) {
                std::wstring v = getText(kv.ctrl);
                if (v.empty()) continue;  // empty = leave unchanged
                std::wstring out; int ec = -1; bool to = false;
                runCapture(quoteArg(aiclExe()) + L" config set " + kv.key +
                               L" " + quoteArg(v),
                           30000, out, ec, to);
                appendOutput(std::wstring(L"  ") + kv.key + L" = " + v +
                             (ec == 0 ? L"  [ok]\r\n" : L"  [FAILED]\r\n"));
                if (!out.empty()) appendOutput(out + L"\r\n");
            }
            g_cfg.done = true;
            DestroyWindow(h);
        }
        return 0;
    }
    if (msg == WM_CLOSE) { g_cfg.done = true; DestroyWindow(h); return 0; }
    return DefWindowProcW(h, msg, wp, lp);
}
static BOOL CALLBACK setChildFont(HWND c, LPARAM f) {
    SendMessageW(c, WM_SETFONT, (WPARAM)f, TRUE);
    return TRUE;
}
static void showConfigDialog() {
    if (!fileExists(aiclExe())) {
        appendOutput(S()->aiclMissing + std::wstring(L"\r\n"));
        return;
    }
    std::wstring dump; int ec = -1; bool to = false;
    bool ok = runCapture(quoteArg(aiclExe()) + L" config show", 30000,
                         dump, ec, to);
    auto val = [&](const wchar_t* k, const wchar_t* dflt) {
        std::wstring v = ok ? cfgValue(dump, k) : L"";
        return v.empty() ? std::wstring(dflt) : v;
    };
    if (!ok || ec != 0) appendOutput(S()->cfgReadFail + std::wstring(L"\r\n"));

    WNDCLASSW wc{}; wc.lpfnWndProc = cfgProc; wc.hInstance = g_inst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = L"AiclCfgDlg";
    RegisterClassW(&wc);

    RECT mr; GetWindowRect(g_main, &mr);
    HWND h = CreateWindowExW(WS_EX_DLGMODALFRAME, L"AiclCfgDlg",
                             S()->cfgTitle,
                             WS_POPUP | WS_CAPTION | WS_SYSMENU,
                             mr.left + 80, mr.top + 60, 560, 470,
                             g_main, nullptr, g_inst, nullptr);
    g_cfg = CfgDlg{}; g_cfg.wnd = h;
    const int LX = 16, EX = 210, EW = 320;
    int y = 14;
    const wchar_t* backends[] = {L"API", L"LOCAL_O", L"LOCAL_L"};
    const wchar_t* levels[] = {L"LOW", L"MEDIUM", L"HIGH", L"ULTRA", L"MAX"};
    addLabel(h, S()->cfgBackend, LX, y + 3, 190);
    g_cfg.backend = addCombo(h, IDC_CFG_BACKEND, EX, y, EW, backends, 3,
                             val(L"backend", L"API").c_str());
    y += 36;
    addLabel(h, S()->cfgApiBase, LX, y + 3, 190);
    g_cfg.apiBase = addEdit(h, IDC_CFG_API_BASE, EX, y, EW);
    SetWindowTextW(g_cfg.apiBase, val(L"api_base", L"").c_str()); y += 36;
    addLabel(h, S()->cfgModel, LX, y + 3, 190);
    g_cfg.model = addEdit(h, IDC_CFG_MODEL, EX, y, EW);
    SetWindowTextW(g_cfg.model, val(L"model", L"").c_str()); y += 36;
    addLabel(h, S()->cfgLocalOBase, LX, y + 3, 190);
    g_cfg.localOBase = addEdit(h, IDC_CFG_LOCAL_O_BASE, EX, y, EW);
    SetWindowTextW(g_cfg.localOBase,
                   val(L"local_o_base", L"http://localhost:11434").c_str());
    y += 36;
    addLabel(h, S()->cfgLocalOModel, LX, y + 3, 190);
    g_cfg.localOModel = addEdit(h, IDC_CFG_LOCAL_O_MODEL, EX, y, EW);
    SetWindowTextW(g_cfg.localOModel, val(L"local_o_model", L"").c_str());
    y += 36;
    addLabel(h, S()->cfgLocalLCmd, LX, y + 3, 190);
    g_cfg.localLCmd = addEdit(h, IDC_CFG_LOCAL_L_CMD, EX, y, EW);
    SetWindowTextW(g_cfg.localLCmd, val(L"local_l_command", L"").c_str());
    y += 36;
    addLabel(h, S()->cfgIntensity, LX, y + 3, 190);
    g_cfg.intensity = addCombo(h, IDC_CFG_INTENSITY, EX, y, EW, levels, 5,
                               val(L"intensity", L"HIGH").c_str());
    y += 36;
    addLabel(h, S()->cfgKeyEnv, LX, y + 3, 190);
    g_cfg.keyEnv = addEdit(h, IDC_CFG_KEY_ENV, EX, y, EW);
    SetWindowTextW(g_cfg.keyEnv, val(L"api_key_env", L"AICL_API_KEY").c_str());
    y += 40;
    HWND note = CreateWindowExW(0, L"STATIC", S()->cfgKeyNote,
                                WS_CHILD | WS_VISIBLE, LX, y, 520, 44,
                                h, nullptr, g_inst, nullptr);
    (void)note;
    y += 52;
    CreateWindowExW(0, L"BUTTON", S()->cfgSave,
                    WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
                    EX, y, 150, 30, h, (HMENU)(INT_PTR)IDC_CFG_SAVE,
                    g_inst, nullptr);
    CreateWindowExW(0, L"BUTTON", S()->cfgCancel,
                    WS_CHILD | WS_VISIBLE | WS_TABSTOP,
                    EX + 170, y, 150, 30, h,
                    (HMENU)(INT_PTR)IDC_CFG_CANCEL, g_inst, nullptr);
    // Apply UI font to all children.
    EnumChildWindows(h, setChildFont, (LPARAM)g_font);

    EnableWindow(g_main, FALSE);
    ShowWindow(h, SW_SHOW);
    MSG msg;
    while (!g_cfg.done && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!IsDialogMessageW(h, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    EnableWindow(g_main, TRUE);
    SetForegroundWindow(g_main);
    SetFocus(g_editor);
}

// ---------------------------------------------------------------- main wnd
static void layout() {
    if (!g_editor || !g_output || !g_status) return;
    RECT rc; GetClientRect(g_main, &rc);
    SendMessageW(g_status, WM_SIZE, 0, 0);
    RECT sr; GetWindowRect(g_status, &sr);
    int statusH = sr.bottom - sr.top;
    int availH = rc.bottom - statusH;
    int editorH = (int)(availH * g_splitRatio);
    if (editorH < 60) editorH = 60;
    if (editorH > availH - 66) editorH = availH - 66;
    MoveWindow(g_editor, 0, 0, rc.right, editorH, TRUE);
    MoveWindow(g_output, 0, editorH + 5, rc.right,
               availH - editorH - 5, TRUE);
    int parts[3] = {rc.right * 45 / 100, rc.right * 80 / 100, -1};
    SendMessageW(g_status, SB_SETPARTS, 3, (LPARAM)parts);
}
static int splitterY() {
    RECT rc; GetClientRect(g_main, &rc);
    RECT sr; GetWindowRect(g_status, &sr);
    int availH = rc.bottom - (sr.bottom - sr.top);
    return (int)(availH * g_splitRatio);
}

static LRESULT CALLBACK wndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_SIZE:
        if (g_editor) layout();
        return 0;
    case WM_TIMER:
        if (wp == TIMER_HIGHLIGHT) { KillTimer(h, TIMER_HIGHLIGHT); highlight(); }
        return 0;
    case WM_APP_CMD_DONE: {
        auto* text = reinterpret_cast<std::wstring*>(lp);
        if (text) { appendOutput(*text + L"\r\n"); delete text; }
        g_cmdRunning = false;
        refreshTitleAndStatus();
        return 0;
    }
    case WM_LBUTTONDOWN: {
        int y = (short)HIWORD(lp);
        if (abs(y - splitterY()) <= 4) {
            g_draggingSplit = true;
            SetCapture(h);
        }
        return 0;
    }
    case WM_MOUSEMOVE:
        if (g_draggingSplit) {
            RECT rc; GetClientRect(h, &rc);
            RECT sr; GetWindowRect(g_status, &sr);
            int availH = rc.bottom - (sr.bottom - sr.top);
            int y = (short)HIWORD(lp);
            if (availH > 0) {
                g_splitRatio = (double)y / availH;
                if (g_splitRatio < 0.15) g_splitRatio = 0.15;
                if (g_splitRatio > 0.9) g_splitRatio = 0.9;
                layout();
            }
        }
        return 0;
    case WM_LBUTTONUP:
        if (g_draggingSplit) { g_draggingSplit = false; ReleaseCapture(); }
        return 0;
    case WM_SETCURSOR: {
        POINT pt; GetCursorPos(&pt); ScreenToClient(h, &pt);
        if (abs(pt.y - splitterY()) <= 4) {
            SetCursor(LoadCursor(nullptr, IDC_SIZENS));
            return TRUE;
        }
        break;
    }
    case WM_COMMAND: {
        int id = LOWORD(wp);
        if (id == IDC_EDITOR && HIWORD(wp) == EN_CHANGE) {
            if (!g_suppressChange) {
                g_dirty = true;
                refreshTitleAndStatus();
                SetTimer(h, TIMER_HIGHLIGHT, 150, nullptr);
            }
            return 0;
        }
        if (id >= IDM_EXAMPLE_BASE &&
            id < IDM_EXAMPLE_BASE + (int)g_examplePaths.size()) {
            if (confirmDiscard())
                openPath(g_examplePaths[id - IDM_EXAMPLE_BASE]);
            return 0;
        }
        switch (id) {
        case IDM_NEW:
            if (confirmDiscard()) {
                g_filePath.clear();
                setEditorText(L"# AICL\r\nPRINT \"Hello, AICL!\"\r\n");
            }
            break;
        case IDM_OPEN: if (confirmDiscard()) openDialog(); break;
        case IDM_SAVE:
            if (g_filePath.empty()) saveAsDialog();
            else saveTo(g_filePath);
            break;
        case IDM_SAVEAS: saveAsDialog(); break;
        case IDM_EXIT: SendMessageW(h, WM_CLOSE, 0, 0); break;
        case IDM_RUN:
            runInWindow(ensureSavedForRun());
            break;
        case IDM_CHECK:
            startCmd(L"check " + quoteArg(ensureSavedForRun()));
            break;
        case IDM_BUILD: {
            std::wstring src = ensureSavedForRun();
            std::wstring out = src;
            size_t dot = out.find_last_of(L'.');
            if (dot != std::wstring::npos) out = out.substr(0, dot);
            out += L".aicb";
            startCmd(L"build " + quoteArg(src) + L" -o " + quoteArg(out));
            break;
        }
        case IDM_PACK: {
            std::wstring src = ensureSavedForRun();
            wchar_t buf[MAX_PATH] = L"program.exe";
            OPENFILENAMEW ofn{}; ofn.lStructSize = sizeof(ofn);
            ofn.hwndOwner = h;
            ofn.lpstrFilter = L"Executable (*.exe)\0*.exe\0";
            ofn.lpstrFile = buf; ofn.nMaxFile = MAX_PATH;
            ofn.lpstrDefExt = L"exe";
            ofn.lpstrTitle = S()->packTitle;
            ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
            if (GetSaveFileNameW(&ofn))
                startCmd(L"pack " + quoteArg(src) + L" -o " +
                         quoteArg(buf));
            break;
        }
        case IDM_STATS: startCmd(L"stats"); break;
        case IDM_CONFIG: showConfigDialog(); break;
        case IDM_LANG_ZH: g_zh = true; rebuildMenu(); refreshTitleAndStatus(); break;
        case IDM_LANG_EN: g_zh = false; rebuildMenu(); refreshTitleAndStatus(); break;
        case IDM_ABOUT:
            MessageBoxW(h, S()->aboutText, S()->about,
                        MB_OK | MB_ICONINFORMATION);
            break;
        }
        return 0;
    }
    case WM_CLOSE:
        if (!confirmDiscard()) return 0;
        DestroyWindow(h);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, LPWSTR cmdLine, int showCmd) {
    g_inst = inst;
    // Default UI language: Chinese systems -> zh, otherwise en.
    LANGID lang = GetUserDefaultUILanguage();
    g_zh = (PRIMARYLANGID(lang) == LANG_CHINESE);

    INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_BAR_CLASSES};
    InitCommonControlsEx(&icc);
    HMODULE rich = LoadLibraryW(L"Msftedit.dll");
    const wchar_t* editorClass = MSFTEDIT_CLASS;  // RICHEDIT50W
    if (!rich) {
        rich = LoadLibraryW(L"Riched20.dll");
        editorClass = L"RichEdit20W";
    }

    WNDCLASSW wc{}; wc.lpfnWndProc = wndProc; wc.hInstance = inst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = L"AiclIdeMain";
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    RegisterClassW(&wc);

    g_main = CreateWindowExW(0, L"AiclIdeMain", L"AICL IDE",
                             WS_OVERLAPPEDWINDOW, CW_USEDEFAULT,
                             CW_USEDEFAULT, 1100, 760, nullptr, nullptr,
                             inst, nullptr);
    if (!g_main) return 1;
    SetMenu(g_main, buildMenu());

    g_font = CreateFontW(-16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                         DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                         CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                         FIXED_PITCH | FF_MODERN, L"Consolas");

    DWORD editStyle = WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL |
                      ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL |
                      ES_NOHIDESEL;
    g_editor = CreateWindowExW(WS_EX_CLIENTEDGE, editorClass, L"",
                               editStyle, 0, 0, 100, 100, g_main,
                               (HMENU)(INT_PTR)IDC_EDITOR, inst, nullptr);
    if (!g_editor) {  // last-resort plain EDIT (no highlighting)
        g_editor = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
                                   editStyle, 0, 0, 100, 100, g_main,
                                   (HMENU)(INT_PTR)IDC_EDITOR, inst,
                                   nullptr);
    }
    SendMessageW(g_editor, WM_SETFONT, (WPARAM)g_font, TRUE);
    SendMessageW(g_editor, EM_SETEVENTMASK, 0, ENM_CHANGE);
    SendMessageW(g_editor, EM_SETUNDOLIMIT, 200, 0);
    // Tabs = 4 spaces worth of dialog units-ish; keep default stops.

    g_output = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
                               WS_CHILD | WS_VISIBLE | WS_VSCROLL |
                                   ES_MULTILINE | ES_AUTOVSCROLL |
                                   ES_READONLY,
                               0, 0, 100, 100, g_main,
                               (HMENU)(INT_PTR)IDC_OUTPUT, inst, nullptr);
    SendMessageW(g_output, WM_SETFONT, (WPARAM)g_font, TRUE);

    g_status = CreateWindowExW(0, STATUSCLASSNAMEW, nullptr,
                               WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP,
                               0, 0, 0, 0, g_main,
                               (HMENU)(INT_PTR)IDC_STATUS, inst, nullptr);

    layout();
    // Initial content: file from command line (file association) or sample.
    std::wstring arg = cmdLine ? cmdLine : L"";
    while (!arg.empty() && (arg.front() == L' ')) arg.erase(arg.begin());
    if (arg.size() >= 2 && arg.front() == L'"') {
        size_t end = arg.find(L'"', 1);
        arg = (end == std::wstring::npos) ? arg.substr(1)
                                          : arg.substr(1, end - 1);
    }
    if (!arg.empty() && fileExists(arg)) {
        openPath(arg);
    } else {
        setEditorText(
            L"# AICL — .aijs 与 .aicl 完全等价 / fully equivalent\r\n"
            L"PRINT \"Hello, AICL!\"\r\n"
            L"打印 \"你好，AICL！\"\r\n"
            L"计算 三加四乘五\r\n");
    }
    appendOutput(std::wstring(L"AICL IDE 0.2.16 — ") + S()->equivNote +
                 L"\r\n填 Key: aiapi(api地址, sk-密钥, high)   改强度: think(max)  [low/high/max]\r\n官网: https://zhonglike.tech/aicl/   GitHub: https://github.com/zhonglike/aicl\r\n");

    ACCEL accels[] = {
        {FCONTROL | FVIRTKEY, 'N', IDM_NEW},
        {FCONTROL | FVIRTKEY, 'O', IDM_OPEN},
        {FCONTROL | FVIRTKEY, 'S', IDM_SAVE},
        {FVIRTKEY, VK_F5, IDM_RUN},
    };
    HACCEL hAcc = CreateAcceleratorTableW(accels, 4);

    ShowWindow(g_main, showCmd);
    UpdateWindow(g_main);
    SetFocus(g_editor);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!TranslateAcceleratorW(g_main, hAcc, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    if (g_font) DeleteObject(g_font);
    return (int)msg.wParam;
}
