import { buildTree, solvedPaths } from "./catalog.js";
import { createCodePanel } from "./code-panel.js";
import { describeProgress, parseCsv } from "./progress.js";
import { listFiles, readProblemIndex } from "./repository.js";

const status = document.querySelector("[data-status]");
const contents = document.querySelector("[data-contents]");
const openCode = createCodePanel(document.querySelector("[data-panel]"));

function element(tag, className, ...children) {
  const node = document.createElement(tag);
  if (className) node.className = className;
  node.append(...children);
  return node;
}

function renderFile({ name, path }) {
  const check = element("span", "check");
  check.setAttribute("role", "img");
  check.setAttribute("aria-label", "Solved");
  const button = element("button", "file", check, element("span", "file-name", name));
  button.type = "button";
  button.addEventListener("click", () => openCode(path, button));
  return element("li", "", button);
}

function renderFolder(folder, parentPath, progress) {
  const path = `${parentPath}${folder.name}`;
  const summary = element("summary", "", element("span", "folder-name", folder.name));
  if (progress.has(path)) {
    const leader = element("span", "leader");
    leader.setAttribute("aria-hidden", "true");
    // Lines may break between "Gold done" and "Platinum 2 left", not inside them.
    const text = progress.get(path).replace(/ (?=done|\d+ left|left)/g, "\u00a0");
    summary.append(leader, element("span", "progress", text));
  }
  const level = renderLevel(folder, `${path}/`, progress);
  return element("li", "", element("details", "", summary, level));
}

function renderLevel({ folders, files }, path, progress) {
  return element(
    "ul",
    "",
    ...folders.map((folder) => renderFolder(folder, path, progress)),
    ...files.map(renderFile),
  );
}

// Without the problem index, folders are listed without a status.
async function readProgress(tree, indexText) {
  try {
    return describeProgress(tree, parseCsv(await indexText));
  } catch (error) {
    console.error(error);
    return new Map();
  }
}

async function showCatalog() {
  try {
    const indexText = readProblemIndex();
    const { files, isCurrent } = await listFiles();
    const tree = buildTree(solvedPaths(files));
    contents.replaceChildren(renderLevel(tree, "", await readProgress(tree, indexText)));
    const note = isCurrent ? "" : " (GitHub is busy, so this list may be out of date)";
    status.textContent = `${tree.count} solved${note}`;
  } catch (error) {
    console.error(error);
    status.textContent = "The file list could not be loaded. Check your connection and reload the page.";
  }
}

showCatalog();
