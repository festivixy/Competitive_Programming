// Reads the repository straight from GitHub, so a push is all it takes to
// update the page.

const REPOSITORY = "festivixy/Competitive_Programming";
const BRANCH = "main";

async function getJson(url) {
  const response = await fetch(url);
  if (!response.ok) throw new Error(`${url} answered ${response.status}`);
  return response.json();
}

async function listFromGitHub() {
  const { tree } = await getJson(
    `https://api.github.com/repos/${REPOSITORY}/git/trees/${BRANCH}?recursive=1`,
  );
  return tree.filter(({ type }) => type === "blob").map(({ path, size }) => ({ path, size }));
}

// GitHub allows 60 anonymous requests an hour per network. This mirror can lag
// behind a push, so it is only used when GitHub turns the request away.
async function listFromMirror() {
  const { files } = await getJson(
    `https://data.jsdelivr.com/v1/packages/gh/${REPOSITORY}@${BRANCH}?structure=flat`,
  );
  return files.map(({ name, size }) => ({ path: name.slice(1), size }));
}

export async function listFiles() {
  try {
    return await listFromGitHub();
  } catch (error) {
    console.warn("GitHub did not return the file list; using the mirror.", error);
    return listFromMirror();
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
