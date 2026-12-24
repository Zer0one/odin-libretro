# Upstream and comparison sources

This fork, [Zer0one/odin-libretro](https://github.com/Zer0one/odin-libretro),
is a GitHub fork of WizzardSK's libretro core of Odin. Development happens on
`libretro`, the same branch name as the original. Both remotes below are
read-only, with their push URL disabled. Integrations are full merges: record
every one here.

## libretro: the original libretro core

| | |
| --- | --- |
| Repository | [WizzardSK/odin-libretro](https://github.com/WizzardSK/odin-libretro) |
| Branch | `libretro` |
| Integrated revision | `4fe651b5` (2026-12-17), where this fork starts |
| Not yet integrated | Nothing, checked 2026-12-24 |

## upstream: Odin, the standalone emulator

| | |
| --- | --- |
| Repository | [Tovarichtch/Odin](https://github.com/Tovarichtch/Odin) |
| Branch | `Odin` |
| Integrated revision | `40e9a260` (2026-12-09, "Merge pull request #73 from Tovarichtch/rollext-wrap") |
| How | Odin v0.1.2 and before through WizzardSK's core (up to `a8b7f6bf`), then the merge of `40e9a260` (2 commits, no conflicts): a texture's x repeats within its tile in Rolling Extreme |
| Not yet integrated | Nothing, checked 2026-12-24 |
