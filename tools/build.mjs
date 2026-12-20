#!/usr/bin/env node
/**
 * Builds the static documentation site for this library into `_site/`.
 *
 *   node tools/build.mjs [--out _site]
 *
 * Everything is generated from the repository itself: every C++ snippet is
 * parsed (category, name, functions, macros, the complexity its comments
 * state, the code), then one static page per snippet, a category page per
 * top-level folder, a home page with client-side search, and a JSON index.
 *
 * No dependencies, no framework: plain files that GitHub Pages can serve.
 *
 * Two data files next to this script are read when present:
 *   tools/site-data.json  - the PDF page each snippet is printed on, and the
 *                           last compile check per snippet (see
 *                           tools/check-snippets.mjs).
 */

import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const OUT = path.resolve(ROOT, readFlag('--out') ?? '_site');

const REPO = 'YousryEssam/Competitive-programming-library';
const REPO_URL = `https://github.com/${REPO}`;
const BRANCH = 'main';
const SITE_URL = `https://yousryessam.github.io/${REPO.split('/')[1]}/`;
const PDF_FILE = 'Reference 2024 For ECPC.pdf';
const PDF_SLUG = 'reference-2024-ecpc.pdf';
const TEAM = ['Yousry Essam', 'Mariam Adel', 'Mohamed Yahia'];
const TEAM_NAME = 'NoRiskNoFun';
const CONTEST = 'ECPC 2024';

const SKIP_DIRS = new Set(['.git', '.github', 'node_modules', '_site', 'tools', 'site', 'assets', 'verify']);
const CODE_EXT = new Set(['.cpp', '.cc', '.h', '.hpp']);
const NOTE_EXT = new Set(['.txt']);

// ---------------------------------------------------------------- helpers ---

function readFlag(name) {
  const i = process.argv.indexOf(name);
  return i === -1 ? null : process.argv[i + 1];
}

const esc = (s) =>
  String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
const attr = (s) => esc(s).replace(/"/g, '&quot;');
const uniq = (a) => [...new Set(a)];
const titleCase = (s) => s.replace(/\b[a-z]/g, (c) => c.toUpperCase());

function slugify(rel) {
  return rel
    .replace(/\.[^./]+$/, '')
    .toLowerCase()
    .replace(/['’]/g, '')
    .replace(/[^a-z0-9]+/g, '-')
    .replace(/^-|-$/g, '');
}

function readData() {
  const file = path.join(ROOT, 'tools', 'site-data.json');
  const empty = { pdfPages: {}, compile: { checked: null, snippets: {} } };
  if (!fs.existsSync(file)) return empty;
  const data = JSON.parse(fs.readFileSync(file, 'utf8'));
  return { ...empty, ...data, compile: { ...empty.compile, ...(data.compile ?? {}) } };
}

// ------------------------------------------------------------------ parse ---

const NOT_A_FUNCTION = new Set([
  'if', 'for', 'while', 'switch', 'catch', 'return', 'sizeof', 'do', 'else',
  'main', 'operator', 'defined', 'decltype', 'static_assert', 'assert',
]);

function parseSnippet(rel, source) {
  const code = source.replace(/\r\n?/g, '\n').replace(/\s+$/, '') + '\n';
  const noBlockComments = code.replace(/\/\*[\s\S]*?\*\//g, '');
  const ext = path.extname(rel).toLowerCase();
  const segments = rel.split('/');
  const file = segments.pop();
  const category = segments.shift() ?? 'Other';

  const functions = uniq(
    [...noBlockComments.matchAll(
      /^(?:[ \t]*template[ \t]*<[^\n]*>[ \t]*\n)?[ \t]*(?:static[ \t]+|inline[ \t]+|constexpr[ \t]+|virtual[ \t]+)*[A-Za-z_][\w:<>,\s*&\[\]]*?[\s*&]([A-Za-z_]\w*)[ \t]*\([^;{}()]*\)[ \t]*(?:const[ \t]*)?\s*\{/gm,
    )].map((m) => m[1]),
  ).filter((name) => !NOT_A_FUNCTION.has(name));

  const structs = uniq(
    [...noBlockComments.matchAll(/^[ \t]*(?:struct|class|union)[ \t]+(\w+)/gm)].map((m) => m[1]),
  );
  const macros = uniq([...code.matchAll(/^[ \t]*#[ \t]*define[ \t]+(\w+)/gm)].map((m) => m[1]));
  const aliases = uniq(
    [...code.matchAll(/^[ \t]*using[ \t]+(\w+)[ \t]*=/gm)].map((m) => m[1]).concat(
      [...code.matchAll(/^[ \t]*typedef[^;]*?[\s*]([A-Za-z_]\w*)[ \t]*;/gm)].map((m) => m[1]),
    ),
  );

  const complexities = uniq(
    [...code.matchAll(/\bO\s*\(((?:[^()\n]|\([^()\n]*\)){1,40})\)/g)].map((m) =>
      m[1].replace(/\s+/g, ' ').trim(),
    ),
  );
  const complexity = complexities[0] ?? null;

  const notes = uniq(
    [...code.matchAll(/^[ \t]*\/\/[ \t]*(.+)$/gm)]
      .map((m) => m[1].trim())
      .filter((t) => t.length >= 22 && /[a-z]{4}/.test(t)),
  ).slice(0, 6);

  const lines = code.replace(/\n$/, '').split('\n');
  return {
    path: rel,
    file,
    slug: slugify(rel),
    name: file.replace(/\.[^.]+$/, ''),
    category,
    subcategory: segments.join(' / '),
    kind: CODE_EXT.has(ext) ? 'code' : NOTE_EXT.has(ext) ? 'note' : 'code',
    lines: lines.length,
    bytes: Buffer.byteLength(code, 'utf8'),
    functions,
    structs,
    macros,
    aliases,
    complexity,
    complexities,
    notes,
    code,
  };
}

function collectSnippets() {
  const found = [];
  const walk = (dir) => {
    for (const entry of fs.readdirSync(dir, { withFileTypes: true })) {
      if (entry.name.startsWith('.') && entry.name !== '.nojekyll') continue;
      const abs = path.join(dir, entry.name);
      if (entry.isDirectory()) {
        if (!SKIP_DIRS.has(entry.name)) walk(abs);
        continue;
      }
      const rel = path.relative(ROOT, abs).split(path.sep).join('/');
      if (rel === PDF_FILE || rel === 'README.md') continue;
      const ext = path.extname(entry.name).toLowerCase();
      if (CODE_EXT.has(ext) || NOTE_EXT.has(ext)) {
        found.push(rel);
      } else if (ext === '') {
        // A few snippets have no extension (Math/LCM); keep them if they look like code.
        const head = fs.readFileSync(abs, 'utf8').slice(0, 400);
        if (/#include|using namespace|\bint main\b/.test(head)) found.push(rel);
      }
    }
  };
  walk(ROOT);
  return found.sort((a, b) => a.localeCompare(b));
}

// ----------------------------------------------------------------- layout ---

function layout({ title, description, root, body, active }) {
  const nav = [
    ['index.html', 'All snippets', 'home'],
    ['reference.html', 'Reference PDF', 'reference'],
    ['credits.html', 'Credits', 'credits'],
  ]
    .map(
      ([href, label, key]) =>
        `<a href="${root}${href}"${active === key ? ' aria-current="page"' : ''}>${label}</a>`,
    )
    .join('');
  return `<!doctype html>
<html lang="en" data-theme="auto">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>${esc(title)}</title>
<meta name="description" content="${attr(description)}">
<link rel="stylesheet" href="${root}assets/style.css">
<link rel="icon" href="data:image/svg+xml,${encodeURIComponent('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 32 32"><rect width="32" height="32" rx="7" fill="#0f172a"/><text x="16" y="22" font-family="monospace" font-size="15" font-weight="700" fill="#60a5fa" text-anchor="middle">CP</text></svg>')}">
<script src="${root}assets/app.js" defer></script>
</head>
<body>
<a class="skip" href="#main">Skip to content</a>
<header class="site-header">
  <div class="wrap header-inner">
    <a class="brand" href="${root}index.html"><span class="brand-mark">CP</span><span class="brand-text">Competitive Programming Library</span></a>
    <nav class="site-nav">${nav}</nav>
    <button class="theme-toggle" type="button" data-theme-toggle aria-label="Switch colour theme">
      <span class="theme-icon" aria-hidden="true"></span>
    </button>
  </div>
</header>
<main id="main" class="wrap">
${body}
</main>
<footer class="site-footer">
  <div class="wrap">
    <p>Snippets by <a href="https://github.com/YousryEssam">Yousry Essam</a>. The ECPC 2024 reference PDF is team work by ${esc(TEAM_NAME)}: ${TEAM.map(esc).join(', ')}.</p>
    <p>Generated from <a href="${REPO_URL}">${esc(REPO)}</a> at <code>${esc(BRANCH)}</code> by <code>tools/build.mjs</code>. <a href="${root}credits.html">Credits and sources</a>.</p>
  </div>
</footer>
</body>
</html>
`;
}

function chips(s) {
  const out = [];
  if (s.complexity) out.push(`<span class="chip chip-accent">O(${esc(s.complexity)})</span>`);
  if (s.pdfPage) out.push(`<span class="chip">PDF p.${s.pdfPage}</span>`);
  if (s.status === 'broken') out.push('<span class="chip chip-warn">known compile error</span>');
  if (s.kind === 'note') out.push('<span class="chip">notes</span>');
  return out.join('');
}

// ------------------------------------------------------------------ pages ---

function snippetCard(s, root) {
  const haystack = [
    s.name,
    s.category,
    s.subcategory,
    s.functions.join(' '),
    s.complexity ?? '',
    s.path,
  ]
    .join(' ')
    .toLowerCase();
  const meta = [
    s.complexity ? `O(${s.complexity})` : '',
    s.pdfPage ? `p.${s.pdfPage}` : '',
    s.status === 'broken' ? 'compile error' : '',
  ]
    .filter(Boolean)
    .join(' · ');
  return `      <li class="snippet-row" data-search="${attr(haystack)}">
        <a href="${root}snippet/${s.slug}.html"><span class="snippet-name">${esc(s.name)}</span>${
          meta ? `<span class="snippet-meta">${esc(meta)}</span>` : ''
        }</a>
      </li>`;
}

function renderHome(snippets, categories, data) {
  const cards = categories
    .map((cat) => {
      const subs = uniq(cat.snippets.map((s) => s.subcategory).filter(Boolean));
      return `      <a class="category-card" href="category/${cat.slug}.html">
        <h3>${esc(cat.name)}</h3>
        <p class="count">${cat.snippets.length} snippet${cat.snippets.length === 1 ? '' : 's'}</p>
        ${subs.length ? `<p class="subs">${subs.map(esc).join(' · ')}</p>` : ''}
      </a>`;
    })
    .join('\n');

  const groups = categories
    .map(
      (cat) => `    <section class="list-group" data-group>
      <h2><a href="category/${cat.slug}.html">${esc(cat.name)}</a> <span class="count">${cat.snippets.length}</span></h2>
      <ul class="snippet-list">
${cat.snippets.map((s) => snippetCard(s, '')).join('\n')}
      </ul>
    </section>`,
    )
    .join('\n');

  const broken = snippets.filter((s) => s.status === 'broken').length;
  const body = `  <section class="hero">
    <h1>Competitive Programming Library</h1>
    <p class="lede">Core code snippets, data structures and algorithms in C++, ready to copy into a contest. Also published as the team reference for ${esc(CONTEST)}.</p>
    <p class="stats">${snippets.length} snippets · ${categories.length} categories${
      broken ? ` · ${broken} marked with a known compile error` : ''
    }</p>
    <div class="search-box">
      <label class="visually-hidden" for="q">Search snippets</label>
      <input id="q" type="search" placeholder="Search by name, function, category, complexity…  (press /)" autocomplete="off" spellcheck="false">
      <p class="search-status" data-search-status role="status" aria-live="polite"></p>
    </div>
  </section>
  <section class="categories" aria-label="Categories">
    <h2 class="section-title">Categories</h2>
    <div class="category-grid">
${cards}
    </div>
  </section>
  <section class="all-snippets" aria-label="All snippets">
    <h2 class="section-title">All snippets</h2>
    <div class="search-hint">Type in the search box to filter this list instantly.</div>
${groups}
    <p class="empty-state" data-empty hidden>Nothing matches that search.</p>
  </section>`;
  return layout({
    title: 'Competitive Programming Library — snippets, data structures and algorithms',
    description:
      'Searchable index of competitive programming snippets in C++, plus the NoRiskNoFun ECPC 2024 team reference.',
    root: '',
    body,
    active: 'home',
  });
}

function renderCategory(cat, root = '../') {
  const subs = uniq(cat.snippets.map((s) => s.subcategory).filter(Boolean));
  const body = `  <nav class="breadcrumb" aria-label="Breadcrumb"><a href="${root}index.html">All snippets</a> <span aria-hidden="true">/</span> <span>${esc(cat.name)}</span></nav>
  <h1>${esc(cat.name)}</h1>
  <p class="lede">${cat.snippets.length} snippet${cat.snippets.length === 1 ? '' : 's'}${
    subs.length ? ` in ${subs.map(esc).join(', ')}` : ''
  }.</p>
  <div class="search-box">
    <label class="visually-hidden" for="q">Search this category</label>
    <input id="q" type="search" placeholder="Search in ${esc(cat.name)}…" autocomplete="off" spellcheck="false">
    <p class="search-status" data-search-status role="status" aria-live="polite"></p>
  </div>
  <section class="list-group" data-group>
    <ul class="snippet-list">
${cat.snippets.map((s) => snippetCard(s, root)).join('\n')}
    </ul>
  </section>
  <p class="empty-state" data-empty hidden>Nothing matches that search.</p>`;
  return layout({
    title: `${cat.name} — Competitive Programming Library`,
    description: `${cat.snippets.length} C++ snippets in ${cat.name} from the competitive programming library.`,
    root,
    body,
    active: 'home',
  });
}

function renderSnippet(s, siblings, root = '../') {
  const idx = siblings.findIndex((x) => x.slug === s.slug);
  const prev = siblings[idx - 1];
  const next = siblings[idx + 1];
  const repoLink = `${REPO_URL}/blob/${BRANCH}/${encodeURI(s.path)}`;
  const pdfLink = s.pdfPage
    ? `${root}assets/${PDF_SLUG}#page=${s.pdfPage}`
    : `${root}assets/${PDF_SLUG}`;

  const facts = [
    ['Category', `<a href="${root}category/${slugify(s.category)}.html">${esc(s.category)}</a>${s.subcategory ? ` · ${esc(s.subcategory)}` : ''}`],
    ['Source file', `<a href="${repoLink}"><code>${esc(s.path)}</code></a>`],
    ['Lines', String(s.lines)],
    ['Complexity', s.complexity ? `O(${esc(s.complexity)})${s.complexities.length > 1 ? ` (also ${s.complexities.slice(1).map((c) => 'O(' + esc(c) + ')').join(', ')})` : ''}` : 'not stated in the comments'],
    ['In the PDF', s.pdfPage ? `<a href="${pdfLink}">page ${s.pdfPage}</a> of the ${esc(CONTEST)} reference` : 'not printed in the reference PDF'],
    ['Compile check', compileText(s, data)],
  ]
    .map(([k, v]) => `      <div><dt>${esc(k)}</dt><dd>${v}</dd></div>`)
    .join('\n');

  const list = (label, items) =>
    items.length
      ? `      <div><dt>${esc(label)}</dt><dd>${items.map((i) => `<code>${esc(i)}</code>`).join(' ')}</dd></div>`
      : '';

  const notes = s.notes.length
    ? `  <section class="notes">
    <h2>Notes from the code</h2>
    <ul>${s.notes.map((n) => `\n      <li>${esc(n)}</li>`).join('')}
    </ul>
  </section>`
    : '';

  const pager = `  <nav class="pager" aria-label="Snippets in ${esc(s.category)}">
    ${prev ? `<a class="prev" href="${prev.slug}.html"><span>Previous</span>${esc(prev.name)}</a>` : '<span></span>'}
    ${next ? `<a class="next" href="${next.slug}.html"><span>Next</span>${esc(next.name)}</a>` : '<span></span>'}
  </nav>`;

  const body = `  <nav class="breadcrumb" aria-label="Breadcrumb"><a href="${root}index.html">All snippets</a> <span aria-hidden="true">/</span> <a href="${root}category/${slugify(s.category)}.html">${esc(s.category)}</a> <span aria-hidden="true">/</span> <span>${esc(s.name)}</span></nav>
  <article class="snippet">
    <header class="snippet-header">
      <h1>${esc(s.name)}</h1>
      <p class="chip-row">${chips(s)}</p>
    </header>
    <dl class="facts">
${facts}
${list('Functions', s.functions)}
${list('Types', s.structs)}
${list('Macros', s.macros)}
${list('Aliases', s.aliases)}
    </dl>
    <div class="code-block">
      <div class="code-bar">
        <span class="code-lang">C++</span>
        <button class="copy" type="button" data-copy>Copy</button>
      </div>
      <pre><code>${esc(s.code.replace(/\n$/, ''))}</code></pre>
    </div>
${notes}
${pager}
  </article>`;
  return layout({
    title: `${s.name} — ${s.category} — Competitive Programming Library`,
    description: `${s.name}: ${s.category} snippet${
      s.complexity ? `, O(${s.complexity})` : ''
    }${s.pdfPage ? `, printed on page ${s.pdfPage} of the ${CONTEST} reference` : ''}.`,
    root,
    body,
    active: 'home',
  });
}

function compileText(s, data) {
  const check = data.compile?.snippets?.[s.path];
  if (!check) return 'not checked';
  if (check.compiles) {
    const at = data.compile.checked;
    return `compiles (g++ -fsyntax-only${at ? `, ${esc(at.commit.slice(0, 7))}, ${esc(at.at)}` : ''})`;
  }
  return `does not compile${check.error ? `: <code>${esc(check.error)}</code>` : ''}`;
}

function renderReference(snippets, categories, data) {
  const sections = categories
    .map((cat) => {
      const items = cat.snippets
        .filter((s) => s.pdfPage)
        .sort((a, b) => a.pdfPage - b.pdfPage)
        .map(
          (s) =>
            `        <li><a href="snippet/${s.slug}.html">${esc(s.name)}</a> <span class="count">p.${s.pdfPage}</span></li>`,
        )
        .join('\n');
      return items
        ? `      <div class="toc-group">
        <h3>${esc(cat.name)}</h3>
        <ul>${'\n'}${items}
        </ul>
      </div>`
        : '';
    })
    .filter(Boolean)
    .join('\n');

  const body = `  <nav class="breadcrumb" aria-label="Breadcrumb"><a href="index.html">All snippets</a> <span aria-hidden="true">/</span> <span>Reference PDF</span></nav>
  <h1>The ${esc(CONTEST)} team reference</h1>
  <p class="lede">A 60-page reference written by team <strong>${esc(TEAM_NAME)}</strong> — ${TEAM.map(esc).join(', ')} — for the Egyptian Collegiate Programming Contest ${esc(
    CONTEST.split(' ')[1],
  )}. It is the printable version of this library.</p>
  <div class="cta-row">
    <a class="button" href="assets/${PDF_SLUG}" target="_blank" rel="noopener">Open the PDF</a>
    <a class="button button-ghost" href="assets/${PDF_SLUG}" download>Download</a>
    <a class="button button-ghost" href="${REPO_URL}/blob/${BRANCH}/${encodeURI(PDF_FILE)}">Source in the repository</a>
  </div>
  <div class="pdf-embed">
    <iframe title="${esc(CONTEST)} team reference PDF" src="assets/${PDF_SLUG}#view=FitH" loading="lazy"></iframe>
  </div>
  <p class="muted">If the viewer stays blank on a phone, use the “Open the PDF” button; mobile browsers often refuse embedded PDFs.</p>
  <section class="toc">
    <h2>What is inside, and where</h2>
    <p class="muted">Each entry links to the snippet page; the page number is where it appears in the PDF.</p>
${sections}
  </section>`;
  return layout({
    title: `${CONTEST} team reference — ${TEAM_NAME} — Competitive Programming Library`,
    description: `The ${CONTEST} team reference written by ${TEAM_NAME}: ${TEAM.join(', ')}.`,
    root: '',
    body,
    active: 'reference',
  });
}

function renderCredits(snippets, data) {
  const checked = data.compile?.checked;
  const body = `  <nav class="breadcrumb" aria-label="Breadcrumb"><a href="index.html">All snippets</a> <span aria-hidden="true">/</span> <span>Credits</span></nav>
  <h1>Credits and sources</h1>
  <section class="prose">
    <h2>Code</h2>
    <p>The snippets in this library were written by <a href="https://github.com/YousryEssam">Yousry Essam</a> and live in <a href="${REPO_URL}">${esc(
      REPO,
    )}</a>. This site is generated from those files; the files are the source of truth, the pages are a readable index of them.</p>
    <h2>The ${esc(CONTEST)} reference</h2>
    <p><code>${esc(PDF_FILE)}</code> is team work by <strong>${esc(TEAM_NAME)}</strong>: ${TEAM.map(esc).join(
      ', ',
    )}. It was written for the Egyptian Collegiate Programming Contest ${esc(
      CONTEST.split(' ')[1],
    )} and is presented here as the team's reference, not as one person's work. It is reproduced unchanged in <a href="assets/${PDF_SLUG}">assets/${PDF_SLUG}</a>.</p>
    <h2>Compile status</h2>
    <p>The badge on each snippet page comes from a syntax-only compile check of the repository at the time it was run${
      checked
        ? ` (${esc(checked.command)}, ${esc(checked.commit.slice(0, 7))}, ${esc(checked.at)})`
        : ''
    }. Snippets that failed are marked “known compile error” and are being fixed; nothing here claims a snippet is correct beyond that check. Re-run it with <code>node tools/check-snippets.mjs</code> and commit <code>tools/site-data.json</code>.</p>
    <h2>How the site is built</h2>
    <p><code>tools/build.mjs</code> parses every snippet in the repository and writes the pages you are reading; <code>.github/workflows/deploy.yml</code> runs it on every push to <code>${esc(
      BRANCH,
    )}</code> and deploys the result to GitHub Pages. There is no backend and no tracking.</p>
    <h2>Licence</h2>
    <p>The repository and this site are released under the MIT Licence — see <a href="${REPO_URL}/blob/${BRANCH}/LICENSE">LICENSE</a>.</p>
    <h2>Elsewhere</h2>
    <p>${[
      ['Codeforces', 'https://codeforces.com/profile/Yousry_Essam'],
      ['HackerRank', 'https://www.hackerrank.com/profile/Yousry_Essam'],
      ['AtCoder', 'https://atcoder.jp/users/Yousry_Essam'],
      ['LeetCode', 'https://leetcode.com/u/Yousry_Essam'],
      ['VJudge', 'https://vjudge.net/user/yousry21'],
    ]
      .map(([n, u]) => `<a href="${u}">${n}</a>`)
      .join(' · ')}</p>
  </section>`;
  return layout({
    title: 'Credits and sources — Competitive Programming Library',
    description: 'Who wrote the snippets and the ECPC 2024 reference, how the site is built, and the licence.',
    root: '',
    body,
    active: 'credits',
  });
}

function render404() {
  const body = `  <h1>Page not found</h1>
  <p class="lede">That page does not exist. <a href="/${REPO.split('/')[1]}/">Go to the index</a> and search there.</p>`;
  return layout({
    title: 'Page not found — Competitive Programming Library',
    description: 'Page not found.',
    root: `/${REPO.split('/')[1]}/`,
    body,
    active: '',
  });
}

// ------------------------------------------------------------------- main ---

const data = readData();
const snippets = collectSnippets().map((rel) =>
  parseSnippet(rel, fs.readFileSync(path.join(ROOT, rel), 'utf8')),
);

for (const s of snippets) {
  s.pdfPage = data.pdfPages?.[s.path] ?? null;
  const check = data.compile?.snippets?.[s.path];
  s.status = check ? (check.compiles ? 'ok' : 'broken') : 'unchecked';
}

const categoryMap = new Map();
for (const s of snippets) {
  if (!categoryMap.has(s.category)) categoryMap.set(s.category, []);
  categoryMap.get(s.category).push(s);
}
const categories = [...categoryMap.entries()]
  .map(([name, list]) => ({ name, slug: slugify(name), snippets: list }))
  .sort((a, b) => a.name.localeCompare(b.name));

const write = (rel, content) => {
  const file = path.join(OUT, rel);
  fs.mkdirSync(path.dirname(file), { recursive: true });
  fs.writeFileSync(file, content);
};

fs.rmSync(OUT, { recursive: true, force: true });
fs.mkdirSync(OUT, { recursive: true });

write('index.html', renderHome(snippets, categories, data));
for (const cat of categories) {
  write(`category/${cat.slug}.html`, renderCategory(cat));
  for (const s of cat.snippets) {
    write(`snippet/${s.slug}.html`, renderSnippet(s, cat.snippets));
  }
}
write('reference.html', renderReference(snippets, categories, data));
write('credits.html', renderCredits(snippets, data));
write('404.html', render404());

fs.mkdirSync(path.join(OUT, 'assets'), { recursive: true });
for (const asset of ['style.css', 'app.js']) {
  fs.copyFileSync(path.join(ROOT, 'site', asset), path.join(OUT, 'assets', asset));
}
fs.copyFileSync(path.join(ROOT, PDF_FILE), path.join(OUT, 'assets', PDF_SLUG));
fs.writeFileSync(path.join(OUT, '.nojekyll'), '');

const index = {
  generatedAt: new Date().toISOString(),
  repository: REPO_URL,
  branch: BRANCH,
  site: SITE_URL,
  team: { name: TEAM_NAME, members: TEAM, contest: CONTEST },
  counts: { snippets: snippets.length, categories: categories.length },
  categories: categories.map((cat) => ({
    name: cat.name,
    slug: cat.slug,
    count: cat.snippets.length,
    snippets: cat.snippets.map((s) => s.slug),
  })),
  snippets: snippets.map((s) => ({
    slug: s.slug,
    name: s.name,
    path: s.path,
    category: s.category,
    subcategory: s.subcategory,
    kind: s.kind,
    lines: s.lines,
    functions: s.functions,
    structs: s.structs,
    macros: s.macros,
    complexity: s.complexity,
    complexities: s.complexities,
    notes: s.notes,
    pdfPage: s.pdfPage,
    compiles: s.status === 'ok' ? true : s.status === 'broken' ? false : null,
    page: `${SITE_URL}snippet/${s.slug}.html`,
    source: `${REPO_URL}/blob/${BRANCH}/${encodeURI(s.path)}`,
    code: s.code,
  })),
};
write('data/index.json', JSON.stringify(index, null, 2));

console.log(
  `Built ${snippets.length} snippets in ${categories.length} categories -> ${path.relative(process.cwd(), OUT) || OUT}`,
);
for (const cat of categories) console.log(`  ${cat.name}: ${cat.snippets.length}`);
