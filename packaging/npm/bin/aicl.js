#!/usr/bin/env node
// Launcher: selects the bundled native AICL binary for this platform.
// AICL itself is a native C++20 program; Node is only the npm install/entry shim.
const { spawnSync } = require('child_process');
const path = require('path');
const fs = require('fs');
const names = {
  'win32-x64': 'aicl-win32-x64.exe',
  'linux-x64': 'aicl-linux-x64',
};
const name = names[`${process.platform}-${process.arch}`];
const bin = name && path.join(__dirname, '..', 'binaries', name);
if (!bin || !fs.existsSync(bin)) {
  console.error(`AICL: no bundled binary for ${process.platform}-${process.arch}. See https://zhonglike.tech/aicl/ for downloads.`);
  process.exit(1);
}
try { fs.chmodSync(bin, 0o755); } catch (e) { /* windows */ }
const r = spawnSync(bin, process.argv.slice(2), { stdio: 'inherit' });
if (r.error) { console.error('AICL: failed to launch native binary:', r.error.message); process.exit(1); }
process.exit(r.status === null ? 1 : r.status);
