import assert from "node:assert/strict";
import test from "node:test";

import { buildTree, solvedPaths } from "./catalog.js";

const file = (path, size = 500) => ({ path, size });

test("keeps source files that sit in contest folders", () => {
  const files = [file("USACO/26/contest3/P_blastdamage.cpp"), file("CCC/J/10/2010j2.py"), file("USACO/19/B1191.java")];
  assert.deepEqual(solvedPaths(files), files.map((entry) => entry.path));
});

test("drops folders that hold no contest solutions, and files at the root", () => {
  const files = [
    file("Algorithms/template.cpp"),
    file("tools/cpidx/cli.py"),
    file("Practice/triangulation.cpp"),
    file("tina.cpp"),
  ];
  assert.deepEqual(solvedPaths(files), []);
});

test("drops notes and build output inside contest folders", () => {
  const files = [
    file("COCI/COCI.md"),
    file("CCC/S/25/cmake-build-debug/build.ninja"),
    file("CCC/S/25/cmake-build-debug/CMakeFiles/probe.cpp"),
  ];
  assert.deepEqual(solvedPaths(files), []);
});

test("drops blank files, which are not solved yet", () => {
  assert.deepEqual(solvedPaths([file("CCC/S/21/s1.cpp", 0), file("CCC/S/25/25s4.cpp", 2)]), []);
});

test("drops a numbered copy only when its original is listed", () => {
  const files = [file("IOI/00/IOI00p1.cpp"), file("IOI/00/IOI00p1 2.cpp"), file("IOI/souveniers 2.cpp")];
  assert.deepEqual(solvedPaths(files), ["IOI/00/IOI00p1.cpp", "IOI/souveniers 2.cpp"]);
});

test("keeps a numbered copy when the original is blank", () => {
  const files = [file("CCC/J/23/23j5.cpp", 0), file("CCC/J/23/23j5 2.cpp")];
  assert.deepEqual(solvedPaths(files), ["CCC/J/23/23j5 2.cpp"]);
});

test("nests folders, counts everything below them, and sorts numbers by value", () => {
  const tree = buildTree(["IOI/25/b.cpp", "IOI/25/a10.cpp", "IOI/25/a2.cpp", "IOI/7/x.cpp", "IOI/top.cpp", "CCC/j1.cpp"]);
  assert.equal(tree.count, 6);
  assert.deepEqual(tree.folders.map((folder) => [folder.name, folder.count]), [["CCC", 1], ["IOI", 5]]);
  const ioi = tree.folders[1];
  assert.deepEqual(ioi.folders.map((folder) => folder.name), ["7", "25"]);
  assert.deepEqual(ioi.files, [{ name: "top.cpp", path: "IOI/top.cpp" }]);
  assert.deepEqual(ioi.folders[1].files.map((entry) => entry.name), ["a2.cpp", "a10.cpp", "b.cpp"]);
});

test("keeps folders whose names share a prefix apart", () => {
  const tree = buildTree(["CSES/DP/a.cpp", "CSES V2/Introductory/b.cpp"]);
  assert.deepEqual(tree.folders.map((folder) => [folder.name, folder.count]), [["CSES", 1], ["CSES V2", 1]]);
});

test("gives an empty tree for no paths", () => {
  assert.deepEqual(buildTree([]), { folders: [], files: [], count: 0 });
});
