# Contributing

Thanks for helping. OpenDash rebuilds Geometry Dash's code from RobTop's original binaries, one version per branch,
aiming to match them 1:1.

## The rule: don't invent code

Every function, member, constant and line of logic has to come from the original binary. If the binary doesn't
show what something should be (a name, a value, a branch), don't guess: leave a `// TODO:` that says what's unknown.

The only exception is the Windows port: things the Android game never had, like keyboard and mouse input, window
resizing or modern compiler fixes. Port code goes in `proj.win32/` or `proj.win32/engine-win32.patch` when it can,
and is always marked with a `// Win32 port` comment so nobody mistakes it for RobTop's.

## What you need

- Your own copy of the game: the Android APK of the version you're working on. Its `lib/x86/libcocos2dcpp.so` is
  what everything is checked against (the x86 build keeps its symbol names, so every function is named).
- A disassembler. The scripts in `tools/` use GNU binutils (`objdump`, `readelf`, `c++filt`); [Ghidra](https://github.com/NationalSecurityAgency/ghidra)
  or [IDA](https://hex-rays.com/ida-pro/) are handy for reading bigger functions.
- Python 3 with `pyelftools`, and a MinGW `g++` for quick syntax checks.
- The Windows build setup from the [README](README.md#building-windows).

## Working on a function

1. **Read the original.** `GD_SO=path/to/libcocos2dcpp.so sh tools/dis.sh 'Class::method' | python tools/annotate.py`
   prints the function with its strings, float constants and virtual calls named.
2. **Write it to match.** Same calls in the same order, same constants, same conditions. Keep the conventions already
   in the code: the function's address in a comment above it, member offsets in comments in the header, and the
   class size above the class.
3. **Check it.** `sh tools/check.sh Classes/Foo.cpp` syntax-checks a file in seconds without a full build. Then build,
   and play the part of the game you touched.
4. **Audit it.** `tools/callcheck.py` and `tools/vcallcheck.py` flag functions that make fewer direct or virtual
   calls than the binary does, which usually means a dropped line. Many flags are false positives (inlined code,
   unrolled loops), so check each against the disassembly.

New source files need adding to every platform's project files: `python tools/addsrc.py .` from the repo root does that.

## Engine changes

RobTop changed cocos2d-x in places. Those changes are kept in `engine-robtop.patch`, which `build.ps1` applies to
the engine checkout. To change it, edit the engine, then regenerate the patch from the engine root with the Win32
patch taken out:

```
git apply --reverse projects/GD/proj.win32/engine-win32.patch
git diff HEAD -- . ":!projects/GD" ":!.gd-applied" > projects/GD/engine-robtop.patch
git apply projects/GD/proj.win32/engine-win32.patch
```

## Versions

Each version lives on its own branch (`1.7`, `1.8`, `1.93`, ...). A fix that applies to several versions should go
to each branch it affects. When climbing to a new version, `tools/verdiff.py`, `intdiff.py`, `jtdiff.py` and
`engdiff.py` diff two versions' binaries to list what was added, changed and removed.

## Don't commit

- Game assets (`Resources/` is ignored for this reason), APKs or `.so` files.
- `fmod.dll` or anything else from the PC build.

## Resources

- [GD Docs](https://boomlings.dev/): server-side and some client-side details of the game.
- [Geode docs](https://docs.geode-sdk.org/) and [Geode's bindings](https://github.com/geode-sdk/bindings): class
  layouts, member names and types from later versions, often close to the early ones.
- [Library of Geometria](https://a-zalt.github.io/gdknowledge): the game's technical quirks and changes between versions.

### Other decompilations

- [aloaf812/GD](https://github.com/aloaf812/GD) (1.7), which OpenDash started from
- [ProjectReversio](https://github.com/ProjectReversio/GeometryDash) (2.113 and lite versions)
- [WylieMaster](https://github.com/WylieMaster/GD-Decompiled) (2.113)
- [CallocGD](https://github.com/callocgd/gd-2.205-decompiled) (2.205, a fork of WylieMaster's)
- [OpenGD](https://github.com/open-gd/opengd) (2.2, on Axmol)
