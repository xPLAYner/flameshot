# Flameshot - our own copy

The user's own copy of Flameshot (screenshot tool, C++ with Qt), used on Windows 11 with two monitors. The original
is flameshot-org/flameshot (git remote `upstream`), ours is xPLAYner/flameshot (remote `origin`, branch `master`).
Goal: the features the user wants, installable now, without waiting on the original's team; each also offered to
them separately when the user says so.

## Rules

- **Pull requests only inside our copy**, into our `master`. Never open a pull request, issue or comment on the
  original without the user's go. `gh` points at our copy; pushing to `upstream` is disabled on purpose.
- **GitHub builds it, not the laptop**: the Packaging(Windows) workflow runs on every pull request and every push
  to `master` (about half an hour) and leaves an installer (.msi) and a portable zip as the run's artifact. The
  Linux and macOS packaging and the docs deploy are switched off in our copy.
- **Trying a change** (instead of `/preview`): fetch the pull request's Windows build into the user's Windows
  Downloads folder and tell them what to try; they install it and report back. Nothing runs on the laptop unasked.
- **Shipping** (`/finish-work` step 3): after the merge, wait for `master`'s Windows build, then make a release in
  our copy tagged `v<original version>-mine.<n>` with the .msi and the zip attached. The user installs it over the
  official one: same place, same settings and shortcuts.
- **Small, separate changes in the original's style** (it checks formatting with clang-format), each feature on its
  own branch and behind its own setting whose default keeps the original's behaviour, so each one can later go to
  the original as a pull request of its own.
- **Keeping up**: when the original releases a new version, merge it into `master` in a pull request of its own,
  rebuild, release.
- Each commit is reviewed by a fresh agent before it is pushed (bugs first). The licence is GPL-3.0 and stays.
