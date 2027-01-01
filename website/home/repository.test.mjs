import assert from "node:assert/strict";
import { afterEach, beforeEach, test } from "node:test";

import { listFiles } from "./repository.js";

const realFetch = globalThis.fetch;
const realWarn = console.warn;
const fresh = [{ path: "CCC/S/22/s1.cpp", size: 300 }];
let store;
let isLimited;

const answer = (body, ok = true) => ({ ok, status: ok ? 200 : 403, json: async () => body });

beforeEach(() => {
  store = new Map();
  isLimited = false;
  console.warn = () => {};
  Object.defineProperty(globalThis, "localStorage", {
    configurable: true,
    value: { getItem: (key) => store.get(key) ?? null, setItem: (key, value) => store.set(key, value) },
  });
  globalThis.fetch = async (url) => {
    if (url.includes("jsdelivr")) return answer({ files: [{ name: "/CCC/S/22/old.py", size: 9 }] });
    return answer({ tree: [{ type: "tree", path: "CCC" }, { type: "blob", ...fresh[0] }] }, !isLimited);
  };
});

afterEach(() => {
  globalThis.fetch = realFetch;
  console.warn = realWarn;
  delete globalThis.localStorage;
});

test("lists the files GitHub has now", async () => {
  assert.deepEqual(await listFiles(), { files: fresh, isCurrent: true });
});

test("falls back to the last list from GitHub before the mirror", async () => {
  await listFiles();
  isLimited = true;
  assert.deepEqual(await listFiles(), { files: fresh, isCurrent: false });
});

test("uses the mirror when nothing was saved", async () => {
  isLimited = true;
  assert.deepEqual(await listFiles(), { files: [{ path: "CCC/S/22/old.py", size: 9 }], isCurrent: false });
});

test("still lists files when the browser refuses to store them", async () => {
  Object.defineProperty(globalThis, "localStorage", {
    configurable: true,
    get() {
      throw new Error("blocked");
    },
  });
  assert.equal((await listFiles()).isCurrent, true);
  isLimited = true;
  assert.equal((await listFiles()).files[0].path, "CCC/S/22/old.py");
});
