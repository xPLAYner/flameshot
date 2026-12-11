# Flameshot - our own copy

The user's own copy of Flameshot (screenshot tool, C++ with Qt), used on Windows 11 with two monitors. The original
is flameshot-org/flameshot (git remote `upstream`), ours is xPLAYner/flameshot (remote `origin`, branch `master`).
Goal: an app of our own built on the original - the features the user wants, simpler menus and settings, later its
own name and icon (a piece of work of its own: the installer's name, folder and upgrade code, the settings file's
place and the install check change with it; see Our builds). Since Dec 2026 changes are no longer shaped to be
offered to the original: its team has settled its look and settings (it turned down more settings in #4311 and went
to one monitor at a time in v14, #4498). Its new versions are still merged in, for their fixes.

## Rules

- **Pull requests only inside our copy**, into our `master`. Never open a pull request, issue or comment on the
  original without the user's go. `gh` points at our copy; pushing to `upstream` is disabled on purpose.
- **GitHub builds it, not the laptop**: the Packaging(Windows) workflow runs on pull requests, on pushes to `master`
  and `fix*` branches, and by hand (about 10 minutes), and leaves an installer (.msi) and a portable zip as the
  run's two artifacts. It skips changes to only top-level `*.md` files, LICENSE or `docs/` (and translations, on pull
  requests): such a merge leaves no `master` build to release. The Linux and macOS packaging and the docs deploy
  are switched off in our copy.
- **Trying a change** (instead of `/preview`): fetch the pull request's Windows build into the user's Windows
  Downloads folder and tell them what to try; they install it and report back. Nothing runs on the laptop unasked.
- **Shipping** (`/finish-work` step 3): after the merge, wait for `master`'s Windows build, then make a release in
  our copy tagged `v<original version>-mine.<n>` with the .msi and the zip attached, `<n>` read from that build's
  artifact names. The user installs the .msi over the official one: same place, same settings and shortcuts (the
  portable zip keeps its own settings file beside flameshot.exe).
- **Small changes in the original's style** (CI checks formatting with clang-format 11), each piece of work on its
  own branch. Build our design in new code beside the original's where reasonable, rather than rewriting theirs, so
  merging its new versions stays cheap. A new setting only where users really need a choice: simpler is the point
  (existing settings change only in the settings window's rework, with the user). Translation (.ts) files are left
  alone: the original regenerates them, and our new or reworded texts (even a changed capital letter) show in
  English in every language until translations are handled.
- **Keeping up**: when the original releases a new version, merge it into `master` in a pull request of its own,
  rebuild, release.
- Each commit is reviewed by a fresh agent before it is pushed (bugs first). The licence is GPL-3.0 and stays.

## Our builds

- **Labels.** Our builds show `<version>-mine.N` (About, `--version`, flameshot.exe's file details, download names);
  Windows' installed apps shows only `<version>.N`. Pull request builds add `-pr<number>`; every other build that is
  not a push to `master` (other branches, runs by hand, even on `master`) adds `-dev`. N is 1 + the highest n among
  the tags `v<version>-mine.<n>`, so it restarts at 1 with each new original version. The Windows workflow's "Set
  env" step works it out and passes CMake `FLAMESHOT_BUILD_SUFFIX` and `FLAMESHOT_BUILD_NUMBER`; with an empty suffix
  its labels are exactly the original's.
- **Their names**: every packaging workflow reads the version with a grep for `set.*(.*FLAMESHOT_VERSION` in the
  top-level CMakeLists.txt, so no other `set(` line there may mention `FLAMESHOT_VERSION` (the C++ define
  `FLAMESHOT_VERSION_SUFFIX`, set in src/CMakeLists.txt, is fine). `APP_VERSION` is left alone: it keys the lock
  that stops a second `flameshot gui`, and the update check's version comparisons.
- **The installer replaces the official one.** Same name, vendor, folder and upgrade code as the original's (renaming
  would move the Start-menu folder and shortcuts); the installed version's 4th field (N) is ignored by Windows'
  upgrade logic, and same-version upgrades are allowed, so ours replaces the official build of the same version.
  Ours is not signed ("unknown publisher").
- **Going back to the official build**: once our settings file has a line the original does not know (such as
  `startingTool`, written the first time that setting is changed, and kept even when set back), the official
  build's first capture opens a dialog asking to remove it (one click), and until then it reads every setting as
  its default.
- **Install check**: the workflow's last job installs the official installer of the same version on GitHub's Windows
  machine, then ours over it, and fails unless exactly one Flameshot is installed, at our version, and the settings
  file (with its shortcuts) is unchanged. If it ever finds two, match the official's install scope
  (`CPACK_WIX_INSTALL_SCOPE`), never loosen the check. If the original has no installer at the expected address
  (`Flameshot-<version>-win64.msi` in its release `v<version>`), the job passes with only a warning and checks
  nothing: after merging a new original version, look for that warning.
- **The in-app update check stays on**: its notice of a new original version is the signal to merge that version
  here (Keeping up), not to install the official one.

## Our features

What each does and the decisions that shaped it. The first three were built to be offered to the original (each
behind its own setting, default as the original's except where the entry says otherwise, with where it stands with
the original's team); later ones are our own design.

- **Starting tool** (General tab; setting `startingTool`: empty = none, `last`, or a drawing tool's type name such
  as `TYPE_ARROW`). Turned down by the original in Nov 2025 (issue #4311: one key away already, and fewer settings
  wanted).
  - The tool switches on once the area is drawn, not at capture start: a tool makes the selection ignore the mouse,
    so no area could be drawn (with "Move and resize the selection at any time" on it could, but the tool still
    waits). A fixed starting area (command line, saved last region) switches it on at once; with that setting off,
    the area can then only be redrawn once the tool is switched off (Esc, or its button).
  - At most once per capture: switching the tool off and redrawing the area does not bring it back. A tool picked
    before the area exists wins. An area under 10 px either way (a shaky click) does not count: the tool waits for
    the next area.
  - "Last used" is kept in the cache folder (`tool.txt`, beside the saved region), not in the settings file, and is
    written only while the setting is `last`; a cancelled capture counts.
  - A plain string setting on purpose: a strict check would put the whole settings file into error and drop every
    setting to its default. Unknown values, and tools that do not draw, count as none.
  - Kept after review: tools hidden in the Interface tab still qualify, as their shortcuts do; Esc first switches
    the tool off, a second closes; with copy-on-double-click, the double-click's first click draws with the tool.
    While a tool is on, the area's edges cannot be dragged (the original's behaviour), unless "Move and resize the
    selection at any time" is on.
- **Capture all monitors at once** (General tab, Windows only; setting `captureAllMonitors`). The original went to
  one monitor at a time in v14 (commit 53d4da8f, PR #4498: scaling and monitor placement fixes, as on macOS); our
  question in their #4894 had no answer yet (Dec 2026).
  - On by default in our copy, on purpose: the feature's own commits keep it off, and one last commit of its own
    flips the default, so offering the feature to the original drops just that commit. Don't "fix" it back.
  - One capture window over the bounding box of all monitors, black where no monitor is. It is created on the
    monitor under the cursor, whose scaling it keeps (on a monitor with other scaling the toolbar, handles and text
    look bigger or smaller; the picture stays exact), and stretched with SetWindowPos in native pixels before it
    shows, as Qt's coordinates of monitors with different scaling do not line up; WM_DPICHANGED is swallowed while
    it spans. Stretching only after showing made it flicker.
  - A monitor picked (the launcher's Rectangular Region, `screen --edit -n N`; the tray's "Select Screen" is gone,
    see Simpler tray menu) still captures that one; `full`, plain `screen` and the launcher's Full Screen never open
    the capture window, so they are unchanged. A single monitor, or a combined picture that cannot be made, falls
    back to the original's path. While it is on, "Capture active monitor" is greyed out, its value kept.
  - Kept after review: `screen --edit` without `-n` now covers all monitors too (it cannot be told from `gui`);
    with mixed scaling, a pin from the other monitor is sized by the starting monitor's scaling; the optional
    magnifier can be cut off near the bottom of the higher monitor in an offset layout. "Grab Color" in the side
    panel reads the wrong pixel when a monitor sits left of or above the main one, or has scaling other than 100% -
    already wrong on a second monitor in the original: a separate fix.
- **Move and resize the selection at any time** (General tab; setting `selectionAlwaysAdjustable`), Lightshot's
  way: the user came from it and, with the Starting tool, almost always has a tool on, while the original makes the
  selection ignore the mouse whenever a drawing tool is on. Not asked of the original.
  - On by default in our copy, as "Capture all monitors at once": the feature's commit keeps it off, one last commit
    of its own flips the default. Off, everything is exactly the original's.
  - Only the 8 dots resize the area; the rest of the outline (the band where the original resizes a side) moves it,
    with or without a tool. Inside, a drawing tool draws; with no tool, as the original (pick or move a drawn object,
    else move the area); the Move tool as before. Outside, a drag starts a new area from the press point once the
    mouse has moved more than 3 px, and a plain click keeps the area (the original removes it when no tool is on).
    With no area yet, a drag draws one even with a tool on. Arrow keys as before. A quick click then drag (the
    second press comes as a double click) works like any drag.
  - Who takes a drag is decided at the press and holds for the whole drag (the selection's event filter sees the
    press before the capture window does): a stroke started inside may run past the edge (the part outside is left
    out of the picture), but none can start outside or on the outline's inner half (about 10 px inside the edge).
    So a drawing outside the area, or under that band, can no longer be picked by a click there (the original
    allows it): the side panel's list or Ctrl+Z still reach it, and outside the area a right-click too.
  - Drawings stay where they are when the area moves, resizes or is replaced (outside it they show dimmed and are
    left out; Ctrl+Z removes them), and the tool stays on. A press on the dots, the outline or outside first commits
    an open text box. Cursor: open hand on the outline, closed while moving, resize arrows on the dots, the tool's
    crosshair inside; the tool's size preview shows only where a press would draw.
  - Turned down with the user: Shift+drag or middle-button drag to move (the outline instead); clearing the drawings
    when a new area starts; removing the area on a click outside (a shaky click must never lose it). An area under
    about 40 px has no outline left between the dots: a drag inside with no tool, or the Move tool, moves it, and
    under about 20 px, where the dots cover it all, only the arrow keys do.
  - Next, a pull request of its own: a "Clear all" that removes every drawing at once (undoable); Flameshot has only
    undo and deleting one object at a time.
- **Simpler tray menu** (Dec 2026; no setting). The first step of the menus' rework, one pull request each: the tray
  menu, then the settings window, then the capture's side panel. Right-click: Take screenshot (on Windows the capture
  shortcut shown beside it as text only - the key is QHotkey's global hotkey - with the Windows key named first, as
  in Win+Shift+X; Linux has no such setting), Screenshots folder, Settings, then Update available: <version> (only
  while the automatic check is on, once a newer version is found; opens the original's release page) and Quit. Left
  click still captures.
  - About moved to the Settings window's last tab (the About window's content reused: given a parent, InfoWindow is a
    plain widget), with a Check for updates button that checks now whether or not the automatic check is on, opens a
    newer version's release page and shows the answer under the button, not as a tray balloon. It needs the daemon,
    so a window opened by `flameshot config` has no button. The standalone About window (`Flameshot::info`) is kept
    for merges, with no caller left. The window is titled "Settings"; choosing Settings again brings an open one to
    the front.
  - Dropped from the tray menu (the user's choice, no replacement added): Open Launcher and Select Screen. The
    launcher stays (`flameshot launcher`), as do delay, full screen and one monitor on the command line (`gui -d`,
    `full`, `screen --edit -n N`); the settings window's rework may bring them back if users miss them.
  - Update available and Quit share the last group: the separator above them stays when the item is hidden.
