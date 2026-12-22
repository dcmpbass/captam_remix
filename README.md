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

## Install with one command

This is the easy way. You need no compiler and no administrator rights.

- **System:** 64-bit Linux with glibc 2.35 or newer, and a graphics card with a
  Vulkan driver. We tried the installer up to the build in small test systems
  with Ubuntu 22.04, 24.04 and 26.04, Debian 12 and 13, Fedora, Arch and the
  packages of SteamOS 3.7 and 3.10. We have not tried it on a Steam Deck.
- **Disc:** an image of your own disc, see above.
- **Free space:** 11 GB. On one fast PC it took 6 minutes.

Download `captam_remix-linux-x86_64-….tar.gz` from the
[releases](https://github.com/dcmpbass/captam_remix/releases) into an empty folder
and open a terminal there.

```bash
tar xzf captam_remix-linux-x86_64-*.tar.gz
cd captam_remix-linux-x86_64-*/
bash install.sh "/path/to/your/disc.iso"
./local-install/launch.sh
```

`install.sh` checks your PC and the disc. Then it downloads the
[build kit](https://github.com/dcmpbass/remix-build-kit) (107 MB), checks it and
builds the game from your disc. If a system package is missing, it stops and
shows the command that installs it. If the download is cut off, run the same
command again, and it goes on.

- `--output FOLDER` chooses another new folder for the game. An existing folder
  is never changed.
- `--jobs N` sets how many files are compiled at the same time. Without it, the
  number fits your processor and memory.
- `--check-only` does everything except the build.
- The kit stays in `~/.local/share/remix-build-kit` (0.6 GB). The finished game
  does not need it. To remove it: `rm -r ~/.local/share/remix-build-kit`

## Build and install

This is the long way, without the build kit. You build the SDK and the game on
your own PC. The package has no finished SDK and no game files.

- **System:** Ubuntu 22.04 or newer on a 64-bit Intel or AMD PC, and a graphics
  card with a Vulkan driver. We built the game on Ubuntu 26.04. The
  [build guide](common/BUILD-JAMMY-v1.08.md) says what we checked on 22.04 and
  24.04.
- **Disk:** about 21 GB of free space, with a copy of your disc image.
- **Time:** on one fast PC the SDK took 17 minutes and the game 7 minutes.

**1. Unpack the release archive.** Download
`captam_remix-linux-x86_64-….tar.gz` from the
[releases](https://github.com/dcmpbass/captam_remix/releases) into an empty
folder and open a terminal there. The repository alone does not hold all the
build files.

```bash
tar xzf captam_remix-linux-x86_64-*.tar.gz
cd captam_remix-linux-x86_64-*/
```

**2. Build the SDK** with the [build guide](common/BUILD-JAMMY-v1.08.md). It
starts with the tools you have to install. Stay in the same terminal
afterwards.

**3. Add your disc image** under the name `owned.iso`. It must be a real file.
The installer refuses a symbolic link.

```bash
cp "/path/to/your/disc.iso" owned.iso
```

**4. Check the image, install the game and start it.**

```bash
bash captam_remix/installer/install_v1_18.sh --iso ./owned.iso --verify-only
bash captam_remix/installer/install_v1_18.sh --iso ./owned.iso \
  --sdk ./sdk-release-jammy-v1.07 --overrides-dir ./decomp \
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

`original` is the default and leaves the runtime's graphics settings alone.
`performance` selects 1x rendering and 4x anisotropic filtering, which is
also what the runtime uses by itself.
`quality` selects 2x rendering and 16x anisotropic filtering. The runtime’s
2x Vulkan scaling is experimental. No preset changes the frame rate.

The opt-in presets load a versioned TOML from `local-install/presets/`.
If you use a custom TOML, merge the preset’s `[gpu]` keys into it and
launch with the `original` preset and your existing `--config_file` flag.
`--print-command` shows the full command without starting the game.

## Mouse pointer

The mouse pointer hides when the mouse has not moved for two seconds. Move
the mouse or click to bring it back. To keep it visible all the time:

```bash
./local-install/launch.sh --ui.cursor_timeout=0
```

Another number changes the seconds. Give this option at every start. A
`cursor_timeout` in your own config file has no effect, because the launcher
always sets a value.

## Frame rate

The game runs at up to 60 frames per second. You do not have to switch
anything on, and v0.4.0 already worked this way. The game measures real time,
so its speed does not depend on the frame rate. We measured the same game
speed at 30, 49 and 60 frames per second.

```bash
./local-install/launch.sh --fps 30
```

`--fps 30` shows 30 pictures per second, close to the console. It only limits
the picture: the game still works at up to 60 behind it, so this does not make
the game easier to run. Without `--fps`, a limit in your own config file stays
in place. `--fps 60` removes it.

What was tested, on one Linux PC with an RTX 3090, at 1280x720 and 1x
rendering.

The exact v0.5.0 program. New pictures were counted on the screen:

- Ten minutes in the first level (minutes 4 to 13), with a defeat and a
  restart: 59.2 pictures per second on average.
- `--fps 30`, just under three minutes: 29.9 pictures per second.

The v0.4.0 program, started with the v0.5.0 launcher. New pictures were
counted on the screen:

- Ten minutes in the first level with a defeat and a restart: 59.6 pictures
  per second on average.
- `--fps 30`, about three minutes: 29.9 pictures per second.

A test build with an earlier set of decompiled functions. Frames were counted
inside the game:

- Two minutes in the first level, standing still: 60 frames per second. The
  speed of the game clock and of the physics matched a run at 30.
- The same with extra test work slowing the PC down: about 49 frames per
  second, and the game speed was still correct.
- Almost eight minutes with cutscenes, a fight, a defeat and a restart: 58 to
  60 frames per second, averaged per minute.

What was not tested:

- later levels, `--preset quality` and ultrawide at 60;
- other graphics cards and slower PCs;
- 120 Hz, 144 Hz and variable refresh screens. The game does not follow the
  screen's refresh rate and stays at 60. On 120 Hz every picture should stay
  for two refreshes. On 144 Hz motion may look slightly uneven.

## Known issues

- On the first start of a new install the game says "Profile load failed. Data
  may be corrupted. Would you like to overwrite this data?". Choose Yes. The
  message only appears when there is no save yet. Two later starts with the
  save did not show it, and Continue Game worked. Only a save from the start of
  the first level was tested.
- After you are defeated and restart from a checkpoint, the light on the
  ground turns blue. It happens at 30 and at 60 frames per second, and also
  without the decompiled code. We have not checked whether the console does
  the same. We have only seen it change the look of the scene.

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
`decomp/`. Progress and the project claim are tracked in [PROGRESS.md](https://github.com/dcmpbass/captam_remix/blob/HEAD/PROGRESS.md).
See [CONTRIBUTING](CONTRIBUTING.md) for how to build, where the decompiled C
lives, how override rounds land and how to propose taking over.

## Use of AI

Most of the decompiled C in `decomp/` was written by AI models. Most of the
rest is library code that was matched automatically. The port, the tools and
these documents were also written with AI models. Decompiled functions were
checked automatically against the original machine code before they were
accepted. Not every function has been read by a person.

## Legal and credits

The game is generated and compiled locally from the owned disc. See
[LICENSE](LICENSE) and [NOTICE](NOTICE) for permissions and credits.
See [decomp/LICENSE](decomp/LICENSE) for the override terms.
This independent project is unaffiliated with the original rights holders.
