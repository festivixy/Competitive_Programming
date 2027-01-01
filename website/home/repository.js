// Reads the repository straight from GitHub, so a push is all it takes to
// update the page.

const REPOSITORY = "festivixy/Competitive_Programming";
const BRANCH = "main";
const SAVED_LIST = "competitive-programming-files";

async function getJson(url, options) {
  const response = await fetch(url, options);
  if (!response.ok) throw new Error(`${url} answered ${response.status}`);
  return response.json();
}

async function listFromGitHub() {
  const { tree } = await getJson(
    `https://api.github.com/repos/${REPOSITORY}/git/trees/${BRANCH}?recursive=1`,
  );
  return tree.filter(({ type }) => type === "blob").map(({ path, size }) => ({ path, size }));
}

function saveList(files) {
  try {
    localStorage.setItem(SAVED_LIST, JSON.stringify(files));
  } catch (error) {
    console.warn("The file list could not be saved for later.", error);
  }
}

function readSavedList() {
  try {
    return JSON.parse(localStorage.getItem(SAVED_LIST));
  } catch {
    return null;
  }
}

// This mirror can be a day behind a push, and lets browsers keep its answer for
// a year unless they are told to ask again.
async function listFromMirror() {
  const { files } = await getJson(
    `https://data.jsdelivr.com/v1/packages/gh/${REPOSITORY}@${BRANCH}?structure=flat`,
    { cache: "no-cache" },
  );
  return files.map(({ name, size }) => ({ path: name.slice(1), size }));
}

// GitHub allows 60 anonymous requests an hour per network. When it turns the
// request away, the last list it gave this browser is the next best.
export async function listFiles() {
  try {
    const files = await listFromGitHub();
    saveList(files);
    return { files, isCurrent: true };
  } catch (error) {
    console.warn("GitHub did not return the file list; using an older one.", error);
    return { files: readSavedList() ?? (await listFromMirror()), isCurrent: false };
  }
}

// The problem index is published next to the page.
export async function readProblemIndex() {
  const response = await fetch("problems.csv");
  if (!response.ok) throw new Error(`problems.csv answered ${response.status}`);
  return response.text();
}

export async function readFile(path) {
  const encodedPath = path.split("/").map(encodeURIComponent).join("/");
  const response = await fetch(
    `https://raw.githubusercontent.com/${REPOSITORY}/${BRANCH}/${encodedPath}`,
  );
  if (!response.ok) throw new Error(`${path} answered ${response.status}`);
  return response.text();
}
