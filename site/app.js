/* Progressive enhancement only: the site is fully readable without this file. */
(() => {
  'use strict';

  /* ------------------------------------------------------------- theme --- */
  const root = document.documentElement;
  const THEME_KEY = 'cp-library-theme';
  const toggle = document.querySelector('[data-theme-toggle]');

  const systemDark = () => window.matchMedia('(prefers-color-scheme: dark)').matches;

  function applyTheme(theme) {
    if (theme === 'light' || theme === 'dark') {
      root.dataset.theme = theme;
    } else {
      delete root.dataset.theme;
    }
    if (toggle) {
      const dark = theme === 'dark' || (theme !== 'light' && systemDark());
      toggle.setAttribute('aria-label', dark ? 'Switch to light theme' : 'Switch to dark theme');
      toggle.setAttribute('title', dark ? 'Switch to light theme' : 'Switch to dark theme');
    }
  }

  let stored = null;
  try {
    stored = localStorage.getItem(THEME_KEY);
  } catch (error) {
    stored = null;
  }
  applyTheme(stored);

  if (toggle) {
    toggle.addEventListener('click', () => {
      const dark = root.dataset.theme === 'dark' || (!root.dataset.theme && systemDark());
      const next = dark ? 'light' : 'dark';
      try {
        localStorage.setItem(THEME_KEY, next);
      } catch (error) {
        /* private mode: the choice just does not persist */
      }
      applyTheme(next);
    });
  }

  /* ------------------------------------------------------------ search --- */
  const input = document.getElementById('q');
  const status = document.querySelector('[data-search-status]');
  const empty = document.querySelector('[data-empty]');
  const rows = [...document.querySelectorAll('[data-search]')];
  const groups = [...document.querySelectorAll('[data-group]')];

  if (input && rows.length) {
    const total = rows.length;
    let visible = rows;

    const normalise = (value) => value.toLowerCase().replace(/\s+/g, ' ').trim();

    function matches(haystack, needle) {
      if (haystack.includes(needle)) return true;
      // subsequence match: "zfun" finds "z-function"
      let i = 0;
      for (const char of haystack) {
        if (char === needle[i]) i += 1;
        if (i === needle.length) return true;
      }
      return false;
    }

    function filter() {
      const query = normalise(input.value);
      visible = [];
      for (const row of rows) {
        const haystack = row.dataset.search || '';
        const show = query === '' || matches(haystack, query);
        row.hidden = !show;
        if (show) visible.push(row);
      }
      for (const group of groups) {
        const hasVisible = [...group.querySelectorAll('[data-search]')].some((row) => !row.hidden);
        group.hidden = !hasVisible;
      }
      if (empty) empty.hidden = visible.length !== 0;
      if (status) {
        status.textContent =
          query === ''
            ? ''
            : `${visible.length} of ${total} snippet${total === 1 ? '' : 's'} match “${input.value.trim()}”`;
      }
    }

    let timer = 0;
    input.addEventListener('input', () => {
      window.clearTimeout(timer);
      timer = window.setTimeout(filter, 40);
    });

    input.addEventListener('keydown', (event) => {
      if (event.key === 'Enter' && visible.length) {
        const link = visible[0].querySelector('a');
        if (link) link.click();
      }
      if (event.key === 'ArrowDown' && visible.length) {
        event.preventDefault();
        const link = visible[0].querySelector('a');
        if (link) link.focus();
      }
      if (event.key === 'Escape') {
        input.value = '';
        filter();
      }
    });

    document.addEventListener('keydown', (event) => {
      if (event.key === '/' && document.activeElement !== input) {
        event.preventDefault();
        input.focus();
      }
    });
  }

  /* -------------------------------------------------------------- copy --- */
  for (const button of document.querySelectorAll('[data-copy]')) {
    button.addEventListener('click', async () => {
      const block = button.closest('.code-block');
      const code = block && block.querySelector('code');
      if (!code) return;
      const text = code.textContent;
      try {
        await navigator.clipboard.writeText(text);
      } catch (error) {
        const range = document.createRange();
        range.selectNodeContents(code);
        const selection = window.getSelection();
        selection.removeAllRanges();
        selection.addRange(range);
        document.execCommand('copy');
        selection.removeAllRanges();
      }
      button.textContent = 'Copied';
      button.dataset.copied = 'true';
      window.setTimeout(() => {
        button.textContent = 'Copy';
        delete button.dataset.copied;
      }, 1600);
    });
  }
})();
