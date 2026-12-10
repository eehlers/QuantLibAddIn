# Build QuantLibXL from a git clone using cmake

This document explains how to build the QuantLibXL Excel add-in (the `.xll`
file) from a **git clone**, using the **cmake** build. It is the cmake
counterpart of [build_vs.md](build_vs.md) (the hand-maintained Visual Studio
solution build, which also builds the whole stack); both use the same source
files and produce the same XLL.

There are two ways to build QuantLibXL with cmake. This document covers both:

| Approach | Where you configure | What it builds | See |
|---|---|---|---|
| **A - The whole stack from the repository root** (recommended) | the repository root (root `CMakeLists.txt` / `CMakePresets.json`) | QuantLib, ObjectHandler, QuantLibAddin and QuantLibXL together, in a single configure and build | [Part A](#part-a---build-the-whole-stack-from-the-repository-root) |
| **B - QuantLibXL on its own (standalone)** | the `QuantLibXL` subproject directory | only the QuantLibXL XLL, against **prebuilt** QuantLib, ObjectHandler and QuantLibAddin build trees | [Part B](#part-b---build-quantlibxl-on-its-own-standalone) |

- **Part A** is the simplest path if your goal is the QuantLibXL XLL: one clone,
  one configure, one build, no wiring between subprojects. It also runs on
  Linux / WSL (where it builds everything except the Windows-only XLL).
- **Part B** builds the prerequisites first, then QuantLibXL against them. Use
  it when you want to build or test just the QuantLibXL Excel layer. The other
  subprojects have equivalent standalone HOWTOs:
  [ObjectHandler](../../ObjectHandler/md/build_cmake.md),
  [QuantLibAddin](../../QuantLibAddin/md/build_cmake.md).

> **The two builds are independent.** The root build compiles every project from
> source into a single build tree at the repository root (`build\<preset>\`); it
> does **not** reuse - and is not affected by - the `build\<preset>\` directories
> that the per-subproject (standalone) builds create inside each subproject
> folder. The two live in separate directories and never share object or library
> files. Pick one path; you do not need both.

Both approaches share the same Basic / Full choice (section A.2), the same Boost
and Python prerequisites (sections A.3.2 and A.3.3), the same
`CMakeUserPresets.json` template (section A.5) and the same steps for loading
the add-in into Excel (Part C).

For other options:

- To download a compiled QuantLibXL XLL, see
  <https://www.quantlib.org/quantlibxl/installation.html>.
- To compile various flavors of QuantLibAddin (including the QuantLibXL XLL) from
  an official release of source code (zip files / tarballs), see
  <https://www.quantlib.org/quantlibaddin/tutorials.html>.

---

# Part A - Build the whole stack from the repository root

This part explains how to build the entire QuantLibAddin stack - QuantLib,
ObjectHandler, QuantLibAddin and the QuantLibXL Excel add-in - in a **single**
configure and build from the repository root, using the root `CMakeLists.txt`,
`CMakePresets.json` and your `CMakeUserPresets.json`.

---

## A.1 What gets built

The root build compiles the whole dependency chain
(`gensrc <- ObjectHandler <- QuantLibAddin <- QuantLibXL`, with QuantLib
supplying the analytics) in one pass. The headline output is the **QuantLibXL
Excel add-in**, a Windows DLL with an `.xll` extension; the build also produces
the intermediate libraries and the C++ demo client along the way:

| Target | Kind | Description |
|---|---|---|
| `QuantLib` (`ql_library`) | static library | the QuantLib analytics library |
| `xlsdk`, `ohlib`, `ohxllib` | static libraries | the ObjectHandler layers (`ohxllib` / `xlsdk` are Windows/Excel only) |
| `QuantLibObjects`, `AddinCpp` | static libraries | the QuantLibAddin wrapper and C++ add-in layers |
| `QLADemo` | executable | the QuantLibAddin C++ demo client |
| `QuantLibXL` | shared library (`.xll`) | the QuantLibXL Excel add-in |

The XLL is **Windows-only**. Building the `QuantLibXL` target builds everything
it depends on - QuantLib, the ObjectHandler static libraries and the
QuantLibAddin wrapper - in dependency order, so it is the simplest single target
to build (section A.7).

### A.1.1 Platform support - Windows and Linux

The root cmake build runs on **Windows** and **Linux** (including **WSL**, which
is a Linux environment). The two platforms differ only in what the top layer
produces:

- **Windows** builds the whole chain including the **QuantLibXL** Excel add-in
  (the `.xll`) and the `QLADemo` C++ demo client.
- **Linux** builds QuantLib, the portable ObjectHandler / QuantLibAddin layers
  and the `QLADemo` C++ demo client. The Excel-only targets (`QuantLibXL`,
  `ohxllib`, `xlsdk`) are skipped because the XLL is Windows-only.

The sections below are written around the Windows presets; the **Linux/WSL**
specifics are called out inline - Boost in sections A.3.2 and A.5.1, the
`linux-gcc` preset in sections A.6.1 and A.7.1, and the output in section A.8.

---

## A.2 Choose a build - Basic or Full

Both builds produce the same artifacts; they differ only in whether the
auto-generated source code is regenerated. The choice is a single cmake cache
variable, `RUN_GENSRC`, set at configure time. (This applies to the standalone
build in Part B as well - see section B.2 for its differences.)

| Build | Configure with | Description |
|---|---|---|
| Basic | (default - `RUN_GENSRC` is `OFF`) | Compiles the auto-generated source files without regenerating them. Requires that they already exist - they are present in the source-code archive and after a previous Full build, but **not** in a fresh git clone. Does **not** require Python. Use this for normal compilation. |
| Full  | `-DRUN_GENSRC=ON` | Runs gensrc first to (re)generate all auto-generated source files, then compiles. Requires Python 3. Use this on a fresh clone, or after you have changed the gensrc metadata (the XML files under `ObjectHandler\gensrc\metadata` or `QuantLibAddin\gensrc\metadata`). |

On a **fresh clone the first build must be a Full build** (`-DRUN_GENSRC=ON`)
because many sources are autogenerated and are not committed to the repository,
so on a pristine clone they do not exist yet. Otherwise cmake fails at configure
time with `Cannot find source file` for one of them (see section A.10).

The advantage of the root build is that a **single** `-DRUN_GENSRC=ON` configure
generates **all** the autogenerated sources for the whole stack at once - the
ObjectHandler Excel sources, the QuantLibAddin `qlo` / `Addins\Cpp` sources, and
the QuantLibXL `qlxl` sources - so you do not run gensrc per subproject. After
one Full build the generated files exist, and subsequent Basic builds compile
them without needing Python.

---

## A.3 Prerequisites

### A.3.1 CMake and a C++ compiler

- **CMake 3.25 or later.** The presets (`CMakePresets.json`) use preset schema
  version 6, which requires CMake 3.25 (the `cmake_minimum_required` in
  `CMakeLists.txt` is lower, but the presets cannot be used with an older
  CMake). CMake ships with the **"C++ CMake tools for Windows"** component of
  the Visual Studio **"Desktop development with C++"** workload, so if you
  installed that workload you already have it. The bundled `cmake` is on the
  `PATH` only in a **Developer PowerShell / Developer Command Prompt for VS**;
  in a plain shell, add
  `<VS install dir>\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin` to
  the `PATH` or invoke `cmake.exe` by its full path. Check with
  `cmake --version`.
- **Visual Studio 2026 or 2022** with the **"Desktop development with C++"**
  workload. Both **x64** and **Win32** (32-bit) are supported.
- **Linux (including WSL):** a C++20 compiler - **gcc/g++** (tested with gcc 11)
  - and CMake 3.25 or later. The `linux-gcc` preset uses the **Unix Makefiles**
  generator. WSL is a Linux environment, so the Windows presets above do not
  apply to it; use `linux-gcc` instead (section A.6.1).

The platform toolset is selected automatically by the generator named in the
preset you choose (section A.6); no manual toolset configuration is required:

| Visual Studio | Generator (from the preset) | Platform toolset |
|---|---|---|
| VS 2022 (v17) | `Visual Studio 17 2022` | v143 |
| VS 2026 (v18) | `Visual Studio 18 2026` | v145 |

On Linux there is no MSVC toolset tag: the generator is `Unix Makefiles` and the
compiler is gcc.

### A.3.2 Boost

Every project in the stack depends on Boost. You need the **compiled** Boost
libraries, not just the headers (the build links the Boost `filesystem`,
`serialization`, `timer` and `thread` components). Building Boost is outside the scope of this
document; these instructions assume you already have a Boost build available.

The build requires **Boost 1.75 or later**. It was tested using **Boost 1.83**.

For purposes of this HOWTO, it is assumed that you have installed Boost to:

```
C:\repos\boost_1_83_0
```

with headers under `C:\repos\boost_1_83_0` (i.e. the folder that contains the
`boost\` sub-directory) and the compiled libraries under
`C:\repos\boost_1_83_0\stage\lib`. Modify that path as necessary for your own
environment.

Tip: Boost releases older than your Visual Studio may not recognise it.  For
example, Boost 1.83's `bootstrap.bat` fails under VS 2026 ("Unknown toolset:
vcunk"); from a VS 2026 x64 Native Tools prompt run `bootstrap.bat vc143`, then
`b2 toolset=msvc address-model=64 link=static runtime-link=static
threading=multi variant=release --with-filesystem --with-serialization
--with-timer --with-thread stage`.  The resulting `*-vc143-*` libraries link
fine with v145 code.

The root cmake build has a **single** Boost configuration point: you supply the
include and library directories once, in `CMakeUserPresets.json` (section A.5),
and cmake applies them to every project in the build (QuantLib included).

**On Linux** the shared `linux-gcc` preset instead expects Boost to be found
automatically by `find_package` - typically the distribution packages
(`libboost-filesystem-dev`, `libboost-serialization-dev`, `libboost-timer-dev`,
`libboost-thread-dev`) or a vcpkg / conan
install. If you point at a hand-built Boost (for example under WSL, where you
may have compiled only the required components from source), supply the
same `BOOST_*` variables in a Linux user preset (section A.5.1).

### A.3.3 Python 3 (Full build only)

The **Full** build (`-DRUN_GENSRC=ON`) runs gensrc, which is a Python 3 script.
Install Python 3 and make sure `python` is on the `PATH` (i.e. `python
--version` works from a command prompt). See <https://www.python.org/>. When
`RUN_GENSRC` is on, cmake locates the interpreter itself via `find_package`.

The **Basic** build does not use Python or gensrc, so you can skip this section
for a Basic build.

---

## A.4 Acquire the source code

The build refers to the prerequisite projects using **relative paths**, so the
directory layout matters. After cloning you must end up with this layout (the
outer `QuantLibAddin` folder is the repository root - you may name it anything
you like; it is where the root `CMakeLists.txt` and `CMakePresets.json` live):

```
QuantLibAddin\         (the repository root - the outer folder)
  gensrc\
  ObjectHandler\
  ore\                 (submodule - see below)
    QuantLib\          (nested submodule; supplies ql_library)
    QuantExt\          (supplies the QuantExt library)
  QuantLibAddin\
  QuantLibXL\
```

QuantLib is **no longer cloned standalone** into a top-level `QuantLib\`
folder. It is supplied as a nested submodule of ORE (the OpenSourceRisk
fork of QuantLib) at `ore\QuantLib`, and QuantExt is supplied by the same
ORE submodule at `ore\QuantExt`. The root `CMakeLists.txt` adds QuantLib
via `add_subdirectory(ore/QuantLib ...)` and pulls QuantExt in through the
shim `QuantLibAddin/cmake/quantext.cmake`.

### A.4.1 Clone the main repository

`gensrc`, `ObjectHandler`, `QuantLibAddin` and `QuantLibXL` are all contained in
this single repository. Clone it:

```
git clone --recurse-submodules <repo-host>/<owner>/QuantLibAddIn.git
```

This creates the `QuantLibAddin` folder containing the four sub-projects above,
and `--recurse-submodules` also fetches the ORE submodule (with its nested
QuantLib and QuantExt). If you omit that flag, fetch the submodules separately
as described in section A.4.2.

### A.4.2 Fetch the ORE submodule (QuantLib + QuantExt)

QuantLib and QuantExt are supplied together by the **ORE** submodule at
`ore\`. ORE carries QuantLib as its own nested submodule (via a relative URL,
so it resolves to the OpenSourceRisk fork automatically), so a single
**recursive** submodule update brings in the whole dependency chain.

If you cloned the main repository with `--recurse-submodules`, `ore\`,
`ore\QuantLib\` and `ore\QuantExt\` are already populated and you can skip
this step. Otherwise, initialise the submodules recursively from the
repository root:

```
cd QuantLibAddin
git submodule update --init --recursive
```

This populates `ore\` and, nested inside it, `ore\QuantLib\` and
`ore\QuantExt\`. The root `CMakeLists.txt` consumes them by relative path
(`add_subdirectory(ore/QuantLib ...)` for QuantLib and
`include(QuantLibAddin/cmake/quantext.cmake)` for QuantExt), so no manual
renaming is required.

After this step the layout in section A.4 should be in place.

---

## A.5 Configure Boost (required)

Boost paths are **not** baked into the shared `CMakePresets.json`. Instead each
user supplies them in a `CMakeUserPresets.json` file in the repository root
(next to `CMakePresets.json`). That file is listed in `.gitignore` and is never
committed, so your local paths stay out of the repository.

`CMakePresets.json` defines hidden **base** presets (compiler, architecture and
runtime selection); your `CMakeUserPresets.json` defines the presets you
actually use, each **inheriting** a base preset and adding your Boost paths.
Create it by copying the template below and adjusting the two Boost paths. (The
standalone QuantLibXL build in Part B defines the same base presets and uses the
same template - see section B.6.1.)

```json
{
    "version": 6,
    "configurePresets": [
        {
            "name": "windows-vs2026-x64-static",
            "displayName": "VS 2026 x64 - static CRT",
            "inherits": "windows-vs2026-x64-static-base",
            "cacheVariables": {
                "BOOST_INCLUDEDIR": "C:/repos/boost_1_83_0",
                "BOOST_LIBRARYDIR": "C:/repos/boost_1_83_0/stage/lib"
            }
        },
        {
            "name": "windows-vs2026-x64-dynamic",
            "displayName": "VS 2026 x64 - dynamic CRT",
            "inherits": "windows-vs2026-x64-dynamic-base",
            "cacheVariables": {
                "BOOST_INCLUDEDIR": "C:/repos/boost_1_83_0",
                "BOOST_LIBRARYDIR": "C:/repos/boost_1_83_0/stage/lib"
            }
        },
        {
            "name": "windows-vs2026-Win32-static",
            "displayName": "VS 2026 Win32 - static CRT",
            "inherits": "windows-vs2026-Win32-static-base",
            "cacheVariables": {
                "BOOST_INCLUDEDIR": "C:/repos/boost_1_83_0",
                "BOOST_LIBRARYDIR": "C:/repos/boost_1_83_0/stage32/lib"
            }
        },
        {
            "name": "windows-vs2022-x64-static",
            "displayName": "VS 2022 x64 - static CRT",
            "inherits": "windows-vs2022-x64-static-base",
            "cacheVariables": {
                "BOOST_INCLUDEDIR": "C:/repos/boost_1_83_0",
                "BOOST_LIBRARYDIR": "C:/repos/boost_1_83_0/stage/lib"
            }
        },
        {
            "name": "windows-vs2022-x64-dynamic",
            "displayName": "VS 2022 x64 - dynamic CRT",
            "inherits": "windows-vs2022-x64-dynamic-base",
            "cacheVariables": {
                "BOOST_INCLUDEDIR": "C:/repos/boost_1_83_0",
                "BOOST_LIBRARYDIR": "C:/repos/boost_1_83_0/stage/lib"
            }
        }
    ],
    "buildPresets": [
        { "name": "windows-vs2026-x64-static-release",  "configurePreset": "windows-vs2026-x64-static",  "configuration": "Release" },
        { "name": "windows-vs2026-x64-static-debug",    "configurePreset": "windows-vs2026-x64-static",  "configuration": "Debug"   },
        { "name": "windows-vs2026-x64-dynamic-release", "configurePreset": "windows-vs2026-x64-dynamic", "configuration": "Release" },
        { "name": "windows-vs2026-x64-dynamic-debug",   "configurePreset": "windows-vs2026-x64-dynamic", "configuration": "Debug"   },
        { "name": "windows-vs2026-Win32-static-release","configurePreset": "windows-vs2026-Win32-static","configuration": "Release" },
        { "name": "windows-vs2026-Win32-static-debug",  "configurePreset": "windows-vs2026-Win32-static","configuration": "Debug"   },
        { "name": "windows-vs2022-x64-static-release",  "configurePreset": "windows-vs2022-x64-static",  "configuration": "Release" },
        { "name": "windows-vs2022-x64-static-debug",    "configurePreset": "windows-vs2022-x64-static",  "configuration": "Debug"   },
        { "name": "windows-vs2022-x64-dynamic-release", "configurePreset": "windows-vs2022-x64-dynamic", "configuration": "Release" },
        { "name": "windows-vs2022-x64-dynamic-debug",   "configurePreset": "windows-vs2022-x64-dynamic", "configuration": "Debug"   }
    ]
}
```

Notes:

- `BOOST_INCLUDEDIR` is the directory that **contains** the `boost\` header
  sub-folder (so that `#include <boost/config.hpp>` resolves).
- `BOOST_LIBRARYDIR` is the directory that contains the compiled `.lib` files.
  Boost auto-linking is disabled in this build, so cmake selects the correct
  libraries (`filesystem`, `serialization`, `timer` and `thread`) from that directory; you do not
  list individual libraries.
- Paths in JSON use **forward slashes** (or escaped `\\`). The `static` presets
  request the static-runtime Boost libraries (`/MT`) and the `dynamic` presets
  the dynamic-runtime ones (`/MD`); this **must** match the runtime of the Boost
  libraries you point at (see the `LNK2038` note in section A.10).
- The `Win32` preset needs **32-bit** Boost libraries (e.g.
  `libboost_*-vc143-mt-s-x32-1_83.lib`); point its `BOOST_LIBRARYDIR` at them.
  A 32-bit XLL can only be loaded by a 32-bit Excel.
- You only need the presets you intend to use - delete the others from your
  `CMakeUserPresets.json` if you build with just one compiler.

If Boost is installed somewhere cmake can find automatically (for example via a
`BOOST_ROOT` environment variable or vcpkg), `CMakeUserPresets.json` can be
omitted entirely and the shared presets will work as-is.

### A.5.1 Linux / WSL preset (optional)

The shared `CMakePresets.json` already defines a ready-to-use **`linux-gcc`**
configure preset (Unix Makefiles + gcc + C++20) that finds Boost via
`find_package`. On a distro where Boost is installed system-wide you need
nothing more - skip to section A.6.1 and use `--preset linux-gcc`.

If your Boost is not on the default search path (the usual case under **WSL**
with a hand-built Boost), add a Linux preset to `CMakeUserPresets.json` that
**inherits** `linux-gcc` and supplies the paths, exactly as the Windows presets
inherit their bases:

```json
{
    "name": "linux-gcc-wsl",
    "displayName": "Linux GCC (WSL, local Boost)",
    "inherits": "linux-gcc",
    "cacheVariables": {
        "BOOST_ROOT": "/home/you/boost_1_83_0",
        "BOOST_INCLUDEDIR": "/home/you/boost_1_83_0",
        "BOOST_LIBRARYDIR": "/home/you/boostlibs/lib",
        "Boost_NO_SYSTEM_PATHS": true,
        "Boost_USE_STATIC_LIBS": true
    }
}
```

and a matching **build** preset in the same file:

```json
{ "name": "linux-gcc-wsl", "configurePreset": "linux-gcc-wsl" }
```

(`Unix Makefiles` is single-config, so the Linux build preset takes **no**
`configuration` field - unlike the Windows build presets above. The build type
is fixed at configure time by `CMAKE_BUILD_TYPE`, which the `linux-gcc` base
preset sets to `Release`.)

---

## A.6 Configure

Open a **Developer PowerShell / Command Prompt** (or any shell where `cmake` is
on the `PATH`), change to the **repository root** - the outer `QuantLibAddin`
folder that contains `CMakePresets.json` - and run cmake with the preset you
want. Unlike a standalone subproject build (Part B), the root build needs **no**
`CMAKE_PREFIX_PATH`: every project is part of the same configure, so there are no
prebuilt prerequisites to locate. The preset's `binaryDir` puts the build under
`build\<preset>\` automatically.

On a **fresh clone**, or whenever you want to (re)generate the autogenerated
sources, add `-DRUN_GENSRC=ON` to configure a **Full** build, which runs gensrc
for the whole stack first (this requires Python 3 - see section A.3.3):

```powershell
# VS 2026, static CRT  (recommended for distribution)
cmake --preset windows-vs2026-x64-static -DRUN_GENSRC=ON

# VS 2026, dynamic CRT
cmake --preset windows-vs2026-x64-dynamic -DRUN_GENSRC=ON

# VS 2022, static CRT
cmake --preset windows-vs2022-x64-static -DRUN_GENSRC=ON

# VS 2022, dynamic CRT
cmake --preset windows-vs2022-x64-dynamic -DRUN_GENSRC=ON

# VS 2026, Win32 (32-bit), static CRT
cmake --preset windows-vs2026-Win32-static -DRUN_GENSRC=ON
```

gensrc runs once, during this configure step, and writes the generated sources
into the source tree.

Once the autogenerated sources exist, drop `-DRUN_GENSRC=ON` to configure a
**Basic** build (section A.2) - the default - which skips gensrc:

```powershell
cmake --preset windows-vs2026-x64-static
```

After a successful configure you can build (section A.7); unless you change the
gensrc metadata, you only need a Full configure once.

> **Expected configure messages.** On Windows the configure output normally
> includes `Could not find Eigen3. Building without Eigen3.` (from QuantExt,
> which does not need Eigen3 for this build) and several `CMake Warning (dev)
> ... Policy CMP0167 is not set: The FindBoost module is removed` warnings.
> Both are harmless and can be ignored; the configure has succeeded if it ends
> with `Build files have been written to: ...`.

### A.6.1 Configure on Linux / WSL

Use the `linux-gcc` preset (or your `linux-gcc`-derived user preset from section
A.5.1). `RUN_GENSRC` behaves exactly the same way as on Windows:

```bash
# system Boost
cmake --preset linux-gcc -DRUN_GENSRC=ON

# hand-built Boost (the WSL user preset from section A.5.1)
cmake --preset linux-gcc-wsl -DRUN_GENSRC=ON
```

The Windows presets carry a `condition` that enables them only when
`hostSystemName == Windows`, so under WSL they are reported as **disabled**
(see section A.10) - they use a Visual Studio generator that does not exist on
Linux. Use `linux-gcc` instead.

---

## A.7 Build

The Visual Studio generator is multi-config, so the **same** build directory
produces either Release or Debug. The simplest way to build is with a **build
preset**, which selects the configuration for you and writes to the configure
preset's `build\<preset>\` directory:

```powershell
# Release  (build preset names end in -release / -debug)
cmake --build --preset windows-vs2026-x64-static-release --target QuantLibXL

# Debug
cmake --build --preset windows-vs2026-x64-static-debug --target QuantLibXL
```

Equivalently, point `cmake --build` at the preset's build directory and choose
the configuration with `--config`:

```powershell
# Release static  ->  QuantLibXL-v145-x64-mt-s-1_42_1.xll
cmake --build build\windows-vs2026-x64-static --config Release --target QuantLibXL

# Debug static    ->  QuantLibXL-v145-x64-mt-sgd-1_42_1.xll
cmake --build build\windows-vs2026-x64-static --config Debug   --target QuantLibXL
```

The `--target QuantLibXL` argument builds the XLL and everything it depends on
(QuantLib, the ObjectHandler static libraries and the QuantLibAddin libraries)
in dependency order. Omit `--target` to build the default target set, which also
includes the `QLADemo` C++ demo client.

For the VS 2022 presets the toolset tag in the output name is `v143` instead of
`v145`; for the dynamic presets the runtime tag is `-mt` / `-mt-gd` instead of
`-mt-s` / `-mt-sgd` (see section A.8).

### A.7.1 Build on Linux / WSL

The `linux-gcc` generator (Unix Makefiles) is single-config, so the
configuration is fixed at configure time (`Release` by default). Build with the
build preset:

```bash
cmake --build --preset linux-gcc --target QLADemo
```

**Limit parallelism on memory-constrained machines.** QuantLib's template-heavy
translation units each need a lot of RAM; a bare `-j` (unlimited jobs) can
exhaust memory - common under WSL, whose VM has a capped RAM / swap budget - and
the Linux OOM killer then terminates the compiler with
`g++: fatal error: Killed signal terminated program cc1plus`. Pass an explicit,
modest job count instead (roughly one job per ~2 GB of RAM):

```bash
cmake --build --preset linux-gcc --target QLADemo -j 2
```

See section A.10 for the OOM symptom and `.wslconfig` tuning.

---

## A.8 Output

On success the add-in is written to `build\<preset>\xll\`. This is **separate**
from the Visual Studio build's output (`QuantLibXL\xll\`), so the two builds do
not overwrite each other. The file name encodes the platform toolset, the
platform, the runtime variant and the version:

| Preset | Config | Output file (under `build\<preset>\xll\`) |
|---|---|---|
| `windows-vs2026-x64-static`  | Release | `QuantLibXL-v145-x64-mt-s-1_42_1.xll` |
| `windows-vs2026-x64-static`  | Debug   | `QuantLibXL-v145-x64-mt-sgd-1_42_1.xll` |
| `windows-vs2026-x64-dynamic` | Release | `QuantLibXL-v145-x64-mt-1_42_1.xll` |
| `windows-vs2026-x64-dynamic` | Debug   | `QuantLibXL-v145-x64-mt-gd-1_42_1.xll` |
| `windows-vs2022-x64-static`  | Release | `QuantLibXL-v143-x64-mt-s-1_42_1.xll` |
| `windows-vs2022-x64-static`  | Debug   | `QuantLibXL-v143-x64-mt-sgd-1_42_1.xll` |
| `windows-vs2022-x64-dynamic` | Release | `QuantLibXL-v143-x64-mt-1_42_1.xll` |
| `windows-vs2022-x64-dynamic` | Debug   | `QuantLibXL-v143-x64-mt-gd-1_42_1.xll` |
| `windows-vs2026-Win32-static` | Release | `QuantLibXL-v145-mt-s-1_42_1.xll` |
| `windows-vs2026-Win32-static` | Debug   | `QuantLibXL-v145-mt-sgd-1_42_1.xll` |

Win32 builds omit the `-x64` platform tag. A 32-bit XLL can only be loaded by a
32-bit Excel.

The C++ demo client `QLADemo` (built when you omit `--target`) is written
alongside, under `build\<preset>\cpp\`, with the same toolset/runtime tags.

The static-runtime (`-mt-s` / `-mt-sgd`) XLL is self-contained and does not
require the Visual C++ runtime to be installed on the target machine, which is
usually what you want for distribution.

**On Linux** there is no XLL. The build produces the `QLADemo` C++ demo client
under `build/<preset>/cpp/`. With gcc there is no MSVC toolset tag, so the name
has no `v143` / `v145` segment - for example `QLADemo-x64-mt-1_42_1` (an ELF
executable, with no file extension).

---

## A.9 Build the documentation (optional)

Each project (gensrc, ObjectHandler, QuantLibAddin, QuantLibXL) ships a Doxygen
documentation build. It is **off by default** and gated by the configure-time
cmake option `BUILD_DOCS` (default `OFF`), so a normal build adds no doc targets
- which is why `cmake --build ... --target docs` fails with
`No rule to make target 'docs'` until you enable it.

The documentation is independent of the Basic/Full (`RUN_GENSRC`) choice and
needs **no C++ compiler or Boost** - only Python 3 and Doxygen (and optionally
Graphviz). It works on **Windows and Linux/WSL** alike (the `QuantLibXL` docs
build everywhere, even though the XLL itself is Windows-only).

### A.9.1 Enable the doc targets

`BUILD_DOCS` is read at **configure** time, so you must re-run cmake with it set
before the doc targets exist (`--build` alone cannot add them). Re-configure the
same preset you already use, adding `-DBUILD_DOCS=ON`:

```powershell
# Windows
cmake --preset windows-vs2026-x64-static -DBUILD_DOCS=ON
```

```bash
# Linux / WSL
cmake --preset linux-gcc -DBUILD_DOCS=ON
```

### A.9.2 Build

The integrated build adds an aggregate `docs` target plus one target per
project. Build them all, or just the one you want:

```powershell
# Windows - everything
cmake --build --preset windows-vs2026-x64-static-release --target docs

# Windows - one project
cmake --build --preset windows-vs2026-x64-static-release --target gensrc-docs
```

```bash
# Linux / WSL - everything
cmake --build --preset linux-gcc --target docs

# Linux / WSL - one project
cmake --build --preset linux-gcc --target gensrc-docs
```

| Target | Builds |
|---|---|
| `docs` | all four projects (aggregate) |
| `gensrc-docs` | gensrc only |
| `ObjectHandler-docs` | ObjectHandler only |
| `QuantLibAddin-docs` | QuantLibAddin only |
| `QuantLibXL-docs` | QuantLibXL only (builds on any platform) |

### A.9.3 Tools (Doxygen / Graphviz on PATH)

The doc tools are discovered **at configure time** (the step in section A.9.1),
not when you build:

- **Python 3** and **Doxygen** are **required**. If `doxygen` is not on `PATH`,
  the `-DBUILD_DOCS=ON` configure **fails** with
  `doxygen was not found on PATH; cannot build the documentation`.
- **Graphviz `dot`** is **optional**. If present it enables the inheritance /
  collaboration diagrams; if absent, configure prints
  `dot (Graphviz) not found; diagrams will be skipped` and continues.

So install Doxygen (and optionally Graphviz) and make sure they are on `PATH`
*before* you re-configure.

Use **Doxygen 1.15** (the version pinned in `.github/workflows/build-docs.yml`).
The custom page footers (`*/Docs/*_footer.html`) match the HTML that Doxygen 1.15
generates. With an older Doxygen such as 1.9.8, the page layout breaks: the footer
is drawn in the wrong place.

### A.9.4 Output

The HTML is written under the build tree (the source tree stays clean), one
folder per target, inside each project's `Docs` build folder:

```
build/<preset>/gensrc/Docs/gensrc-docs/html/index.html
build/<preset>/ObjectHandler/Docs/ObjectHandler-docs/html/index.html
build/<preset>/QuantLibAddin/Docs/QuantLibAddin-docs/html/index.html
build/<preset>/QuantLibXL/Docs/QuantLibXL-docs/html/index.html
```

Open `index.html` in a browser to read the generated documentation.

---

## A.10 Troubleshooting

**CMake error: `add_subdirectory given source "ore/QuantLib" which is not an
existing directory`** (or `Cannot find source file` for QuantLib / QuantExt
sources) at configure time. The ORE submodule is not populated. Run
`git submodule update --init --recursive` from the repository root as described
in section A.4.2.

**CMake error: `Cannot find source file`** for one of the `qlo\valueobjects\*`,
`qlo\serialization\**`, `Addins\Cpp\*`, `ohxl\**` or `qlxl\**` files at configure
time. The autogenerated sources are not present - this is a **fresh clone** and
you ran a Basic build. Configure a **Full** build once with `-DRUN_GENSRC=ON`
(sections A.2 and A.6) to generate them; this needs Python 3.

**CMake error: `Could NOT find Boost`** at configure time. `BOOST_INCLUDEDIR`
or `BOOST_LIBRARYDIR` is missing or wrong in your `CMakeUserPresets.json`, or
your Boost build is missing one of the `filesystem` / `serialization` / `timer` / `thread` components.
Re-check section A.5: `BOOST_INCLUDEDIR` must point at the folder that contains
the `boost\` sub-directory, and `BOOST_LIBRARYDIR` at the folder that contains
the compiled `.lib` files.

**CMake error: `No such preset in ...` / `Could not read presets`** when you run
`cmake --preset`. Either you are not in the repository root (run cmake from the
outer `QuantLibAddin` folder that contains `CMakePresets.json`), or the preset
name is not defined in your `CMakeUserPresets.json`. Check section A.5.

**CMake error: `Could not use disabled preset "windows-..."`** when you run
`cmake --preset` under **Linux / WSL**. The `windows-*` presets carry a
`condition` that enables them only when `hostSystemName == Windows`, so on Linux
(and WSL is Linux) they are disabled, and they use a Visual Studio generator
that does not exist there anyway. Use the `linux-gcc` preset - or a
`linux-gcc`-derived user preset - instead (sections A.5.1 and A.6.1).

**`error C1083: Cannot open include file: 'boost/config.hpp'`** during
compilation. `BOOST_INCLUDEDIR` does not point at the directory that contains
the `boost\` header sub-folder. Fix it in `CMakeUserPresets.json` and
re-configure.

**`error LNK1104: cannot open file 'libboost_...lib'`** at the link stage. The
Boost library directory is wrong, or the static/dynamic runtime variant your
preset asked for is not present in `BOOST_LIBRARYDIR`. Make sure
`BOOST_LIBRARYDIR` points at a Boost build that provides the matching runtime
libraries for the preset you chose, then re-configure.

**`error LNK2038: mismatch detected for 'RuntimeLibrary'`** (for example
`value 'MT_StaticRelease' doesn't match value 'MD_DynamicRelease'`), usually
followed by `error LNK1169: one or more multiply defined symbols found`, at the
link stage. Your Boost libraries were built against a different C runtime than
the preset selected. The `dynamic` presets compile `/MD` (dynamic CRT); the
`static` presets compile `/MT` (static CRT), and the Boost `.lib` files in
`BOOST_LIBRARYDIR` must match. Use the preset whose CRT matches your Boost
libraries, or build the missing Boost runtime variant, then re-configure.

(The Boost `bind.hpp` "declaring the Bind placeholders ... is deprecated" lines
that may appear earlier in the log are harmless deprecation *messages*, not the
cause of this failure.)

**Linux / WSL build aborts with `g++: fatal error: Killed signal terminated
program cc1plus`** (followed by `compilation terminated.`). This is the Linux
**OOM (out-of-memory) killer**, not a code error: the kernel sent `SIGKILL` to
the compiler because the machine ran out of RAM. A tell-tale sign is that
re-running the build resumes *past* the file that failed (completed object files
are kept) and stops on a *different* file each time. It is usually triggered by
an unbounded `-j` (unlimited parallel compiles), each of which can use 1-2 GB on
QuantLib's heavy templates. Fixes: pass a modest job count (`-j 2`), and / or
raise the WSL memory and swap limits in `C:\Users\<you>\.wslconfig` on the
Windows side:

```ini
[wsl2]
memory=12GB
swap=16GB
```

then run `wsl --shutdown` from Windows PowerShell to apply it. See section A.7.1.

**Python errors during a Full build**, or you expected regeneration but the
generated files were not refreshed. gensrc only runs when you configure with
`-DRUN_GENSRC=ON` (section A.6); install Python 3 and ensure `python --version`
works.

**`No rule to make target 'docs'`** (or `gmake: *** No rule to make target
'docs'. Stop.`) when you run `cmake --build ... --target docs`. The doc targets
are gated by the `BUILD_DOCS` option, which is `OFF` by default, so they do not
exist in the current build tree. Re-configure the preset with `-DBUILD_DOCS=ON`
first (section A.9.1); this is a configure-time option, so `--build` alone cannot
add the target.

**`doxygen was not found on PATH; cannot build the documentation`** at configure
time, after you added `-DBUILD_DOCS=ON`. Doxygen is required to build the docs
and must be on `PATH` when cmake configures. Install Doxygen (and optionally
Graphviz `dot` for diagrams), make sure `doxygen --version` works in the same
shell, then re-configure (section A.9.3).

Once the XLL is built, load it into Excel as described in Part C.

---

# Part B - Build QuantLibXL on its own (standalone)

This part explains how to build the QuantLibXL XLL **on its own** as a
standalone subproject, configured from the `QuantLibXL` subproject directory.

A standalone QuantLibXL build consumes **prebuilt** QuantLib, ObjectHandler and
QuantLibAddin libraries (it does not rebuild them); you build those three
prerequisites first, then point this build at them. This mirrors the project
dependency chain `gensrc <- ObjectHandler <- QuantLibAddin <- QuantLibXL`, with
QuantLib supplying the analytics underneath QuantLibAddin.

If you just want the XLL, the whole-stack build in Part A is simpler.

---

## B.1 What gets built

A standalone cmake build produces one **Excel add-in** - a Windows DLL with an
`.xll` extension:

| Target | Kind | Description |
|---|---|---|
| `QuantLibXL` | shared library (`.xll`) | the QuantLibXL Excel add-in |

The XLL is **Windows-only** (there is no Linux preset for the standalone
QuantLibXL build). Building `QuantLibXL` links the imported,
**prebuilt** prerequisite libraries (QuantLibAddin's `QuantLibObjects` and the
`QuantExt` library built with it, ObjectHandler's `ohxllib` / `xlsdk`, and
QuantLib) - the standalone build does
**not** rebuild any of them; it consumes them as imported targets located
through cmake's `find_package` (section B.3).

QuantLibXL depends on **Boost** and on three other projects in this repository:
**QuantLib**, **ObjectHandler** and **QuantLibAddin**. You build those three
first (section B.5), then configure QuantLibXL to find them (section B.6).

---

## B.2 Choose a build - Basic or Full

The Basic / Full choice works exactly as described in section A.2 - a single
cmake cache variable, `RUN_GENSRC`, set at configure time (default `OFF` =
Basic; `-DRUN_GENSRC=ON` = Full, which requires Python 3). The differences for
the standalone build are what gets regenerated and which metadata matters (the
XML files under `QuantLibAddin\gensrc\metadata`).

On a **fresh clone the first build must be a Full build** (`-DRUN_GENSRC=ON`) so
that the generated Excel sources (`qlxl\functions\*.cpp` and
`qlxl\register\register_*.cpp`) are created. Otherwise cmake fails at configure
time with `Cannot find source file` for one of those `.cpp` files (see section
B.9). After one Full build the generated files exist, and subsequent Basic builds
compile them without needing Python.

> The standalone QuantLibXL Full build regenerates only the **Excel** (`qlxl`)
> sources - it targets gensrc's Excel addin (`-x`). It does **not** regenerate
> the upstream QuantLibAddin (`qlo` / `Addins\Cpp`) or ObjectHandler sources;
> those belong to those projects' own builds (see
> [../../QuantLibAddin/md/build_cmake.md](../../QuantLibAddin/md/build_cmake.md)
> and [../../ObjectHandler/md/build_cmake.md](../../ObjectHandler/md/build_cmake.md)),
> and you build them as prebuilt prerequisites in section B.5.

---

## B.3 How the prerequisites are located

A standalone QuantLibXL build imports the prebuilt prerequisite libraries using
cmake package configs that each prerequisite writes into **its own build tree**
(no install step is required):

- QuantLib's build tree contains `cmake\QuantLibConfig.cmake`, providing the
  imported target `QuantLib::QuantLib`.
- ObjectHandler's build tree contains `cmake\ObjectHandlerConfig.cmake`,
  providing the imported targets `ObjectHandler::ohxllib` / `ObjectHandler::xlsdk`
  / `ObjectHandler::ohlib` (written only when ObjectHandler is configured
  **standalone**).
- QuantLibAddin's build tree contains `cmake\QuantLibAddinConfig.cmake`,
  providing the imported targets `QuantLibAddin::QuantLibObjects` and
  `QuantExt::QuantExt` (written only when QuantLibAddin is configured
  **standalone**).

QuantLibXL's `CMakeLists.txt` calls `find_package(ObjectHandler CONFIG)` and
`find_package(QuantLibAddin CONFIG)`. (QuantLib is pulled in automatically as a
transitive dependency of QuantLibAddin, so you do not call `find_package` for it
directly - but its build directory still has to be findable, see below.) You
tell cmake where those build trees are with **`CMAKE_PREFIX_PATH`** (a list of
the three build directories) at configure time - section B.6.2 shows the exact
command.

> **The prerequisites must match this build.** QuantLib, ObjectHandler,
> QuantLibAddin and QuantLibXL are separate build trees, so their libraries only
> link together if all of them were built with the **same** Visual Studio
> toolset, the **same** CRT (static `/MT` vs dynamic `/MD`) and the **same**
> configuration (Release vs Debug). Use the same preset name throughout. Mixing
> them produces `LNK2038` runtime-mismatch errors at the link stage (see section
> B.9).

---

## B.4 Prerequisites

The prerequisites are the same as for the whole-stack build (section A.3),
Windows only:

- **CMake and a C++ compiler** - CMake 3.25 or later and Visual Studio 2026 or
  2022 with the "Desktop development with C++" workload (x64 and Win32 are both
  supported); the toolset is selected by the preset's generator. See section
  A.3.1.
- **Boost** - see section A.3.2. QuantLib, ObjectHandler, QuantLibAddin and
  QuantLibXL all depend on Boost. Like the other cmake subproject builds, the
  standalone QuantLibXL build has a **single** Boost configuration point: you
  supply the include and library directories once, in the QuantLibXL
  `CMakeUserPresets.json` (section B.6.1). Use the **same** Boost build (and the
  matching runtime variant) for QuantLib, ObjectHandler, QuantLibAddin and
  QuantLibXL.
- **Python 3** (Full build only) - see section A.3.3.

---

## B.5 Acquire and build the prerequisites

### B.5.1 Clone the source code

Clone the repository with its submodules exactly as in sections A.4.1 and A.4.2:

```
git clone --recurse-submodules <repo-host>/<owner>/QuantLibAddIn.git
```

If you cloned without that flag, fetch the submodules from the repository root:

```
cd QuantLibAddin
git submodule update --init --recursive
```

After this step you have the layout shown in section A.4 under the repository
root; `QuantLibXL\` is the subproject this part builds.

> The gensrc generator that the QuantLibXL Full build runs lives in the
> top-level `gensrc\` directory and writes the Excel sources into
> `QuantLibXL\qlxl`, reading the addin metadata from `QuantLibAddin\gensrc`.
> Both of those directories are part of the main clone above, so a standalone
> QuantLibXL Full build needs the full repository layout, not just the
> `QuantLibXL` folder.

### B.5.2 Build QuantLib

Configure and build QuantLib (from `ore\QuantLib`) into its own build tree, using
the **same** toolset, platform and CRT you intend to use for QuantLibXL. For a
VS 2026 x64 static-CRT Release build:

```powershell
cd QuantLibAddin\ore\QuantLib
cmake -S . -B build\windows-vs2026-x64-static -G "Visual Studio 18 2026" -A x64 `
      -DMSVC_LINK_DYNAMIC_RUNTIME=OFF `
      -DBOOST_INCLUDEDIR=C:/repos/boost_1_83_0 `
      -DBOOST_LIBRARYDIR=C:/repos/boost_1_83_0/stage/lib `
      -DQL_BUILD_EXAMPLES=OFF -DQL_BUILD_TEST_SUITE=OFF -DQL_ENABLE_SESSIONS=ON
cmake --build build\windows-vs2026-x64-static --config Release --target ql_library
```

Use `-DMSVC_LINK_DYNAMIC_RUNTIME=ON` instead for a dynamic-CRT build, `-A Win32`
(with 32-bit Boost libraries) for a Win32 build, and `--config Debug` for Debug.
`-DQL_ENABLE_SESSIONS=ON` is required. QuantLib writes `QuantLibConfig.cmake`
under `ore\QuantLib\build\windows-vs2026-x64-static\cmake\`.

### B.5.3 Build ObjectHandler

Build ObjectHandler **standalone** (so it writes its package config) with the
matching preset. Follow
[../../ObjectHandler/md/build_cmake.md](../../ObjectHandler/md/build_cmake.md);
in brief, for the same VS 2026 static preset:

```powershell
cd QuantLibAddin\ObjectHandler
# Fresh clone: the first build must be Full so the ohxl sources are generated.
cmake --preset windows-vs2026-x64-static -DRUN_GENSRC=ON
cmake --build build\windows-vs2026-x64-static --config Release
```

ObjectHandler writes `ObjectHandlerConfig.cmake` under
`ObjectHandler\build\windows-vs2026-x64-static\cmake\`.

### B.5.4 Build QuantLibAddin

Build QuantLibAddin **standalone** (so it writes its package config) with the
matching preset, pointing it at the QuantLib and ObjectHandler build trees.
Follow [../../QuantLibAddin/md/build_cmake.md](../../QuantLibAddin/md/build_cmake.md);
in brief, for the same VS 2026 static preset (run from the **`QuantLibAddin`
subproject** directory, `QuantLibAddin\QuantLibAddin`):

```powershell
cd QuantLibAddin\QuantLibAddin
# Fresh clone: the first build must be Full so the qlo / Addins\Cpp sources are generated.
cmake --preset windows-vs2026-x64-static `
      "-DCMAKE_PREFIX_PATH=../ore/QuantLib/build/windows-vs2026-x64-static;../ObjectHandler/build/windows-vs2026-x64-static" `
      -DRUN_GENSRC=ON
cmake --build build\windows-vs2026-x64-static --config Release --target QuantLibObjects
```

QuantLibAddin compiles QuantExt (from `ore\QuantExt`) as part of this build and
writes `QuantLibAddinConfig.cmake` (which also exports QuantExt) under
`QuantLibAddin\build\windows-vs2026-x64-static\cmake\`.

> Build all three prerequisites with the **same** preset (toolset + CRT) and the
> **same** configuration you will use for QuantLibXL in section B.6 - see the
> matching note in section B.3.

---

## B.6 Configure QuantLibXL

### B.6.1 Configure Boost paths

As in the root build (section A.5), Boost paths are supplied in a
`CMakeUserPresets.json` file - but for the standalone build that file lives in
the **`QuantLibXL` subproject directory** (next to its `CMakePresets.json`). It
is listed in `.gitignore` and is never committed, so your local paths stay out
of the repository.

The QuantLibXL `CMakePresets.json` defines the same hidden **base** presets as
the root one (`windows-vs2026-x64-static-base`, `windows-vs2026-Win32-static-base`
etc.; there is no `linux-gcc` preset, because the standalone build is
Windows-only). Create `QuantLibXL\CMakeUserPresets.json` by copying the template
in section A.5 unchanged and adjusting the two Boost paths. The notes in section
A.5 apply as well, with one addition: the CRT of the preset (`static` = `/MT`,
`dynamic` = `/MD`) must match not only the runtime of the Boost libraries you
point at, but also the runtime you used for QuantLib, ObjectHandler and
QuantLibAddin (see the `LNK2038` note in section B.9).

### B.6.2 Configure

Open a **Developer PowerShell / Command Prompt** (or any shell where `cmake` is
on the `PATH`), change to the **`QuantLibXL` subproject directory** - the folder
that contains `CMakePresets.json` (i.e. `QuantLibAddin\QuantLibXL`) - and run
cmake with the preset you want, telling it where the three prebuilt prerequisites
are via `CMAKE_PREFIX_PATH`.

On a **fresh clone**, or whenever you want to (re)generate the `qlxl` sources,
add `-DRUN_GENSRC=ON` to configure a **Full** build, which runs gensrc's Excel
target first (this requires Python 3 - see section A.3.3):

```powershell
cd QuantLibAddin\QuantLibXL

# Full build: regenerate the auto-generated qlxl sources, then configure
cmake --preset windows-vs2026-x64-static `
      "-DCMAKE_PREFIX_PATH=../ore/QuantLib/build/windows-vs2026-x64-static;../ObjectHandler/build/windows-vs2026-x64-static;../QuantLibAddin/build/windows-vs2026-x64-static" `
      -DRUN_GENSRC=ON
```

`CMAKE_PREFIX_PATH` is a semicolon-separated list of the **three prerequisite
build directories** (the ones that contain a `cmake\*Config.cmake`, from sections
B.5.2, B.5.3 and B.5.4). All three are listed - even though QuantLibXL only calls
`find_package` for ObjectHandler and QuantLibAddin - because QuantLibAddin's
config in turn re-finds QuantLib and ObjectHandler, so their build directories
must be on the path too. Relative paths are resolved against the QuantLibXL
subproject directory; absolute paths work too. The preset's `binaryDir` puts the
QuantLibXL build under `build\<preset>\` automatically.

gensrc runs once, during this configure step, and writes the generated Excel
sources into the `QuantLibXL\qlxl` source tree.

Once the `qlxl` sources exist, drop `-DRUN_GENSRC=ON` to configure a **Basic**
build (section B.2) - the default - which skips gensrc:

```powershell
cmake --preset windows-vs2026-x64-static `
      "-DCMAKE_PREFIX_PATH=../ore/QuantLib/build/windows-vs2026-x64-static;../ObjectHandler/build/windows-vs2026-x64-static;../QuantLibAddin/build/windows-vs2026-x64-static"
```

After a successful configure you can build (section B.7); unless you change the
gensrc metadata, you only need a Full configure once.

> Use the **same** preset name (`windows-vs2026-x64-static` above) you used to
> build the three prerequisites, and point `CMAKE_PREFIX_PATH` at the build
> directories of that same preset. Run `cmake --preset` from the
> `QuantLibAddin\QuantLibXL` folder so cmake finds these presets.

> QuantLibXL is also built automatically as part of the whole-stack root build,
> which uses the repository-root presets and needs no `CMAKE_PREFIX_PATH`. If you
> are building the whole stack, follow Part A and you do not need the standalone
> configure above.

---

## B.7 Build

The commands are the same as in section A.7, but you run them from the
`QuantLibAddin\QuantLibXL` subproject directory, so `build\<preset>\` refers to
the QuantLibXL build tree. The Visual Studio generator is multi-config, so the
**same** build directory produces either Release or Debug. The simplest way to
build is with a **build preset**, which selects the configuration for you:

```powershell
# Release  (build preset names end in -release / -debug)
cmake --build --preset windows-vs2026-x64-static-release --target QuantLibXL

# Debug
cmake --build --preset windows-vs2026-x64-static-debug --target QuantLibXL
```

Equivalently, point `cmake --build` at the preset's build directory and choose
the configuration with `--config`:

```powershell
# Release static  ->  QuantLibXL-v145-x64-mt-s-1_42_1.xll
cmake --build build\windows-vs2026-x64-static --config Release --target QuantLibXL

# Debug static    ->  QuantLibXL-v145-x64-mt-sgd-1_42_1.xll
cmake --build build\windows-vs2026-x64-static --config Debug   --target QuantLibXL
```

`QuantLibXL` is the only library target in a standalone build, so you may omit
`--target QuantLibXL` and build the default target set instead.

For the VS 2022 presets the toolset tag in the XLL name is `v143` instead of
`v145`; for the dynamic presets the runtime tag is `-mt` / `-mt-gd` instead of
`-mt-s` / `-mt-sgd` (see section B.8).

---

## B.8 Output

On success the add-in is written under the preset's build directory
(`QuantLibXL\build\<preset>\xll\`), keeping it separate from the Visual Studio
build's output (`QuantLibXL\xll\`) and from the root build's output
(`build\<preset>\xll\` at the repository root), so the builds do not overwrite
each other. The file names are the same as for the root build - see the table in
section A.8 (for example `QuantLibXL-v145-x64-mt-s-1_42_1.xll` for
`windows-vs2026-x64-static` / Release). There is no `QLADemo` in a standalone
QuantLibXL build.

---

## B.9 Troubleshooting

The Boost-related entries in section A.10 (`Could NOT find Boost`, `C1083`
`boost/config.hpp`, and the harmless Boost `bind.hpp` deprecation messages)
apply here too, except that the `CMakeUserPresets.json` to fix is the one in the
`QuantLibXL` subproject directory (section B.6.1). The entries below are specific
to the standalone build.

**CMake error: `Could not find a package configuration file provided by
"ObjectHandler"`** (or `"QuantLibAddin"`, or `"QuantLib"`) at configure time.
cmake cannot find a prerequisite's build-tree package config. Either you have not
built that prerequisite yet (sections B.5.2 - B.5.4), or `CMAKE_PREFIX_PATH` does
not point at its build directory. `CMAKE_PREFIX_PATH` must list the directory that
contains `cmake\QuantLibConfig.cmake` / `cmake\ObjectHandlerConfig.cmake` /
`cmake\QuantLibAddinConfig.cmake` - that is the prerequisite's `build\<preset>`
directory, **not** its source folder. Remember that all **three** build
directories must be listed, because QuantLibAddin's config re-finds QuantLib and
ObjectHandler. Note that ObjectHandler and QuantLibAddin write their configs only
when built **standalone** (sections B.5.3 and B.5.4).

**CMake error: `Cannot find source file`** for one of the
`qlxl\functions\*.cpp` or `qlxl\register\register_*.cpp` files at configure time.
The auto-generated Excel sources are not present - this is a **fresh clone** and
you ran a Basic build. Configure a **Full** build once with `-DRUN_GENSRC=ON`
(sections B.2 and B.6.2) to generate them; this needs Python 3.

**CMake error: `No such preset in ...` / `Could not read presets`** when you run
`cmake --preset`. Either you are not in the QuantLibXL subproject directory (run
cmake from `QuantLibAddin\QuantLibXL`, the folder that contains
`CMakePresets.json`), or the preset name is not defined in your
`CMakeUserPresets.json`. Check section B.6.1.

**`error LNK1104: cannot open file 'libboost_...lib'`** (or `...QuantLib...lib`
/ `...ObjectHandler...lib` / `...QuantLibObjects...lib`) at the link stage. A
prerequisite library directory is wrong, or the static/dynamic runtime variant
your preset asked for is not present. Make sure each prerequisite was built with
the preset you chose and that `BOOST_LIBRARYDIR` provides the matching runtime
Boost libraries, then re-configure.

**`error LNK2038: mismatch detected for 'RuntimeLibrary'`** (for example
`value 'MT_StaticRelease' doesn't match value 'MD_DynamicRelease'`), usually
followed by `error LNK1169: one or more multiply defined symbols found`, at the
link stage. One or more of the prebuilt prerequisites (QuantLib, ObjectHandler,
QuantLibAddin or Boost) was built against a different C runtime than QuantLibXL
selected. The `dynamic` presets compile `/MD` (dynamic CRT); the `static`
presets compile `/MT` (static CRT), and **all** of the prerequisites, Boost and
QuantLibXL must agree. Rebuild the mismatched prerequisite with the **same**
preset (toolset + CRT) and configuration, or switch QuantLibXL to the preset that
matches what you already built (see section B.3).

**Python errors during a Full build**, or you expected regeneration but the
generated files were not refreshed. gensrc only runs when you configure with
`-DRUN_GENSRC=ON` (section B.6.2); install Python 3 and ensure `python --version`
works. Remember the Full build also needs the full repository layout (the
top-level `gensrc\` and `QuantLibAddin\gensrc` directories), not just the
`QuantLibXL` folder.

---

# Part C - Load the add-in in Excel

These steps apply to an XLL produced by either approach.

## C.1 Load the add-in in Excel

1. Open Excel.
2. Go to **File > Options > Add-ins**.
3. Set **Manage** to **Excel Add-ins** and click **Go**.
4. Click **Browse**, navigate to the `.xll` produced in section A.8 (under
   `build\<preset>\xll\` at the repository root) or section B.8 (under
   `QuantLibXL\build\<preset>\xll\`), and click **OK**.

Alternatively, drag and drop the `.xll` onto an open Excel window.

---

## C.2 Load a sample workbook

With the add-in loaded, open one of the sample workbooks to confirm the
functions are available and to see the add-in in action. The best ones to start
with are:

```
QuantLibXL\StandaloneExamples\Analytics\YieldCurveBootstrapping.xlsx
QuantLibXL\StandaloneExamples\Analytics\InterestRateDerivatives.xlsx
```

Open one of these workbooks in the same Excel instance that has the add-in
loaded, then recalculate (`Ctrl+Alt+F9`) to evaluate the QuantLib functions. If
the functions evaluate without `#NAME?` errors, the build is good.
