import { buildTree, solvedPaths } from "./catalog.js";
import { createCodePanel } from "./code-panel.js";
import { listFiles } from "./repository.js";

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

function renderFolder(folder) {
  const leader = element("span", "leader");
  leader.setAttribute("aria-hidden", "true");
  const summary = element(
    "summary",
    "",
    element("span", "folder-name", folder.name),
    leader,
    element("span", "count", String(folder.count)),
  );
  return element("li", "", element("details", "", summary, renderLevel(folder)));
}

function renderLevel({ folders, files }) {
  return element("ul", "", ...folders.map(renderFolder), ...files.map(renderFile));
}

async function showCatalog() {
  try {
    const tree = buildTree(solvedPaths(await listFiles()));
    contents.replaceChildren(renderLevel(tree));
    status.textContent = `${tree.count} solved`;
  } catch (error) {
    console.error(error);
    status.textContent = "The file list could not be loaded. Check your connection and reload the page.";
  }
}

showCatalog();
