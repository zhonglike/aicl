#!/usr/bin/env node
// Launcher: selects the bundled native AICL binary for this platform.
// AICL itself is a native C++20 program; Node is only the npm install/entry shim.
const { spawnSync } = require('child_process');
const path = require('path');
const fs = require('fs');
const exe = process.platform === 'win32' ? 'aicl.exe' : 'aicl';
const candidates = [
  path.join(__dirname, '..', 'binaries', `${process.platform}-${process.arch}`, exe),
  path.join(__dirname, '..', 'binaries', exe),
];
const bin = candidates.find(p => fs.existsSync(p));
if (!bin) {
  console.error(`AICL: no bundled binary for ${process.platform}-${process.arch}. See https://zhonglike.tech/aicl for downloads.`);
  process.exit(1);
}
const r = spawnSync(bin, process.argv.slice(2), { stdio: 'inherit' });
if (r.error) { console.error('AICL: failed to launch native binary:', r.error.message); process.exit(1); }
process.exit(r.status === null ? 1 : r.status);
