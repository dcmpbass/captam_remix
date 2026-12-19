# Captain America: Super Soldier Remix

Build a local Linux x86-64 port from your owned retail base disc. The target
is Ubuntu 22.04 Jammy (glibc 2.35) on x86-64-v2.

## Bring your own disc

Use the image SHA-256 and edition in
[SUPPORTED-DISCS](common/SUPPORTED-DISCS-v1.02.json). The installer also checks
the root XEX against the [title descriptor](captam_remix/installer/supported-disc-v1.00.json).
Use `--disc-dir DIR` for an extracted disc. Remove any title updates or
patches from the input. With `--iso`, keep the image in a directory free
of update sidecars. The installer refuses a mismatched base executable.

## Build and install

Build the full v1.06 ReXGlue development SDK using the matching
[Jammy recipe](common/BUILD-JAMMY-v1.05.md) and its corresponding-source
build materials. Use Clang 21, LLD 20.1.8, CMake, Ninja and Python 3.
Use the same sysroot and LLVM runtimes. The installer defaults to the
[Jammy title toolchain](cmake/toolchain-jammy-x86-64-v2_v1_03.cmake).
Set `CXX` to a Clang 21 executable name or path to override `clang++-21`.

```bash
bash captam_remix/installer/install_v1_12.sh --iso ./owned.iso --verify-only
bash captam_remix/installer/install_v1_12.sh --iso ./owned.iso \
  --sdk ./sdk-release-jammy-v1.06 --overrides-dir ./decomp \
  --output ./local-install
./local-install/launch.sh
```

## Settings

Place launcher options before any game options.

```bash
./local-install/launch.sh --preset original
./local-install/launch.sh --preset performance
./local-install/launch.sh --preset quality
```

`original` is the default and uses the runtime settings you already use.
`performance` selects 1x rendering and 4x anisotropic filtering.
`quality` selects 2x rendering and 16x anisotropic filtering. Both opt-in
presets enable VSync. The runtime’s 2x Vulkan scaling is experimental.
The presets leave the guest frame cap in place.

The opt-in presets load a versioned TOML from `local-install/presets/`.
If you use a custom TOML, merge the preset’s `[gpu]` keys into it and
launch with the `original` preset and your existing `--config_file` flag.
`--print-command` shows the full command without starting the game.

## Ultrawide (opt-in)

Ultrawide is off unless you ask for it. `--wide 21:9` opens a 2560x1080
window and widens the camera view (Hor+): the vertical view stays the same
and more of the scene shows on both sides.

```bash
./local-install/launch.sh --wide 21:9
./local-install/launch.sh --preset quality --wide 21:9
```

What was checked on a 2560x1080 test setup:

- Gameplay cameras widen as expected.
- The HUD, menus, subtitles and movies stay at 16:9 proportions in the
  centre of the screen. They are not moved to the screen edges.
- Menus and the pause screen have not yet been checked in ultrawide.
- Cinematic bars and full-screen fades may cover only the centred 16:9 area.
- Expect a lower frame rate than at 16:9 because more of the scene is drawn.

32:9 is not offered in this release, and `--wide 32:9` reports that.
The installer builds the hooks in by default. They stay inactive unless
`--wide` is used. Install with `--no-wide-hooks` to leave them out.

## Maintainers / contributors wanted

The native port in this repository is open for an outside developer to take
over or co-maintain. The matching decompilation continues in the background,
and its verified functions keep arriving here as new override sets in
`decomp/`. Progress and the project claim are tracked in [PROGRESS.md](PROGRESS.md) in this repository.
See [CONTRIBUTING](CONTRIBUTING.md) for how to build, where the decompiled C
lives, how override rounds land and how to propose taking over.

## Legal and credits

The game is generated and compiled locally from the owned disc. See
[LICENSE](LICENSE) and [NOTICE](NOTICE) for permissions and credits.
See [decomp/LICENSE](decomp/LICENSE) for the override terms.
This independent project is unaffiliated with the original rights holders.
