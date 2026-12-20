#!/usr/bin/env node
/**
 * Syntax-only compile check for every snippet, written into
 * `tools/site-data.json` so the site can mark snippets that do not compile.
 *
 *   node tools/check-snippets.mjs
 *
 * Needs `g++` on PATH. Nothing is linked or run: `-fsyntax-only` only proves
 * that a snippet parses as C++17. Snippets that need input or a specific
 * compiler version can still fail here; read the recorded error before you
 * treat a snippet as broken.
 *
 * Notes (.txt files) are skipped, and so is anything the build does not treat
 * as a snippet.
 */

import fs from 'node:fs';
import path from 'node:path';
import { execFileSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const DATA_FILE = path.join(ROOT, 'tools', 'site-data.json');
const COMMAND = 'g++ -std=c++17 -fsyntax-only';
const SKIP_DIRS = new Set(['.git', '.github', 'node_modules', '_site', 'tools', 'site', 'assets', 'verify']);
const CODE_EXT = new Set(['.cpp', '.cc', '.h', '.hpp']);

function snippets() {
  const found = [];
  const walk = (dir) => {
    for (const entry of fs.readdirSync(dir, { withFileTypes: true })) {
      if (entry.name.startsWith('.')) continue;
      const abs = path.join(dir, entry.name);
      if (entry.isDirectory()) {
        if (!SKIP_DIRS.has(entry.name)) walk(abs);
        continue;
      }
      const rel = path.relative(ROOT, abs).split(path.sep).join('/');
      const ext = path.extname(entry.name).toLowerCase();
      if (CODE_EXT.has(ext)) found.push(rel);
      else if (ext === '') {
        const head = fs.readFileSync(abs, 'utf8').slice(0, 400);
        if (/#include|using namespace|\bint main\b/.test(head)) found.push(rel);
      }
    }
  };
  walk(ROOT);
  return found.sort();
}

function compile(rel) {
  const args = ['-std=c++17', '-fsyntax-only'];
  if (path.extname(rel) === '') args.push('-x', 'c++');
  args.push(path.join(ROOT, rel));
  try {
    execFileSync('g++', args, { encoding: 'utf8', stdio: ['ignore', 'pipe', 'pipe'] });
    return { compiles: true };
  } catch (error) {
    const output = `${error.stderr ?? ''}${error.stdout ?? ''}`;
    const first = output
      .split('\n')
      .find((line) => line.includes('error:'))
      ?.replace(/^.*?error:\s*/, '')
      .trim();
    return { compiles: false, error: first ?? 'compiler failed without an error line' };
  }
}

const data = fs.existsSync(DATA_FILE) ? JSON.parse(fs.readFileSync(DATA_FILE, 'utf8')) : {};
let commit = 'unknown';
try {
  commit = execFileSync('git', ['rev-parse', 'HEAD'], { cwd: ROOT, encoding: 'utf8' }).trim();
} catch {
  /* not a git checkout: keep "unknown" */
}

const results = {};
let broken = 0;
for (const rel of snippets()) {
  const result = compile(rel);
  if (!result.compiles) broken += 1;
  results[rel] = result;
}

data.compile = {
  checked: { at: new Date().toISOString().slice(0, 10), commit, command: COMMAND },
  snippets: results,
};
fs.writeFileSync(DATA_FILE, `${JSON.stringify(data, null, 1)}\n`);

console.log(`Checked ${Object.keys(results).length} snippets, ${broken} do not compile.`);
for (const [rel, result] of Object.entries(results)) {
  if (!result.compiles) console.log(`  ${rel}: ${result.error}`);
}
