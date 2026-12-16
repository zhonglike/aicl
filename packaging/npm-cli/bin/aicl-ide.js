#!/usr/bin/env node
// Launcher for the bundled AICL IDE (Windows x64 native GUI).
const { spawn } = require('child_process');
const path = require('path');
const fs = require('fs');
if (process.platform !== 'win32') {
  console.error('AICL IDE is Windows x64 only for now. The aicl CLI works here; see https://zhonglike.tech/aicl/');
  process.exit(1);
}
const bin = path.join(__dirname, '..', 'binaries', 'AICL-IDE-win32-x64.exe');
if (!fs.existsSync(bin)) { console.error('AICL IDE binary missing from package.'); process.exit(1); }
const child = spawn(bin, process.argv.slice(2), { detached: true, stdio: 'ignore' });
child.unref();
