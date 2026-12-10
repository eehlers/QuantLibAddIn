# Build QuantLibXL from a git clone using Visual Studio solution files

This document explains how to build the QuantLibXL Excel add-in (the `.xll`
file) and its prerequisites from a **git clone**, using the hand-maintained
Visual Studio solution files.

> **Scope.** This covers the hand-maintained Visual Studio solution files. For
> the cmake build see [build_cmake.md](build_cmake.md); both use the same source
> files and produce the same XLL. The build was tested with VS 2026 (v145
> toolset) and VS 2022 (v143 toolset). Both **x64** and **Win32** (32-bit)
> platforms build successfully; x64 is the default used in practice (see section
> 5.1). Output XLLs are written to `QuantLibXL\xll\` (see section 6).

For other options:

- To download a compiled QuantLibXL XLL, see
  <https://www.quantlib.org/quantlibxl/installation.html>.
- To compile various flavors of QuantLibAddin (including the QuantLibXL XLL) from
  an official release of source code (zip files / tarballs), see
  <https://www.quantlib.org/quantlibaddin/tutorials.html>.

---

## 1 Choose a build - Basic or Full

Two solution files are provided. Both produce the same `.xll`; they differ only
in whether the auto-generated source code is regenerated.

| Build | Solution file | Description |
|---|---|---|
| Basic | `QuantLibXL\QuantLibXL_basic.sln` | Compiles the auto-generated source files without regenerating them. Requires that they already exist - they are present in the source-code archive and after a previous Full build, but **not** in a fresh git clone. Does **not** require Python or gensrc. Use this for normal compilation. |
| Full  | `QuantLibXL\QuantLibXL_full.sln`  | Runs gensrc first to regenerate all auto-generated source files, then compiles. Requires Python 3 and `nmake`. Use this on a fresh clone, or after you have changed the gensrc metadata (the XML files under `ObjectHandler\gensrc\metadata` or `QuantLibAddin\gensrc\metadata`). |

Unless you are editing the add-in's metadata, use the **Basic** build. On a
**fresh clone the first build must use `QuantLibXL_full.sln`**, because the
auto-generated sources are not committed to the repository; afterwards you can
switch to `QuantLibXL_basic.sln`.

---

## 2 Prerequisites

### 2.1 Visual Studio

Any recent version of Visual Studio with the **"Desktop development with C++"**
workload installed will work (the build is tested with VS 2026 and VS 2022). The
platform toolset is selected automatically by `ore\QuantLib\QuantLib.props` from
the `VisualStudioVersion` of the Visual Studio instance that opens the solution:

| Visual Studio | `VisualStudioVersion` | Platform toolset |
|---|---|---|
| VS 2017 (v15) | 15.0 | v141 |
| VS 2019 (v16) | 16.0 | v142 |
| VS 2022 (v17) | 17.0 | v143 |
| VS 2026 (v18) | 18.0 | v145 |

No action is required: open the solution in any of these versions and the
correct toolset is selected for you. (For command-line builds you set
`VisualStudioVersion` yourself - see section 5.2.) See the Boost note in section
2.2 about keeping the Boost libraries and the toolset in step.

For the **Full** build, the gensrc projects (`ohgensrc`, `qlgensrc`) are
Makefile projects that run `NMAKE /f Makefile.vc`. `nmake.exe` ships with the
MSVC compiler tools of the "Desktop development with C++" workload and is on the
`PATH` inside Visual Studio and a Developer Command Prompt / Developer
PowerShell. If you build from a plain shell, add it to the `PATH`; it is found
at:

```
C:\Program Files\Microsoft Visual Studio\<version>\<edition>\VC\Tools\MSVC\<toolset>\bin\Hostx64\x64\nmake.exe
```

### 2.2 Boost

QuantLib, QuantExt, ObjectHandler, QuantLibAddin and QuantLibXL all depend on
Boost. You need the **compiled** Boost libraries, not just the headers. Building
Boost is outside the scope of this document; these instructions assume you
already have a Boost build available.

The build requires **Boost 1.75 or later**. It was tested using **Boost 1.83**.

For purposes of this HOWTO, it is assumed that you have installed Boost to:

```
C:\repos\boost_1_83_0
```

with headers under `C:\repos\boost_1_83_0` (i.e. the folder that contains the
`boost\` sub-directory) and the compiled libraries under
`C:\repos\boost_1_83_0\stage\lib`. Modify that path as necessary for your own
environment.

The Boost libraries must match the configuration and platform you build. The
`Release (static runtime)` / `Debug (static runtime)` configurations need Boost
static libraries built against the **static** C++ runtime
(`libboost_*-mt-s-x64-*.lib` / `libboost_*-mt-sgd-x64-*.lib` for x64); the
`Release` / `Debug` configurations need Boost static libraries built against
the **dynamic** runtime (`libboost_*-mt-x64-*.lib` / `libboost_*-mt-gd-x64-*.lib`).
The Boost components used are `filesystem`, `serialization`, `timer` and
`thread` (plus the components they depend on, which `b2` builds
automatically). For example, for x64 `Release (static runtime)`:

```
b2 toolset=msvc address-model=64 link=static runtime-link=static threading=multi variant=release --with-filesystem --with-serialization --with-timer --with-thread stage
```

Use `runtime-link=static,shared` and/or `variant=release,debug` to build the
libraries for the other configurations too. Boost releases older than your
Visual Studio may not recognise it: for example Boost 1.83's `bootstrap.bat`
fails under VS 2026 ("Unknown toolset: vcunk"); run `bootstrap.bat vc143` from
a VS 2026 x64 Native Tools prompt instead.

How Boost is wired into the build is described in section 4 - this is the step
most likely to trip you up, so read it carefully.

> **Boost library / toolset compatibility.** QuantLib and Boost use Boost's
> *auto-linking*: the name of the `.lib` it asks for encodes a compiler
> toolset (e.g. `libboost_*-vc143-mt-s-x64-1_83.lib`). The toolset tag in the
> library name must be one that your Boost build provides. Boost binaries are
> generally forward-compatible across adjacent MSVC toolsets (for example a
> `vc143` build links successfully from VS 2026 / v145), but if you ever see an
> `LNK1104: cannot open file 'libboost_...'` error it means the auto-linked
> library name does not exist in your `AdditionalLibraryDirectories`; provide a
> Boost build whose toolset tag matches, or add the correct directory.

### 2.3 Python 3 (Full build only)

The **Full** build runs gensrc, which is a Python 3 script. Install Python 3
and make sure `python` is on the `PATH` (i.e. `python --version` works from a
command prompt). See <https://www.python.org/>.

The gensrc makefiles (`ObjectHandler\gensrc\Makefile.vc` and
`QuantLibAddin\gensrc\Makefile.vc`) run `"$(PYTHON)" gensrc.py`, where the
`PYTHON` macro defaults to `python`. So `python` on the `PATH` is all that is
needed; a `.py` file association is not used. To use a Python executable that
is not on the `PATH`, set the environment variable `PYTHON` to its full path
before you start Visual Studio (or run MSBuild), e.g:

```
set PYTHON=C:\Program Files\Python312\python.exe
```

(in PowerShell: `$env:PYTHON = "C:\Program Files\Python312\python.exe"`).
`nmake` picks the value up from the environment, so the makefiles need no
editing.

The **Basic** build does not use Python or gensrc, so you can skip this section
for a Basic build.

---

## 3 Acquire the source code

The solution files refer to the prerequisite projects using **relative paths**,
so the directory layout matters. After cloning you must end up with this
layout (`QuantLibAddin` is the repository root - you may name the outer folder
anything you like):

```
QuantLibAddin\
  gensrc\         (code-generation framework; required for the Full build only)
  ObjectHandler\  (object repository; also holds boost.props - see section 4.2)
  ore\            (git submodule: ore\QuantLib and ore\QuantExt sources)
  QuantExt\       (Visual Studio project for ore\QuantExt - see section 3.3)
  QuantLibAddin\  (QuantLib C++ wrapper)
  QuantLibXL\     (Excel XLL)
```

### 3.1 Clone the main repository

`gensrc`, `ObjectHandler`, `QuantLibAddin` and `QuantLibXL` are all contained in
a single repository. Clone it:

```
git clone <repo-host>/<owner>/QuantLibAddIn
```

This creates the `QuantLibAddin` folder containing the four sub-projects above.

### 3.2 Initialise the ore submodule

QuantLib and QuantExt come from the `ore` git submodule, the same as the cmake
build:

```
cd QuantLibAddin
git submodule update --init ore
```

The solutions build `ore\QuantLib\QuantLib.vcxproj` (shipped by ORE) and
`QuantExt\QuantExt.vcxproj` (see section 3.3).

After this step the layout in section 3 should be in place.

### 3.3 The QuantExt Visual Studio project

ORE does not ship a Visual Studio project for QuantExt, so
`QuantExt\QuantExt.vcxproj` is generated from the source lists in
`ore\QuantExt\qle\CMakeLists.txt` by `QuantExt\generate_vcxproj.ps1`. After
updating the `ore` submodule, regenerate it and commit the result:

```
powershell -NoProfile -File QuantExt\generate_vcxproj.ps1
```

A pre-build step (`QuantExt\gitversion.ps1`) writes `qle\gitversion.hpp` (the
ORE commit hash) into the intermediate directory. The QuantExt libraries are
written to `QuantExt\lib` and are named as `qle\auto_link.hpp` expects
(e.g. `QuantExt-x64-mt-s.lib`); the QuantLibObjects projects define
`QLA_AUTOLINK_QUANTEXT` so the XLL links them automatically.

### 3.4 Add-in project source lists

The source lists of the add-in projects (`QuantLibAddin\QuantLibObjects*.vcxproj`,
`QuantLibAddin\Addins\Cpp\AddinCpp.vcxproj` and
`QuantLibXL\qlxl\QuantLibXL*.vcxproj`) are maintained by hand and must match the
cmake source lists in `QuantLibAddin\CMakeLists.txt` and
`QuantLibXL\CMakeLists.txt`. When gensrc produces a new category of functions
(e.g. a new `qle*` file), add the generated `.cpp` files to these projects as
well as to the cmake lists.

---

## 4 Configure Boost (required)

There are **two** machine-local Boost configuration points, because the build
is really two layers: QuantLib (the lowest layer) configures Boost for itself,
and QuantExt / ObjectHandler / QuantLibAddin / QuantLibXL share a separate sheet.
Neither file is part of the clone - you create both by hand:

| Layer | File you create | Used by |
|---|---|---|
| QuantLib | `ore\QuantLib\MSVC\quantlib.x64.user.props` and/or `quantlib.Win32.user.props` (one per platform you build) | QuantLib only |
| Add-in stack | `ObjectHandler\boost.props` | QuantExt, ObjectHandler, QuantLibAddin, QuantLibXL |

`ObjectHandler\boost.props` is git-ignored. The QuantLib sheets live inside the
`ore` submodule, where they are untracked (they show up as untracked content in
`git status`); nothing tracked in `ore` is modified by this build.

The add-in sheet lives under `ObjectHandler` (not at the repository root) on
purpose: QuantLibAddin and QuantLibXL already depend on ObjectHandler, so
importing `..\ObjectHandler\boost.props` introduces no new cross-project
dependency. No project references the repository root, and QuantLib - which
sits below ObjectHandler - never references it either.

### 4.1 Configure Boost for QuantLib

`QuantLib.vcxproj` imports a per-platform property sheet in every configuration:

```
ore\QuantLib\MSVC\quantlib.x64.user.props     (x64 configurations)
ore\QuantLib\MSVC\quantlib.Win32.user.props   (Win32 configurations)
```

Each import sits in an `ImportGroup` conditioned on the configuration and
platform, so only the sheet for the platform you build is imported. The `MSVC`
folder is not part of the ore submodule, so if the sheet for the platform you
build is absent the build stops immediately - before any compilation - with
(for an x64 build):

```
error MSB4019: The imported project "...\ore\QuantLib\MSVC\quantlib.x64.user.props"
was not found.
```

(or `quantlib.Win32.user.props` for a Win32 build). Create the
`ore\QuantLib\MSVC` folder and the sheet for **each platform you build**,
pointing it at your Boost build. `quantlib.x64.user.props` (used for all
**x64** configurations):

```xml
<?xml version="1.0" encoding="utf-8"?>
<Project DefaultTargets="Build" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
  <PropertyGroup>
    <IncludePath>C:\repos\boost_1_83_0;$(IncludePath)</IncludePath>
    <LibraryPath>C:\repos\boost_1_83_0\stage\lib;$(LibraryPath)</LibraryPath>
  </PropertyGroup>
</Project>
```

`quantlib.Win32.user.props` (used for all **Win32** configurations - point
`LibraryPath` at your 32-bit Boost libraries):

```xml
<?xml version="1.0" encoding="utf-8"?>
<Project DefaultTargets="Build" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
  <PropertyGroup>
    <IncludePath>C:\repos\boost_1_83_0;$(IncludePath)</IncludePath>
    <LibraryPath>C:\path\to\boost\win32\lib;$(LibraryPath)</LibraryPath>
  </PropertyGroup>
</Project>
```

`IncludePath` points at the directory that **contains** the `boost\` header
sub-folder; `LibraryPath` points at the directory that contains the compiled
`.lib` files. A sheet for a platform you do not build is not needed; for
example an x64-only build needs only `quantlib.x64.user.props`.

### 4.2 Configure Boost for QuantExt, ObjectHandler, QuantLibAddin and QuantLibXL

These projects do **not** import the QuantLib `MSVC` sheets. They each import
`ObjectHandler\boost.props` instead (the import is already present in the
project files, using a relative path such as `..\ObjectHandler\boost.props`).
If this file is missing the build fails with a compile error in the first
project that includes a Boost header, for example:

```
error C1083: Cannot open include file: 'boost/config.hpp': No such file or directory
```

Create `ObjectHandler\boost.props`, adjusting the paths to your Boost build:

```xml
<?xml version="1.0" encoding="utf-8"?>
<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
  <ItemDefinitionGroup>
    <ClCompile>
      <AdditionalIncludeDirectories>C:\repos\boost_1_83_0;%(AdditionalIncludeDirectories)</AdditionalIncludeDirectories>
    </ClCompile>
  </ItemDefinitionGroup>
  <ItemDefinitionGroup Condition="'$(Platform)'=='x64'">
    <Link>
      <AdditionalLibraryDirectories>C:\repos\boost_1_83_0\stage\lib;%(AdditionalLibraryDirectories)</AdditionalLibraryDirectories>
    </Link>
  </ItemDefinitionGroup>
  <ItemDefinitionGroup Condition="'$(Platform)'=='Win32'">
    <Link>
      <AdditionalLibraryDirectories>C:\path\to\boost\win32\lib;%(AdditionalLibraryDirectories)</AdditionalLibraryDirectories>
    </Link>
  </ItemDefinitionGroup>
</Project>
```

Notes:

- `AdditionalIncludeDirectories` points at the directory that **contains** the
  `boost\` header sub-folder (so that `#include <boost/config.hpp>` resolves).
- `AdditionalLibraryDirectories` points at the directory that contains the
  compiled `.lib` files. Boost auto-linking selects the correct `.lib` from
  that directory, so you do not list individual libraries. The path is split
  per platform; fill in the `Win32` block only if you build Win32.
- `boost.props` does not need to set a language standard. The projects set
  `<LanguageStandard>stdcpp20</LanguageStandard>` themselves, and C++20 (the
  minimum, the same as ORE) is also enforced for every project - including
  `ore\QuantLib`, whose project hard-codes C++17 - by `Directory.Build.targets`
  at the repository root.

> **Tip.** The Boost paths in `ObjectHandler\boost.props` and in the QuantLib
> `MSVC` sheets normally point at the same Boost build. Keeping them in step
> avoids mixing two different Boost versions into one XLL.

---

## 5 Build QuantLibXL

1. Open the solution in Visual Studio:
   - **Basic** build: `QuantLibXL\QuantLibXL_basic.sln`
   - **Full** build: `QuantLibXL\QuantLibXL_full.sln`
2. On the toolbar, choose the **solution configuration** and **platform**. Both
   solutions provide these configurations for **x64** and **Win32**:

   | Configuration | Runtime | Add-in produced |
   |---|---|---|
   | `Release` | dynamic (`/MD`) | release XLL, dynamic CRT |
   | `Debug` | dynamic (`/MDd`) | debug XLL, dynamic CRT |
   | `Release (static runtime)` | static (`/MT`) | release XLL, static CRT |
   | `Debug (static runtime)` | static (`/MTd`) | debug XLL, static CRT |

   `QuantLibXL_full.sln` additionally lists an `All` solution configuration,
   which comes from the gensrc projects (whose only project configuration is
   `All`); use one of the four configurations above instead.

   The static-runtime configurations produce a self-contained XLL that does not
   require the Visual C++ runtime to be installed on the target machine, which
   is usually what you want for distribution. For a first build, select
   **`Release (static runtime)`** and **`x64`**, and make sure your Boost build
   provides the matching static-runtime x64 libraries. Use **x64** unless you
   specifically need a 32-bit add-in (see section 5.1).
3. Select **Build > Build Solution** (`Ctrl+Shift+B`).

For the **Full** build the gensrc projects (`ohgensrc`, `qlgensrc`) run first,
invoking `nmake` and Python to regenerate the source code; the remaining
projects then compile in dependency order:
`QuantLib` -> `QuantExt` -> `xlsdk`, `ohxllib` -> `QuantLibObjects` ->
`QuantLibXLStatic`. For the **Basic** build the gensrc projects are absent and
compilation starts immediately.

### 5.1 Win32 (32-bit) build

Both solutions declare the four Win32 configurations alongside the x64 ones. The
Win32 build is verified (`Release (static runtime)`, Basic and Full solutions,
VS 2026 / v145), including QuantExt. x64 nonetheless remains the default this
project uses in practice. Two caveats if you build Win32:

- Point the `Win32` Boost settings (`quantlib.Win32.user.props` and the `Win32`
  block of `ObjectHandler\boost.props`, section 4) at 32-bit Boost libraries
  (e.g. `libboost_*-vc143-mt-s-x32-1_83.lib`).
- A 32-bit XLL can only be loaded by a 32-bit Excel; 64-bit Excel cannot load
  it.

The cmake build supports Win32 as well (see [build_cmake.md](build_cmake.md)).

### 5.2 Command-line builds (MSBuild)

To build from the command line without opening Visual Studio, set
`VisualStudioVersion` so that `QuantLib.props` selects the correct toolset,
and add `nmake.exe` to the `PATH` for Full builds (section 2.1).

For VS 2026 (v145):

```powershell
$env:VisualStudioVersion = "18.0"
$msbuild = "C:\Program Files\Microsoft Visual Studio\18\Professional\MSBuild\Current\Bin\MSBuild.exe"

&$msbuild "<repo>\QuantLibXL\QuantLibXL_basic.sln" `
    /p:Configuration="Release (static runtime)" /p:Platform=x64 /m /nologo
```

For VS 2022 (v143), use that installation's MSBuild and pass
`VisualStudioVersion=17.0` so that `QuantLib.props` selects the v143 toolset
instead of v145:

```powershell
$env:VisualStudioVersion = "17.0"
$msbuild = "C:\Program Files\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe"

&$msbuild "<repo>\QuantLibXL\QuantLibXL_basic.sln" `
    /p:Configuration="Release (static runtime)" /p:Platform=x64 `
    /p:VisualStudioVersion=17.0 /m /nologo
```

Replace `<repo>` with the full path of your clone (the folder that contains
`QuantLibXL`), and the `Professional` path segment with your Visual Studio
edition. Configuration names with spaces (e.g. `"Release (static runtime)"`)
must be quoted. The `/m` flag enables parallel compilation. As a rough guide,
incremental dynamic-runtime builds complete in about a minute, while a clean
static-runtime build can take far longer:

| Configuration | Basic | Full |
|---|---|---|
| Release / Debug | ~30 s (incremental) | ~1 min (incremental) |
| Release (static) / Debug (static) | ~25 min (clean) | ~45 min (clean) |

Static-runtime clean builds are slow because QuantLib and QuantExt must be
recompiled from scratch for the new runtime library setting.

---

## 6 Output

On success the add-in is written to `QuantLibXL\xll\`. The file name encodes the
platform toolset, the platform, the runtime variant and the version. The table
below shows the names for a **VS 2026 (v145)** build; the toolset tag reflects
whichever Visual Studio version you built with (e.g. `v143` for VS 2022):

| Configuration | Platform | Output file |
|---|---|---|
| `Release (static runtime)` | x64 | `QuantLibXL-v145-x64-mt-s-1_42_1.xll` |
| `Debug (static runtime)`   | x64 | `QuantLibXL-v145-x64-mt-sgd-1_42_1.xll` |
| `Release`                  | x64 | `QuantLibXL-v145-x64-mt-1_42_1.xll` |
| `Debug`                    | x64 | `QuantLibXL-v145-x64-mt-gd-1_42_1.xll` |
| `Release (static runtime)` | Win32 | `QuantLibXL-v145-mt-s-1_42_1.xll` |
| `Debug (static runtime)`   | Win32 | `QuantLibXL-v145-mt-sgd-1_42_1.xll` |
| `Release`                  | Win32 | `QuantLibXL-v145-mt-1_42_1.xll` |
| `Debug`                    | Win32 | `QuantLibXL-v145-mt-gd-1_42_1.xll` |

Because the toolset tag is part of the name, building with VS 2022 produces
separate (v143-tagged) XLL files that coexist with the VS 2026 (v145-tagged)
builds in the same `xll\` directory.

The QuantLib and QuantExt static libraries (`ore\QuantLib\lib\QuantLib-*.lib`,
`QuantExt\lib\QuantExt-*.lib`) do **not** include a toolset tag in their file
names (the ObjectHandler, xlsdk and QuantLibObjects libraries do). A v143 build
therefore overwrites the v145 QuantLib / QuantExt libraries and vice versa. This
is harmless provided both toolset versions are not built in an interleaved
fashion; build all configurations for one toolset before switching to the other.

The Basic and Full builds share the same output file names and overwrite each
other. Build Full only when the gensrc metadata has changed; use Basic
otherwise.

---

## 7 Troubleshooting

**`error C1083: Cannot open include file: 'boost/config.hpp'`** in the
QuantExt, ObjectHandler, QuantLibAddin or QuantLibXL projects (while QuantLib
itself compiles). `ObjectHandler\boost.props` is missing or its include path is
wrong, so the Boost headers are not on the include path for those projects.
Re-check section 4.2: the file must be named `boost.props`, sit in the
`ObjectHandler` directory, and its `AdditionalIncludeDirectories` must point at
the folder that contains the `boost\` sub-directory.

**`error MSB4019: The imported project "...\ore\QuantLib\MSVC\quantlib.x64.user.props"
was not found`** (or `quantlib.Win32.user.props`) before compilation starts.
The QuantLib Boost sheet for the platform you are building is missing. Create
it as described in section 4.1.

**`error LNK1104: cannot open file 'libboost_...lib'`** at the link stage. The
Boost library directory is missing or wrong, or the auto-linked library name
(which encodes the toolset, e.g. `vc143`) is not present in that directory. Fix
`AdditionalLibraryDirectories` in `ObjectHandler\boost.props` (and the
`LibraryPath` in the QuantLib `MSVC` sheets), or provide a Boost build whose
toolset matches - see section 2.2.

### 7.1 Known issue: mspdbsrv PDB file lock

**Symptom:** A Debug-configuration build fails with `MSB3027: Could not copy
"...\build\...\Foo.pdb" to "...\lib\Foo.pdb" - being used by another
process`.

**Root cause:** `mspdbsrv.exe` (the MSVC PDB server, spawned by `cl.exe /MP`
to serialise concurrent writes from parallel compiler processes) keeps the PDB
file **open after compilation finishes**. It lingers for reuse by incremental
builds, holding an exclusive write handle on the PDB that lives in the build
intermediate directory (`IntDir`). MSBuild's post-build step tries to copy
that file to the output (`OutDir` / `lib\`), but mspdbsrv's handle prevents
it.

**Fix (applied):** The `<ProgramDataBaseFileName>` for the Debug configurations
of the `QuantLibAddin\QuantLibObjects*.vcxproj` projects (and for
`QuantExt\QuantExt.vcxproj`) is set to `$(OutDir)$(TargetName).pdb` - that is,
the final `lib\` path - rather than the intermediate `build\` directory.
mspdbsrv writes the PDB directly to its final destination; there is no
post-build copy step, so the lock is irrelevant.

This means the `lib\` PDB is held open by mspdbsrv while the build is
running, but it is already in the right place. Subsequent builds can
overwrite it once mspdbsrv has finished with it (which happens naturally
before the next compilation begins).

---

## 8 Load the add-in in Excel

1. Open Excel.
2. Go to **File > Options > Add-ins**.
3. Set **Manage** to **Excel Add-ins** and click **Go**.
4. Click **Browse**, navigate to the `.xll` produced in section 6, and click
   **OK**.

Alternatively, drag and drop the `.xll` onto an open Excel window.

## 9 Load a sample workbook

With the add-in loaded, open one of the sample workbooks to confirm the
functions are available and to see the add-in in action. The best ones to start
with are:

```
QuantLibXL\StandaloneExamples\Analytics\YieldCurveBootstrapping.xlsx
QuantLibXL\StandaloneExamples\Analytics\InterestRateDerivatives.xlsx
```

Open one of these workbooks in the same Excel instance that has the add-in
loaded, then recalculate (`Ctrl+Alt+F9`) to evaluate the QuantLib functions.
