# Editorial website

This repository uses a small content-management system instead of one Markdown file per editorial.

- Cloudflare D1 stores problems, editorials, C++ solutions, immutable revisions, reviews, users, and roles.
- The Worker in `editor-gateway` exposes the same API locally and in production.
- GitHub OAuth identifies contributors. It does not grant them repository write access.
- Contributors create drafts and submit them for review.
- Editors review, request changes, and publish.
- Owners can also manage roles and export complete backups.
- GitHub Pages remains the public static frontend.

The public site uses a small set of direct routes:

- **Home** (`index.html` at the repository root, code in `website/home`) lists every solved problem by
  folder and shows its code. It reads the file list from GitHub, so pushing a solution updates it.
- **Find** is the only catalog and filters every published problem by collection and section.
- **Write** is the contributor workspace for drafts and submissions.
- **Review** is the editor and owner moderation console.

The Review console also contains a catalog manager. Editors and owners can add, rename, move,
hide/restore, and reorder collections, sections, and problems. Hiding is non-destructive: existing
editorials remain in D1 and reappear when the catalog item is restored. The owner-only people table
shows each account's last visit.

Collections are database records rather than hard-coded pages. Adding CCC, USACO, IOI, or another
source does not require another catalog or reader implementation. The legacy `browse.html` address
redirects into Find or the reader so existing links continue to work.

The original 399 Markdown/C++ pairs were imported into the consolidated
`editor-gateway/seeds/editorials.json` snapshot. It is used only to initialize a new database;
new content is created through the editor.

## Local commands

Run these commands from the repository root.

| Command                                            | Purpose                                                                   |
| -------------------------------------------------- | ------------------------------------------------------------------------- |
| `website\setup-local.cmd`                          | Install Wrangler, migrate local D1, and import the initial snapshot once. |
| `website\start-local.cmd`                          | Start the local D1 API and the static site.                               |
| `website\start-and-open.cmd`                       | Start both services and open the site.                                    |
| `website\start-local.cmd -Port 9000 -ApiPort 9001` | Use custom ports.                                                         |
| `website\check.cmd`                                | Validate the Worker, UI scripts, schema snapshot, and tests.              |
| `website\build.cmd`                                | Alias for the complete validation.                                        |
| `website\backup-editorials.cmd`                    | Export the production D1 database to `editor-gateway/backups`.            |
| `website\deploy-gateway.cmd`                       | Check, migrate, and deploy the configured Worker.                         |

The default local site is:

<http://127.0.0.1:8766/website/index.html>

Local development authentication uses the Worker's `/auth/dev` route. The ignored `.dev.vars` file
enables it locally, while the committed production values keep `DEV_MODE = "false"`.

## Editorial workflow

1. Sign in at `website/edit.html`.
2. Choose an existing problem and create an editorial.
3. Right-click an editorial, press `Shift+F10`, or use its `•••` button for management actions.
   Editorials can be renamed, duplicated, moved, submitted or withdrawn, archived or restored, and
   permanently deleted when the signed-in role permits it.
4. Save revisions. Every save is immutable in D1.
5. Submit the draft.
6. An editor reviews it in `website/manage.html`.
7. The editor can comment, request changes, approve, or publish the current revision.
8. The public reader immediately uses the published revision. Later draft edits do not replace it
   until an editor publishes again.

Owners use a direct workflow instead: **Create editorial** opens an unsaved editor, and **Save
live** creates or updates the published revision immediately. Owners do not submit their own work
for review and can directly edit any editorial.

Multiple people can publish independent editorials for the same problem. The reader displays an
author selector when more than one published editorial exists.

## Production setup

See `editor-gateway/README.md`. Production requires a D1 database, a GitHub OAuth App, Worker
secrets, and the deployed Worker URL in `site-config.js`. No Git commit is created for an editorial
save.
