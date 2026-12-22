# Changelog

## v0.5.0

- New: `install.sh` installs the game with one command. It downloads a ready build kit (107 MB), so you need no compiler and need not build the SDK. The long way with the build guide still works.
- Fixed a rare error when the game loads files. A finished read could be taken for an empty one, and the game then filled most of that data with unrelated memory. In play this could show up as something that looks or sounds wrong, or as a crash, during or after loading. The mistake is in the original game code.
- The fix is part of the game program. Run the installer again to get it; a new launcher alone is not enough.
- v0.4.0 crashed at start-up in 1 of 150 starts on our test PC. We found the file loading mistake while looking into that crash, but could not show that it caused it. Please keep reporting crashes.
- v0.5.0 was started 480 times on the same PC and did not crash at start-up. That is a good sign, not proof.
- Fixed a rare abort when you close the game. On our test PC it happened in 3 of 150 starts of v0.4.0. The game was already closing, and the terminal then showed a crash message. The cause is a mistake in the LLVM libunwind library that comes with this package. We replaced the library with a corrected build of the same version. With the corrected library, 240 starts on the same PC ended without this abort.
- Fixed the menus. The launcher now passes `--gpu.xenos.allow_invalid_fetch_constants=true`. v0.4.0 showed the menus on a pink background with missing letters, because its launcher did not pass it. Our tests of v0.4.0 passed it by hand, so we missed this. You can add the option yourself on v0.4.0.
- The mouse pointer now hides when the mouse has not moved for two seconds. Before, it stayed in the picture all the time. Move the mouse or click to bring it back. `launch.sh --ui.cursor_timeout=0` keeps it visible.
- The game runs at up to 60 frames per second. This is not new, v0.4.0 did the same. The README now says what was measured and what was not tested.
- Added `launch.sh --fps 30`, which shows 30 pictures per second, close to the console. The game itself still works at up to 60 behind the picture.
- Listed a known issue: the light on the ground turns blue after a restart from a checkpoint.
- Listed a known issue: the first start of a new install asks whether to overwrite damaged data. Choose Yes.
- Added a note about the use of AI to the README.
- v0.4.0 and all older versions could not be installed by following the build guide. Two files that the guide needs were not in the package. The installer refused an SDK that was built with the guide. On 22 December 2026, 42 of the 247 Ubuntu packages were also gone from the address in the download script.
- This is fixed. The two files are in the package, the installer accepts an SDK built with the guide, and the Ubuntu packages come from a fixed snapshot that keeps them. We built the SDK with the guide and installed the game with it, on one PC with Ubuntu 26.04. That gave exactly our own game program.
- Rewrote the build guide and the install section of the README. They now say which tools to install first, where every file comes from, and how much disk space and time it takes.
- Corrected references to files that are not in the package, for example in LICENSE.
- The decompiled functions are the same as in v0.4.0.

## v0.4.0

- Updated the override set to 13,854 integer and 1,089 floating-point functions (14,943 total), with new address maps and updated installer checksums.
- Added an opt-in 21:9 ultrawide mode, `launch.sh --wide 21:9`, off by default. The camera view widens while the HUD, menus and movies stay at 16:9 in the centre. Menus and the pause screen are not yet verified in ultrawide, and cinematic bars and fades may cover only the centre. 32:9 is not offered yet.
- Added the installer option `--no-wide-hooks` and the launcher option `--print-command`.
- Added CONTRIBUTING.md and a maintainers section to the README.

## v0.3.0

- Updated the override set to 13,689 integer and 1,057 floating-point functions.
- Moved the overrides to `decomp/` with address maps, license terms and updated installer checksums.
- Updated the recomp.fyi listing for the Linux release.

## v0.2.0

- Added opt-in performance and quality graphics presets to the local launcher.
- Retained the v0.1.0 override set.
