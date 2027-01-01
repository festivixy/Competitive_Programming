// Works out how complete each contest folder is by matching solution files
// against the problem index in problems.csv.

const DIVISIONS = { B: "Bronze", S: "Silver", G: "Gold", P: "Platinum" };
const SESSIONS = {
  jan: "January",
  january: "January",
  feb: "February",
  february: "February",
  mar: "March",
  march: "March",
  nov: "November",
  november: "November",
  dec: "December",
  december: "December",
  uso: "US Open",
  open: "US Open",
};
const NUMBERED_CONTESTS = { contest1: "First", contest2: "Second", contest3: "Third" };
// Before 2026 the same three contests were named after months.
const NUMBERED_SINCE = 2026;
const NUMBERED_MONTHS = { contest1: "December", contest2: "January", contest3: "February" };

// Junior problems that were also set in the Senior paper; the index lists them
// under Senior only.
const SHARED_CCC = {
  2000: { J3: "S1", J4: "S2", J5: "S3" },
  2001: { J3: "S1", J4: "S2", J5: "S3" },
  2002: { J3: "S1", J4: "S2", J5: "S3" },
  2003: { J3: "S1", J4: "S2", J5: "S3" },
  2008: { J5: "S5" },
  2009: { J5: "S3" },
  2012: { J5: "S4" },
  2013: { J3: "S1", J5: "S3" },
  2014: { J4: "S1", J5: "S2" },
  2016: { J5: "S2" },
  2017: { J5: "S3" },
  2018: { J4: "S2" },
  2019: { J4: "S1" },
  2020: { J5: "S2" },
  2021: { J5: "S2" },
  2022: { J4: "S2" },
  2023: { J4: "S1" },
};
const CCC_NUMBERS = [1, 2, 3, 4, 5];

// The index mixes practice tasks into some IOI years, so the size is set here.
const IOI_TASKS = 6;
const IOI_TASKS_BY_YEAR = { 2009: 8, 2010: 8 };

const SAME_TITLE = 0.55;
const CLEARLY_SAME_TITLE = 0.85;
const CONTAINED_TITLE = 0.9;
const WRONG_NUMBER_PENALTY = 0.3;

const DONE = "done";

export function parseCsv(text) {
  const records = [[]];
  let field = "";
  let quoted = false;
  const endField = () => {
    records.at(-1).push(field);
    field = "";
  };
  for (let i = 0; i < text.length; i += 1) {
    const character = text[i];
    if (quoted) {
      if (character !== '"') field += character;
      else if (text[i + 1] === '"') {
        field += '"';
        i += 1;
      } else quoted = false;
    } else if (character === '"') quoted = true;
    else if (character === ",") endField();
    else if (character === "\n") {
      endField();
      records.push([]);
    } else if (character !== "\r") field += character;
  }
  endField();
  const [header, ...rows] = records.filter((record) => record.length > 1);
  return rows.map((row) => Object.fromEntries(header.map((name, i) => [name, row[i]])));
}

// --- names -------------------------------------------------------------------

const ROMAN = { i: "1", ii: "2", iii: "3", iv: "4" };

export function titleKey(title) {
  return title
    .normalize("NFKD")
    .toLowerCase()
    .replace(/\(.*?\)/g, "")
    .replace(/\b(i{1,3}|iv)$/, (numeral) => ROMAN[numeral])
    .replace(/[^a-z0-9]/g, "");
}

function fileKey(name) {
  const stem = name
    .replace(/\.[^.]+$/, "")
    .replace(/ \d+$/, "")
    .replace(/-[A-Z][a-z]+$/, "")
    .replace(/[_-]v\d+$/i, "")
    .replace(/^[BSGP]\d*_/, "")
    .replace(/(?<=[a-z])II$/, "2");
  return titleKey(stem);
}

function commonLength(a, b) {
  let previous = new Array(b.length + 1).fill(0);
  for (const letter of a) {
    const current = [0];
    for (let j = 0; j < b.length; j += 1) {
      current.push(letter === b[j] ? previous[j] + 1 : Math.max(previous[j + 1], current[j]));
    }
    previous = current;
  }
  return previous[b.length];
}

const endNumber = (key) => key.match(/\d$/)?.[0] ?? "1";

// 1 for the same name, near 0 for unrelated ones. File names are usually
// shortened titles, so letters missing from the file cost less.
export function similarity(file, title) {
  if (file === title) return 1;
  if (file.length < 2) return 0;
  const penalty = endNumber(file) === endNumber(title) ? 0 : WRONG_NUMBER_PENALTY;
  if (file.length > 2 && (title.includes(file) || file.includes(title))) {
    return CONTAINED_TITLE - penalty;
  }
  const common = commonLength(file, title);
  return common / file.length / 2 + common / (file.length + title.length) - penalty;
}

// --- contests ----------------------------------------------------------------

function contestOf({ origin, contest, year, label }) {
  if (origin === "usaco") {
    const session = contest.match(/^USACO \d{4} (US Open|[A-Z][a-z]+)/)?.[1];
    const name = session === "Dec" ? "December" : session;
    return { id: `usaco/${year}/${name}/${label}`, name: label };
  }
  if (origin === "ccc") {
    const stream = { J: "Junior", S: "Senior" }[label[0]];
    return /^[JS][1-5]$/.test(label) ? { id: `ccc/${year}/${stream}`, name: stream } : null;
  }
  if (origin === "cco") {
    if (label.includes("(L2)")) return null;
    return { id: label.startsWith("QR") ? `cco/${year}/qualification` : `cco/${year}/`, name: "" };
  }
  if (origin === "cses") return { id: `cses/${contest.split(" - ")[1]}`, name: "" };
  if (origin === "egoi" || origin === "boi") return { id: `${origin}/${year}/`, name: "" };
  return null;
}

// Map of contest id -> { name, problems: Map of problem -> title key }.
function indexContests(rows) {
  const contests = new Map();
  for (const row of rows) {
    const contest = contestOf(row);
    if (!contest) continue;
    if (!contests.has(contest.id)) contests.set(contest.id, { name: contest.name, problems: new Map() });
    const usesLabels = row.origin === "ccc" || row.origin === "cco";
    const { problems } = contests.get(contest.id);
    const title = titleKey(row.title);
    const problem = usesLabels ? row.label : title;
    if (!problems.has(problem)) problems.set(problem, title);
  }
  for (const [year, shared] of Object.entries(SHARED_CCC)) {
    const junior = contests.get(`ccc/${year}/Junior`);
    const senior = contests.get(`ccc/${year}/Senior`);
    for (const [label, seniorLabel] of Object.entries(shared)) {
      junior?.problems.set(label, senior?.problems.get(seniorLabel) ?? "");
    }
  }
  for (const [id, { problems }] of contests) {
    if (!/^ccc\/\d+\/Junior$/.test(id)) continue;
    for (const number of CCC_NUMBERS) if (!problems.has(`J${number}`)) problems.set(`J${number}`, "");
  }
  return contests;
}

const startingWith = (contests, prefix) => [...contests.keys()].filter((id) => id.startsWith(prefix));

function bestMatch(contests, ids, key) {
  let best = { score: 0 };
  for (const id of ids) {
    for (const [problem, title] of contests.get(id).problems) {
      const score = title ? similarity(key, title) : 0;
      if (score > best.score) best = { id, problem, score };
    }
  }
  return best;
}

const titled = (match) => (match.score >= SAME_TITLE ? match : null);

function bestExact(contests, ids, key) {
  for (const id of ids) {
    for (const [problem, title] of contests.get(id).problems) if (title === key) return { id, problem, score: 1 };
  }
  return null;
}

function fullYear(segment) {
  const year = Number(segment);
  return year >= 90 ? 1900 + year : 2000 + year;
}

const yearIn = (segments) => {
  const segment = segments.find((name) => /^\d{2}$/.test(name));
  return segment && fullYear(segment);
};

// --- one reader per contest family ---------------------------------------------
// Each returns { id, problem, score }, or null for a file that is not in the
// index. USACO may also return { id } alone: see missingFrom. A misfiled problem
// counts for its own contest, not for the folder it is in.

function readUsaco(contests, segments, name) {
  const year = yearIn(segments);
  const folder = segments.findLast((segment) => SESSIONS[segment.toLowerCase()] || NUMBERED_MONTHS[segment]);
  const division = DIVISIONS[name.match(/^([BSGP])\d*_/)?.[1]];
  const key = fileKey(name);

  let session = SESSIONS[folder?.toLowerCase()];
  let sessionYear = year;
  if (NUMBERED_MONTHS[folder]) {
    session = year >= NUMBERED_SINCE ? NUMBERED_CONTESTS[folder] : NUMBERED_MONTHS[folder];
    if (session === "December") sessionYear = year - 1;
  }
  const inDivision = (id) => !division || id.endsWith(`/${division}`) || id.endsWith("/");

  const nearby = session
    ? startingWith(contests, `usaco/${sessionYear}/${session}/`).filter(inDivision)
    : [];
  const match = bestMatch(contests, nearby, key);
  // "cowlibi" is Cow-libi 2 in the contest that set it.
  const isNumberedTitle = contests.get(match.id)?.problems.get(match.problem).replace(/\d$/, "") === key;
  if (match.score >= CLEARLY_SAME_TITLE || isNumberedTitle) return match;

  const thisYear = startingWith(contests, `usaco/${year}/`).filter(inDivision);
  const sameYear = bestMatch(contests, thisYear, key);
  const isInYear = sameYear.score >= CLEARLY_SAME_TITLE;
  if (!session) return isInYear ? sameYear : null;

  const anyYear = startingWith(contests, "usaco/").filter(inDivision);
  const misfiled = bestExact(contests, [...thisYear, ...anyYear], key) ?? (isInYear ? sameYear : null);
  if (misfiled) return { ...misfiled, isMisfiled: true };
  if (division && match.score >= SAME_TITLE) return match;
  return division && nearby.length === 1 ? { id: nearby[0] } : null;
}

function readCcc(contests, segments, name) {
  const year = yearIn(segments);
  const label = name.replace(/\.[^.]+$/, "").match(/([js])([1-5])(?![a-z0-9])|([js])([1-5])v\d/i);
  const letter = (label?.[1] ?? label?.[3] ?? segments[1] ?? "").toUpperCase();
  const id = `ccc/${year}/${letter === "J" ? "Junior" : "Senior"}`;
  if (!contests.has(id)) return null;
  if (label) return { id, problem: `${letter}${label[2] ?? label[4]}`, score: 1 };
  return titled(bestMatch(contests, [id], fileKey(name)));
}

const readYearly = (origin) => (contests, segments, name) => {
  const ids = startingWith(contests, `${origin}/${yearIn(segments)}/`);
  // "Ecakes" is problem E, Cakes.
  return titled(bestMatch(contests, ids, fileKey(name.replace(/^[A-H](?=[a-z])/, ""))));
};

// The section whose titles fit the most files of the folder. Files there often
// drop a shared part of the title: "cost" is Sliding Window Cost.
function sectionOf(contests, names) {
  const keys = names.map(fileKey);
  const votes = startingWith(contests, "cses/").map((id) => {
    const titles = [...contests.get(id).problems.values()];
    return { id, total: keys.filter((key) => titles.some((title) => title.includes(key))).length };
  });
  return votes.reduce((best, vote) => (vote.total > best.total ? vote : best)).id;
}

function readCses(contests, segments, name, section) {
  return titled(bestMatch(contests, [section], fileKey(name)));
}

const READERS = {
  USACO: readUsaco,
  CCC: readCcc,
  CCO: readYearly("cco"),
  EGOI: readYearly("egoi"),
  BOI: readYearly("boi"),
  CSES: readCses,
  "CSES V2": readCses,
};

// --- progress ----------------------------------------------------------------

// Every folder below and including this one, with its path as segments.
function allFolders(folder, segments) {
  return [
    { folder, segments },
    ...folder.folders.flatMap((child) => allFolders(child, [...segments, child.name])),
  ];
}

const ioiTasks = (year) => IOI_TASKS_BY_YEAR[year] ?? IOI_TASKS;

// IOI files are numbered or named, one per task, so they only need counting.
function readIoi(segments, name) {
  const year = yearIn(segments);
  return year
    ? { id: `ioi/${year}`, problem: fileKey(name.replace(/^IOI\d{2}_?/i, "")), score: 1 }
    : null;
}

// What was solved in each contest, for one top-level folder.
function tally(contests, top) {
  const results = new Map();
  const contestsIn = new Map();
  const matches = [];

  for (const { folder, segments } of allFolders(top, [top.name])) {
    const names = folder.files.map(({ name }) => name);
    const section = top.name.startsWith("CSES") && names.length ? sectionOf(contests, names) : null;
    const ids = new Set();
    for (const name of names) {
      const found =
        top.name === "IOI"
          ? readIoi(segments, name)
          : (READERS[top.name]?.(contests, segments, name, section) ?? null);
      if (!found) continue;
      matches.push({ ...found, key: fileKey(name) });
      if (!found.isMisfiled) ids.add(found.id);
    }
    contestsIn.set(segments.join("/"), ids);
  }

  // Sure matches go first, so that a loose one cannot take the same problem.
  const isSure = ({ score = 0 }) => score >= CLEARLY_SAME_TITLE;
  for (const match of [...matches.filter(isSure), ...matches.filter((found) => !isSure(found))]) {
    const { id, problem, key } = match;
    if (!results.has(id)) results.set(id, { solved: new Set(), keys: new Set(), unmatched: new Set() });
    const result = results.get(id);
    result.keys.add(key);
    if (problem && (isSure(match) || !result.solved.has(problem))) result.solved.add(problem);
    else result.unmatched.add(key);
  }

  for (const [year, shared] of Object.entries(SHARED_CCC)) {
    const junior = results.get(`ccc/${year}/Junior`);
    const senior = results.get(`ccc/${year}/Senior`);
    for (const [label, seniorLabel] of Object.entries(shared)) {
      if (senior?.solved.has(seniorLabel)) junior?.solved.add(label);
      if (junior?.solved.has(label)) senior?.solved.add(seniorLabel);
    }
  }
  return { results, contestsIn };
}

// "traversal2" next to "traversal" is a second attempt, not another problem.
const isSecondAttempt = (key, keys) => /\d$/.test(key) && keys.has(key.slice(0, -1));

// A USACO file says its division, and a division has only three problems, so a
// file whose name matches none of them stands for one that is left.
function missingFrom(contests, id, { solved, keys, unmatched }) {
  const size = id.startsWith("ioi/") ? ioiTasks(Number(id.split("/")[1])) : contests.get(id).problems.size;
  const oddlyNamed = [...unmatched].filter((key) => !isSecondAttempt(key, keys));
  const claimed = id.startsWith("usaco/") ? oddlyNamed.length : 0;
  return Math.max(0, size - solved.size - claimed);
}

const listNames = (names) =>
  names.length > 1 ? `${names.slice(0, -1).join(", ")} and ${names.at(-1)}` : names[0];

// "done", "2 left", or for USACO "Gold done, Platinum 2 left".
function contestText(parts) {
  const left = new Map();
  for (const { name, missing } of parts) left.set(name, (left.get(name) ?? 0) + missing);
  const total = [...left.values()].reduce((sum, missing) => sum + missing, 0);
  const divisions = Object.values(DIVISIONS).filter((division) => left.has(division));
  const isEveryDivision = divisions.length === Object.keys(DIVISIONS).length;
  if (!divisions.length || (isEveryDivision && !total)) return total ? `${total} left` : DONE;

  const done = divisions.filter((division) => !left.get(division));
  const open = divisions.filter((division) => left.get(division));
  return [
    // With every division started, naming the open ones is enough.
    ...(done.length && !isEveryDivision ? [`${listNames(done)} done`] : []),
    ...open.map((division) => `${division} ${left.get(division)} left`),
  ].join(", ");
}

// For a folder of contests; children without a status have nothing to add.
function groupText(children) {
  const known = children.filter(({ text }) => text);
  const open = known.filter(({ text }) => text !== DONE);
  if (!known.length) return "";
  if (!open.length) return DONE;
  if (open.length === 1 && known.length > 1) return `only ${open[0].name} left`;
  return known.some(({ hasDone }) => hasDone) ? "in progress" : "started";
}

// Map of folder path -> what to print beside it. Folders the index cannot judge
// are left out.
export function describeProgress(tree, rows) {
  const contests = indexContests(rows);
  const texts = new Map();

  for (const top of tree.folders) {
    const { results, contestsIn } = tally(contests, top);
    const contestsOf = (path, segments) => {
      const ids = [...contestsIn.get(path)];
      // A CCC folder holds one paper, even if a file from the other slipped in.
      const paper = { J: "/Junior", S: "/Senior" }[segments[1]];
      return top.name === "CCC" ? ids.filter((id) => id.endsWith(paper)) : ids;
    };

    const describe = (folder, segments) => {
      const path = segments.join("/");
      const children = folder.folders.map((child) => describe(child, [...segments, child.name]));
      const parts = contestsOf(path, segments).map((id) => ({
        name: contests.get(id)?.name,
        missing: missingFrom(contests, id, results.get(id)),
      }));
      const ownText = parts.length ? contestText(parts) : "";
      const text = children.length ? groupText(children) : ownText;
      if (text) texts.set(path, text);
      const hasDone = children.some((child) => child.hasDone) || parts.some(({ missing }) => !missing);
      return { name: folder.name, text, hasDone };
    };
    describe(top, [top.name]);
  }
  return texts;
}
