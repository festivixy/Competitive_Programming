import { readFile } from "./repository.js";

const EDITOR_MODES = {
  c: "text/x-csrc",
  cc: "text/x-c++src",
  cpp: "text/x-c++src",
  java: "text/x-java",
  py: "text/x-python",
};
const TAB_SIZE = 4;

function showInEditor(container, path, code) {
  // The editor comes from a CDN; without it the code is still readable.
  if (!window.CodeMirror) {
    const plain = document.createElement("pre");
    plain.textContent = code;
    container.replaceChildren(plain);
    return;
  }
  container.replaceChildren();
  window.CodeMirror(container, {
    value: code,
    mode: EDITOR_MODES[path.split(".").pop().toLowerCase()],
    lineNumbers: true,
    readOnly: true,
    tabSize: TAB_SIZE,
    // Leave these to the page: Esc closes the panel and Tab moves on.
    extraKeys: { Esc: false, Tab: false, "Shift-Tab": false },
    screenReaderLabel: `Code of ${path}`,
  });
}

export function createCodePanel(panel) {
  const title = panel.querySelector("[data-panel-title]");
  const folder = panel.querySelector("[data-panel-folder]");
  const body = panel.querySelector("[data-panel-body]");
  let currentRow = null;

  function markRow(row) {
    currentRow?.removeAttribute("aria-current");
    row?.setAttribute("aria-current", "true");
    currentRow = row;
  }

  function close() {
    const row = currentRow;
    markRow(null);
    panel.hidden = true;
    row?.focus({ preventScroll: true });
  }

  panel.querySelector("[data-panel-close]").addEventListener("click", close);
  document.addEventListener("keydown", (event) => {
    if (event.key === "Escape" && !panel.hidden) close();
  });

  return async function openCode(path, row) {
    markRow(row);
    const slash = path.lastIndexOf("/");
    title.textContent = path.slice(slash + 1);
    folder.textContent = path.slice(0, slash).replaceAll("/", " / ");
    body.textContent = "Loading…";
    panel.hidden = false;
    row.scrollIntoView({ block: "nearest" });

    try {
      const [code] = await Promise.all([
        readFile(path),
        // The editor measures its text once, so wait for the font. If the font
        // is blocked, the next one in the list does.
        document.fonts.load('1em "CMU Typewriter Text"').catch(() => {}),
      ]);
      if (row === currentRow) showInEditor(body, path, code);
    } catch (error) {
      console.error(error);
      if (row === currentRow) {
        body.textContent = "This file could not be loaded. Click it again to retry.";
      }
    }
  };
}
