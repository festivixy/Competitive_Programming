// Turns the repository's file list into the folders shown on the home page.

// Everything else at the top level is treated as a contest folder, so a new
// contest shows up without touching this list.
const NOT_CONTESTS = new Set([
  ".github",
  "Algorithms",
  "Notes",
  "Practice",
  "bits",
  "build",
  "tools",
  "website",
]);
const SOURCE_FILE = /\.(cpp|cc|c|java|py)$/i;
const BUILD_OUTPUT = /\/cmake-build-[^/]*\//;
// "name 2.cpp" is a file-system copy of "name.cpp".
const COPY_NUMBER = / \d+(\.[^.]+)$/;
// An empty file, or one holding a single line break.
const BLANK_BYTES = 2;

const byName = (a, b) => a.localeCompare(b, "en", { numeric: true });
const sortedUnique = (names) => [...new Set(names)].sort(byName);

function isSolution({ path, size }) {
  return (
    path.includes("/") &&
    !NOT_CONTESTS.has(path.split("/")[0]) &&
    SOURCE_FILE.test(path) &&
    !BUILD_OUTPUT.test(path) &&
    size > BLANK_BYTES
  );
}

export function solvedPaths(files) {
  const paths = files.filter(isSolution).map(({ path }) => path);
  const listed = new Set(paths);
  return paths.filter(
    (path) => !COPY_NUMBER.test(path) || !listed.has(path.replace(COPY_NUMBER, "$1")),
  );
}

export function buildTree(paths, base = "") {
  const names = paths.map((path) => path.slice(base.length));
  const folderNames = names
    .filter((name) => name.includes("/"))
    .map((name) => name.slice(0, name.indexOf("/")));
  const fileNames = names.filter((name) => !name.includes("/"));

  return {
    folders: sortedUnique(folderNames).map((name) => {
      const prefix = `${base}${name}/`;
      return { name, ...buildTree(paths.filter((path) => path.startsWith(prefix)), prefix) };
    }),
    files: sortedUnique(fileNames).map((name) => ({ name, path: base + name })),
    count: paths.length,
  };
}
