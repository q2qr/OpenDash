# OpenDash

![1.3](https://img.shields.io/badge/1.3-99.9%25-brightgreen)
![1.71](https://img.shields.io/badge/1.71-99.9%25-brightgreen)
![1.8](https://img.shields.io/badge/1.8-99.9%25-brightgreen)
![1.93](https://img.shields.io/badge/1.93-99.9%25-brightgreen)
![2.0](https://img.shields.io/badge/2.0-99.2%25-yellow)
![Platform](https://img.shields.io/badge/platform-Windows-blue)

![Issues](https://img.shields.io/github/issues/q2qr/OpenDash)
![Forks](https://img.shields.io/github/forks/q2qr/OpenDash)
![Stars](https://img.shields.io/github/stars/q2qr/OpenDash)

A decompilation of early **Geometry Dash** versions back into C++, built on cocos2d-x 2.2.3, with a Windows port.

Each version lives on its own branch and is reconstructed function by function from RobTop's original binaries,
aiming to match them 1:1. Nothing is invented: every function, member, constant and line of logic comes from the
original game's code. Where something can't be determined from the binary, the code says so in a `// TODO:`
rather than guessing.

> [!NOTE]
> You're on the **`2.0`** branch: Geometry Dash **2.0** (2.011). The other versions are on the `1.3`, `1.7`, `1.8`,
> `1.93` and `2.0` branches.

> [!IMPORTANT]
> OpenDash is a fan project. It is **not affiliated with or endorsed by RobTop Games**. Geometry Dash and all of its
> assets belong to RobTop Games. This repository contains **no game assets**: you need your own copy of the game to
> build and play it.

## Progress

Each version has its own branch: `1.3`, `1.7` (1.71), `1.8`, `1.93` and `2.0` (2.011). From 1.71 on, versions are
climbed one at a time: each branch starts as a copy of the previous one and is updated to match the next binary.
1.3, 1.71, 1.8 and 1.93 are playable; 2.0 is playable and being playtested.

<p align="center"><img src="docs/status/2.0.svg" alt="2.0 status: one square per game function, grouped by class" width="800"></p>

<details>
<summary>The other versions</summary>

<p align="center"><img src="docs/status/1.93.svg" alt="1.93 status" width="800"></p>
<p align="center"><img src="docs/status/1.8.svg" alt="1.8 status" width="800"></p>
<p align="center"><img src="docs/status/1.71.svg" alt="1.71 status" width="800"></p>
<p align="center"><img src="docs/status/1.3.svg" alt="1.3 status" width="800"></p>

</details>

Each square is one function of the original game, grouped by class: green is decompiled, amber is decompiled but
still has a `// TODO:` in it, grey is missing. The images are generated from the source with
`python tools/statusimg.py <version> <signature list> <branch>`.

**2.0**: robot mode, triggers and groups (move, pulse, opacity, toggle, spawn), teleport portals, user coins,
profiles, messages and friends, new editor tools

- [x] Every changed and new class decompiled
- [x] Builds and runs on the 2.011 assets
- [x] Audit against the binary: every missing direct and virtual call checked
- [ ] Playtest: editor, triggers, robot, profiles, messages, friends

**1.93**: wave mode, accounts, custom songs, FMOD audio, new editor tools

- [x] Every changed and new class decompiled
- [x] Builds and runs: main levels, saves and the new garage work
- [x] Audit against the binary: every missing direct and virtual call checked
- [x] Playtest: editor, wave, accounts, custom songs, online

## What's 1:1 and what isn't

- **Game code** (`Classes/`) is decompiled from each version's Android binary: the x86 `libcocos2dcpp.so` from 1.71
  on, the ARM `libgame.so` for 1.3.
- **Engine changes** RobTop made to cocos2d-x are decompiled into `engine-robtop.patch`, applied to the engine at build time.
- **Windows port code** is anything the Android game never had: keyboard and mouse input, window resizing, saving on
  close, modern MSVC fixes. It lives in `proj.win32/` and `proj.win32/engine-win32.patch`, and every piece of it
  is labelled `Win32 port` in the source, so it's always clear what is RobTop's and what isn't.

## Building (Windows)

### You need

- **Visual Studio 2022 or newer** with the "Desktop development with C++" workload
- **Git**
- **Your own copy of Geometry Dash 2.0**:
  - the Android 2.011 **APK** (for the game's assets)
  - **`fmod.dll`** from the 2.0 PC (Steam) build: the game uses FMOD for audio, and FMOD isn't redistributable

### 1. Get the source

OpenDash builds inside aloaf812's cocos2d-x fork. Clone the engine, then this branch into its `projects/GD` folder:

```
git clone https://github.com/aloaf812/cocos2d-x
git clone -b 2.0 https://github.com/q2qr/OpenDash cocos2d-x/projects/GD
```

### 2. Build

From `cocos2d-x/projects/GD`:

```
.\proj.win32\build.ps1 -Apk path\to\your.apk -FmodDll path\to\fmod.dll   # first build: extract assets, copy fmod.dll, build
.\proj.win32\build.ps1 -Run                                              # later builds: build and launch
```

The script applies the engine patches, extracts the assets from your APK into `Resources\` (only needed once), copies `fmod.dll` in, and builds with the newest Visual Studio installed. The game is
`proj.win32\Debug.win32\GeometryDash.exe`.

### Other platforms

Android, Linux, macOS and iOS project files are kept up to date with the source list, but only Windows is built and
tested. Other platforms use the game's original server address. To build elsewhere, apply only the RobTop engine
patch from the engine root: `git apply projects/GD/engine-robtop.patch`.

## Online features

On Windows, OpenDash never talks to RobTop's servers. Online features (level search, uploads, comments,
leaderboards, and from 2.0 profiles, messages, friends and profile comments) use a small local server in `server/`. It needs the [.NET SDK](https://dotnet.microsoft.com/download)
9 or newer:

```
dotnet run --project server
```

The local server listens on `http://127.0.0.1:7171` and keeps its data in `server/data.json`. 1.9 accounts work
too (backups go to `server/saves/`). For custom songs, put the mp3 in `server/songs/` named after its song ID (for
example `server/songs/467339.mp3`); the game then finds and downloads it by that ID.

Nothing in the game makes an account a moderator or verifies a level's user coins, so set those by hand in
`server/data.json`: `"Mod": true` on an account, `"CoinsVerified": true` on a level.

For testing, `dotnet run --project server -- --dev` adds a **TestBot** account that accepts friend requests and
answers messages (it also sends each account a request and a message once per run), and a live view of the server's
data at `http://127.0.0.1:7171/dev`.

## Saves

On Windows, saves are kept next to the game, not in `AppData`, so OpenDash never touches a real Geometry Dash install.
From 1.9 saves are stored compressed, so a 1.8 save won't load in a 1.9+ build. Keep a copy of your saves before
switching branches: each version overwrites them in its own format.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). The one hard rule: **don't invent code.** If it isn't in the binary, it
doesn't go in, and anything the Windows port needs is labelled as such.

The scripts in `tools/` (Python 3, plus `pyelftools` for the vtable ones) do the bookkeeping:

| Script | What it does |
|---|---|
| `progress.py` | Counts which of a version's functions exist in the source; lists the missing ones |
| `verdiff.py`, `intdiff.py`, `jtdiff.py`, `engdiff.py` | Diff two versions' binaries: changed functions, constants, switch tables, engine changes |
| `callcheck.py` | Flags functions whose source makes fewer calls than the binary does (dropped lines) |
| `vcallcheck.py` | The same for virtual calls, resolving vtable slots to method names |
| `crashstack.py` | Runs the game under a tiny debugger: prints the log, and a symbolized stack on a crash |
| `statusimg.py` | Draws the status images above, one square per function |
| `check.sh` | Syntax-checks source files against the engine headers with g++, without a full build |
| `dis.sh`, `annotate.py` | Disassemble one original function, with strings, floats and vtable calls named |
| `addsrc.py` | Adds new `Classes/` files to every platform's project files |

The binary-diff and audit scripts read disassembly of each APK's x86 `libcocos2dcpp.so`, which you make from your
own copy with `objdump`.

## License

The parts written for OpenDash (the tools, the local server and the Windows port) are under the MIT license; see
[LICENSE](LICENSE) for exactly what it covers. The decompiled game code is derived from Geometry Dash and isn't
covered by it.

## Credits

OpenDash started as a fork of [aloaf812's GD decompilation](https://github.com/aloaf812/GD), with thanks to its
contributors:

- [aloaf812](https://github.com/aloaf812)
- [AntiMatter](https://github.com/a-zalt)
- [System32](https://github.com/system32149)
- [ItzZyann](https://github.com/ItzZyann)
- [Staz](https://github.com/Stazzical)

Geometry Dash is made by **RobTop Games**. Go buy it.

## Original binaries

The versions here are decompiled from these files. Check yours match before building (`certutil -hashfile <file> SHA1`
on Windows):

| Version | File | SHA-1 |
|---|---|---|
| 1.3 | APK (version code 10) | `6fc0b2efd616097a24e65eb445450924b5e581ff` |
| 1.3 | `lib/armeabi/libgame.so` | `2b3362404009d8545ffa268eca24d8e54a23151d` |
| 1.71 | APK (version code 18) | `aa680e1a03db4840e8f85171f1ab8469e3fbabe5` |
| 1.71 | `lib/x86/libcocos2dcpp.so` | `05c7293d3f78d0bf70568ffa3ea26e9f1b037fde` |
| 1.8 | APK (version code 19) | `253c3e5b6676f8ab34d8410194a82bfcbdcfe01c` |
| 1.8 | `lib/x86/libcocos2dcpp.so` | `a2caaf948c791e28efbc399026510b9fa5319a56` |
| 1.93 | APK (version code 26) | `683a3d7f8f9344096d35e611a0728eef18b50475` |
| 1.93 | `lib/x86/libcocos2dcpp.so` | `da2a22d172002390427aa4cbefa36bc7a2bb9c99` |
| 1.9 PC | `fmod.dll` (FMOD 1.5.10) | `f41805674b002aebdb74ff0f89f433bb99e4cba1` |
| 2.011 | APK (version code 30) | `fe5ce48fb612d15f612fa208301502b4c6d66535` |
| 2.011 | `lib/x86/libcocos2dcpp.so` | `9e839dbbfdc5ef278ee72b0f5aa0baa57afeca3b` |
| 2.0 PC | `fmod.dll` | `db2d30b7dc0af6900c871706bfcae479e43085ce` |
