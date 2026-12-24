# Rules for coding agents

These apply to any AI agent working in this repository (Claude Code reads them through `CLAUDE.md`).

## Shared Framework

Use `../libretro-core-framework/FRAMEWORK.md` (the developer's local checkout) as the shared reference for behaviour, options, input, saves, logging and delivery common to all the cores. When this file and the Framework differ, this file wins. Report a missing or conflicting shared rule to the developer instead of adding it here.

## What this repository is

- The libretro core of Odin (SEGA Hikaru and Gaelco), a GitHub fork of `WizzardSK/odin-libretro`, which is the reference core for default behaviour.
- `README.md` documents the core. `README`, `INSTALL`, `OPTIONS` and `TODO` are Odin's own: do not turn them into the core's documentation.

## Remotes and branches

- `origin` is `Zer0one/odin-libretro`. Work directly on `libretro`, the original's main branch, without feature branches.
- `libretro` (the remote) is `WizzardSK/odin-libretro`, `upstream` is the standalone, `Tovarichtch/Odin`. Both are read-only, with their push URL disabled.
- Integrate only through full merges, never cherry-picked commits, and record the integrated revision.
- A branch and a remote are both called `libretro`: write `refs/heads/libretro` or `refs/remotes/libretro/...` where it matters.

## Decisions already taken

- Core options are grouped in System, Video, Audio and Input. Grouping never changes a key or a value.
- Options that do not apply to the loaded game stay hidden.
- Options that need a restart carry the suffix `(Restart)`.
- The shader cache is kept in `saves/odin/cache`. NVRAM stays as files in `saves/odin/<game>`.
- A fatal error stops the game, not the frontend: go through `stop_fatal`/`stop_here` (`src/odin/common/stop_message.hpp`), never `std::abort()` or `exit()` directly.
- The adapter is in `src/odin/libretro/`. Keep changes to the rest of Odin minimal; the desktop program must keep building.

## Working rules

- Check the branch, `git status`, the remotes and the submodules before starting. Preserve uncommitted changes that are not yours.
- Commit and push only with the developer's explicit authorization for the current work. Small commits, one kind of change each, imperative messages in English.
- Do not rewrite published history: no force-push, rebase, or amending published commits.
- Do not start, re-run or cancel GitHub Actions runs without the developer's explicit approval. A push to `libretro` starts the build workflow, and a change to `libretro_core_options.h` the Crowdin upload: put `[skip ci]` in the head commit unless a run was approved.
- Code, comments, documentation and commit messages are in English. `README.md` is updated in the same commit as the change it describes.
- Never commit ROMs, BIOS files, saves, logs, credentials, host names or generated binaries.
- State exactly what was verified: compiled, loaded in RetroArch, in game (and how far). A build proves nothing about audio, input or gameplay. Tests use fixtures and separate RetroArch settings, never the real libraries.
- The reference core defines the default behaviour. Propose a deviation to the developer before writing code.
- Only the developer decides changes to `AGENTS.md` and `CLAUDE.md`. An agent proposes them.
