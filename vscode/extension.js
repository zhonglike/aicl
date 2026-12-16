
// AICL VS Code extension: .aijs and .aicl share the single language id "aicl".
const vscode = require('vscode');
const { execFile } = require('child_process');
const KEYWORDS = ['PRINT','INT','FLOAT','TEXT','BOOL','LET','CONST','IF','ELSE','WHILE','FOR','FROM','TO','STEP','IN','BREAK','CONTINUE','FUNCTION','RETURN','MODULE','IMPORT','EXPORT','AS','TRY','CATCH','THROW','OPERATOR','PARALLEL','TRUE','FALSE','AND','OR','NOT','NETWORK','THINK','ASK','SOLVE','PROVE','VERIFY','OPTIMIZE','DISCOVER','BREAKTHROUGH','INTENSITY','BACKEND','打印','显示','如果','否则','当','函数','返回','变量','常量','导入','导出','尝试','捕获','计算','求值'];
const BUILTINS = ['print','len','type','str','int','float','bool','input','range','push','pop','sort','reverse','keys','values','contains','upper','lower','trim','split','join','replace','substr','starts_with','ends_with','abs','sqrt','pow','exp','log','log10','sin','cos','tan','floor','ceil','round','min','max','random','read_file','write_file','mean','median','stdev','parallel_map','json_parse','json_stringify','PI','E'];
function compiler() { return vscode.workspace.getConfiguration('aicl').get('compilerPath') || 'aicl'; }
function lang() { return vscode.workspace.getConfiguration('aicl').get('lang') || 'zh'; }
function activate(context) {
  const diag = vscode.languages.createDiagnosticCollection('aicl');
  context.subscriptions.push(diag);
  function check(doc) {
    if (!doc || doc.languageId !== 'aicl' || doc.isUntitled) return;
    execFile(compiler(), ['--lang', lang(), 'check', doc.fileName], { timeout: 15000 }, (err, stdout, stderr) => {
      const out = String(stderr || '') + String(stdout || '');
      const items = [];
      for (const line of out.split(/\r?\n/)) {
        const m = line.match(/:(\d+)(?::(\d+))?\s*[:：]?\s*(.*)$/);
        if (m && /error|错误/i.test(line)) {
          const ln = Math.max(0, parseInt(m[1], 10) - 1);
          const col = Math.max(0, parseInt(m[2] || '1', 10) - 1);
          items.push(new vscode.Diagnostic(new vscode.Range(ln, col, ln, col + 1), m[3] || line, vscode.DiagnosticSeverity.Error));
        }
      }
      if (err && items.length === 0 && out.trim()) {
        items.push(new vscode.Diagnostic(new vscode.Range(0, 0, 0, 1), out.trim().split(/\r?\n/)[0], vscode.DiagnosticSeverity.Error));
      }
      diag.set(doc.uri, items);
    });
  }
  context.subscriptions.push(
    vscode.workspace.onDidOpenTextDocument(check),
    vscode.workspace.onDidSaveTextDocument(check),
    vscode.languages.registerCompletionItemProvider('aicl', {
      provideCompletionItems() {
        return KEYWORDS.map(k => new vscode.CompletionItem(k, vscode.CompletionItemKind.Keyword))
          .concat(BUILTINS.map(b => new vscode.CompletionItem(b, vscode.CompletionItemKind.Function)));
      }
    }),
    vscode.commands.registerCommand('aicl.checkFile', () => check(vscode.window.activeTextEditor && vscode.window.activeTextEditor.document)),
    vscode.commands.registerCommand('aicl.runFile', () => {
      const ed = vscode.window.activeTextEditor;
      if (!ed) return;
      const term = vscode.window.createTerminal('AICL');
      term.show();
      term.sendText(`"${compiler()}" --lang ${lang()} run "${ed.document.fileName}"`);
    }),
    // Basic debug integration: launch = run via terminal (no step debugger in MVP).
    vscode.debug.registerDebugConfigurationProvider('aicl', {
      resolveDebugConfiguration(folder, config) {
        const ed = vscode.window.activeTextEditor;
        const program = (config.program && config.program !== '${file}') ? config.program : (ed && ed.document.fileName);
        if (program) {
          const term = vscode.window.createTerminal('AICL Debug');
          term.show();
          term.sendText(`"${compiler()}" --lang ${lang()} run "${program}"`);
        }
        return undefined; // handled by terminal; step debugging is PLANNED
      }
    })
  );
  if (vscode.window.activeTextEditor) check(vscode.window.activeTextEditor.document);
}
function deactivate() {}
module.exports = { activate, deactivate };
