import assert from "node:assert/strict";
import test from "node:test";

import { buildTree } from "./catalog.js";
import { describeProgress, parseCsv, similarity, titleKey } from "./progress.js";

const problem = (origin, year, contest, label, title) => ({ origin, year, contest, label, title });
const usaco = (contest, label, titles) =>
  titles.map((title) => problem("usaco", contest.match(/\d{4}/)[0], contest, label, title));

const INDEX = [
  ...usaco("USACO 2024 January Gold", "Gold", ["Cowmpetency", "Nap Sort", "Walking in Manhattan"]),
  ...usaco("USACO 2024 January Platinum", "Platinum", ["Island Vacation", "Merging Cells", "Mooball Teams III"]),
  ...usaco("USACO 2024 December Gold", "Gold", ["Cowdependence", "Interstellar Intervals", "Job Completion"]),
  ...usaco("USACO 2025 January Platinum", "Platinum", ["DFS Order", "Shock Wave", "Watering the Plants"]),
  ...usaco("USACO 2026 Second Contest, Bronze", "Bronze", ["It's Mooin' Time IV", "Moo Hunt", "Purchasing Milk"]),
  ...usaco("USACO 2026 Second Contest, Gold", "Gold", [
    "Balancing the Barns",
    "Lexicographically Smallest Path",
    "The Chase",
  ]),
  ...usaco("USACO 2026 US Open", "", ["Arranging Cows", "Haybale Stacks", "Perfect Binary Trees"]),
  ...["J1", "J2", "J3", "J5"].map((label) => problem("ccc", "2022", "CCC 2022 Junior", label, `Junior ${label}`)),
  problem("ccc", "2022", "CCC 2022 Senior", "S1", "Good Fours and Good Fives"),
  problem("ccc", "2022", "CCC 2022 Senior", "S2", "Good Groups"),
  problem("ccc", "2022", "CCC 2022 Senior", "S3", "Good Samples"),
  problem("cco", "2024", "CCO 2024", "P1", "Treasure Hunt"),
  problem("cco", "2024", "CCO 2024", "P4", "Infiltration"),
  problem("cco", "2024", "CCO 2024", "P4", "Infiltration (Hard)"),
  problem("cses", "", "CSES Problem Set - Graph Algorithms", "", "Round Trip"),
  problem("cses", "", "CSES Problem Set - Graph Algorithms", "", "Round Trip II"),
  problem("cses", "", "CSES Problem Set - Graph Algorithms", "", "Labyrinth"),
  problem("cses", "", "CSES Problem Set - Tree Algorithms", "", "Tree Diameter"),
  problem("cses", "", "CSES Problem Set - Range Queries", "", "Missing Coin Sum Queries"),
  problem("cses", "", "CSES Problem Set - Range Queries", "", "Hotel Queries"),
  problem("cses", "", "CSES Problem Set - Range Queries", "", "Salary Queries"),
  problem("cses", "", "CSES Problem Set - Sorting and Searching", "", "Missing Coin Sum"),
];

const progressOf = (...paths) => describeProgress(buildTree(paths), INDEX);
const textOf = (folder, ...names) => progressOf(...names.map((name) => `${folder}/${name}`)).get(folder);

test("parses quoted CSV fields, escaped quotes, and CRLF", () => {
  assert.deepEqual(parseCsv('a,b\r\n"x, ""y""",2\r\n,3\r\n'), [
    { a: 'x, "y"', b: "2" },
    { a: "", b: "3" },
  ]);
});

test("compares titles without accents, punctuation, qualifiers, or Roman numerals", () => {
  assert.equal(titleKey("Prüfer Code"), "prufercode");
  assert.equal(titleKey("Round Trip II"), "roundtrip2");
  assert.equal(titleKey("Infiltration (Hard)"), "infiltration");
  assert.ok(similarity("minsumofmax", titleKey("Minimum Sum of Maximums")) > 0.55);
  assert.ok(similarity("evasion", titleKey("The Chase")) < 0.55);
});

test("names the USACO divisions that were started", () => {
  assert.equal(textOf("USACO/24/jan", "G_cowmpetency.cpp", "G_manhattan.cpp", "G_napsort.cpp"), "Gold done");
  assert.equal(
    textOf("USACO/24/jan", "G_cowmpetency.cpp", "G_manhattan.cpp", "G_napsort.cpp", "P_mergingcells.cpp", "P_islandvacation.cpp"),
    "Gold done, Platinum 1 left",
  );
});

test("lets an oddly named USACO file stand for the problem that is left", () => {
  assert.equal(textOf("USACO/26/contest2", "G_barnsbalancing.cpp", "G_smallestpath.cpp", "G_evasion.cpp"), "Gold done");
  assert.equal(textOf("USACO/26/contest2", "B_mooing.cpp", "B_moohunt.cpp", "B_purchasingmilk.cpp"), "Bronze done");
});

test("does not count a second attempt or a misfiled problem", () => {
  assert.equal(textOf("USACO/26/contest2", "B_moohunt.cpp", "B_moohunt2.cpp"), "Bronze 2 left");
  const texts = progressOf("USACO/26/contest2/G_evasion.cpp", "USACO/26/contest2/P_dfsorder.cpp");
  assert.equal(texts.get("USACO/26/contest2"), "Gold 2 left");
});

test("reads numbered contests before 2026 as months", () => {
  assert.equal(textOf("USACO/25/contest2", "P_dfsorder.cpp", "P_shockwave.cpp", "P_wateringplants.cpp"), "Platinum done");
  assert.equal(textOf("USACO/25/contest1", "G_cowdependence.cpp"), "Gold 2 left");
});

test("handles a USACO contest without divisions", () => {
  assert.equal(textOf("USACO/26/USO", "P_arrangingcows.cpp", "P_haybalestacks.cpp", "P_perfectbinarytrees.cpp"), "done");
});

test("counts a CCC problem shared by both papers in each of them", () => {
  const texts = progressOf("CCC/J/22/22j1.cpp", "CCC/J/22/22j2.cpp", "CCC/S/22/s2.cpp", "CCC/S/22/goodsamples.cpp");
  assert.equal(texts.get("CCC/J/22"), "2 left");
  assert.equal(texts.get("CCC/S/22"), "1 left");
});

test("ignores versions, languages, and files from the other CCC paper", () => {
  const texts = progressOf("CCC/J/22/22j1.cpp", "CCC/J/22/CCC22J1.java", "CCC/J/22/j1v2-Name.java", "CCC/S/22/22s1.cpp", "CCC/S/22/j3.cpp");
  assert.equal(texts.get("CCC/J/22"), "3 left");
  assert.equal(texts.get("CCC/S/22"), "2 left");
});

test("counts an easy and a hard version as one problem", () => {
  assert.equal(textOf("CCO/24", "treasurehunt.cpp", "treasurehunt2.cpp"), "1 left");
});

test("finds the CSES section from its files and keeps numbered titles apart", () => {
  assert.equal(textOf("CSES/Graphs", "labyrinth.cpp", "roundtrip2.cpp"), "1 left");
  assert.equal(textOf("CSES/Tree", "treediameter.cpp"), "done");
});

test("finds the CSES section when its files shorten the titles", () => {
  assert.equal(textOf("CSES/Range queries", "missingcoinsum.cpp", "hotel.cpp"), "1 left");
});

test("prefers the real contest of a misfiled problem to a loose match nearby", () => {
  const texts = progressOf("USACO/24/jan/G_napsort.cpp", "USACO/24/jan/G_cowdependence.cpp");
  assert.equal(texts.get("USACO/24/jan"), "Gold 2 left");
  assert.equal(textOf("USACO/24", "cowdependence.cpp"), "Gold 2 left");
});

test("keeps a sequel in the contest that set it", () => {
  const sequel = [
    ...usaco("USACO 2023 February Silver", "Silver", ["Cow-libi"]),
    ...usaco("USACO 2026 Second Contest, Silver", "Silver", ["Cow-libi 2"]),
  ];
  const texts = describeProgress(buildTree(["USACO/26/contest2/S_cowlibi.cpp"]), sequel);
  assert.equal(texts.get("USACO/26/contest2"), "Silver done");
});

test("does not call a year finished when only some divisions are", () => {
  const files = ["P_dfsorder.cpp", "P_shockwave.cpp", "P_wateringplants.cpp"];
  const texts = progressOf(...files.map((name) => `USACO/25/contest2/${name}`));
  assert.equal(texts.get("USACO/25"), undefined);
});

test("counts IOI tasks by file", () => {
  assert.equal(textOf("IOI/25", "IOI25_festival.cpp", "IOI25_triples.cpp", "IOI25_worldmap.cpp"), "3 left");
});

test("sums up a folder of contests in words", () => {
  const graphs = "CSES/Graphs/labyrinth.cpp";
  const tree = "CSES/Tree/treediameter.cpp";
  const ranges = "CSES/Range queries/hotel.cpp";
  assert.equal(progressOf(tree).get("CSES"), "done");
  assert.equal(progressOf(tree, graphs).get("CSES"), "only Graphs left");
  assert.equal(progressOf(tree, graphs, ranges).get("CSES"), undefined);
});

test("does not call a folder done when a silent folder inside it is open", () => {
  const texts = progressOf("CCC/J/22/22j1.cpp", "CCC/J/23/23j1.cpp");
  assert.equal(texts.get("CCC/J"), undefined);
  assert.equal(texts.get("CCC"), undefined);
});

test("names every division of a USACO contest, and counts the year as done only with all four", () => {
  const index = ["Bronze", "Silver", "Gold", "Platinum"].flatMap((division) =>
    usaco(`USACO 2026 Third Contest, ${division}`, division, [`${division} Alpha`, `${division} Omega`]),
  );
  const all = ["B", "S", "G", "P"].flatMap((letter, i) => {
    const division = ["bronze", "silver", "gold", "platinum"][i];
    return [`USACO/26/contest3/${letter}_${division}alpha.cpp`, `USACO/26/contest3/${letter}_${division}omega.cpp`];
  });
  const whole = describeProgress(buildTree(all), index);
  assert.equal(whole.get("USACO/26/contest3"), "Bronze done, Silver done, Gold done, Platinum done");
  assert.equal(whole.get("USACO/26"), "done");
  const partial = describeProgress(buildTree(all.slice(0, -1)), index);
  assert.equal(partial.get("USACO/26/contest3"), "Bronze done, Silver done, Gold done, Platinum 1 left");
  assert.equal(partial.get("USACO/26"), undefined);
});

test("survives files outside the usual folders", () => {
  const texts = progressOf("CCC/wowow.cpp", "CCC/J/22/22j1.cpp", "USACO/loose.cpp", "IOI/old.cpp", "CCC/S/99/s1.cpp");
  assert.equal(texts.get("CCC/J/22"), "4 left");
  assert.equal(texts.get("CCC/S/99"), undefined);
  assert.equal(texts.get("IOI"), undefined);
});

test("counts subtask listings of one problem once", () => {
  const index = ["Necklace (Subtask 1-3)", "Necklace (Subtask 4)", "Nautilus"].map((title) =>
    problem("boi", "2019", "BOI 2019", "", title),
  );
  const texts = describeProgress(buildTree(["BOI/19/necklace.cpp"]), index);
  assert.equal(texts.get("BOI/19"), "1 left");
});

test("does not let a version or a scratch file claim a problem", () => {
  assert.equal(textOf("USACO/26/contest2", "B_moohunt.cpp", "B_moohunt_v2.cpp"), "Bronze 2 left");
  assert.equal(textOf("CSES/Graphs", "labyrinth.cpp", "x.cpp"), "2 left");
});

test("says nothing where the index has nothing to compare with", () => {
  assert.equal(textOf("CodeForces/1076", "A_DBMB.cpp", "D_game.cpp"), undefined);
  assert.equal(textOf("CCC/CIW/26", "26q1.cpp"), undefined);
  assert.equal(textOf("CCO/24", "wowow.cpp"), undefined);
  assert.equal(textOf("USACO/misc", "milkingrig.cpp"), undefined);
});
