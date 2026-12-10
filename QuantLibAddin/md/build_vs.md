
# Build QuantLibAddin from a git clone using Visual Studio solution files

This document explains how to build QuantLibAddin - the QuantLib wrapper layer
(`QuantLibObjects`) and its C++ add-in and client demos - from a **git clone**,
using the hand-maintained Visual Studio solution file.

QuantLibAddin is normally built as a prerequisite of QuantLibXL. If your goal is
the QuantLibXL Excel add-in, follow [../../QuantLibXL/md/build_vs.md](../../QuantLibXL/md/build_vs.md) instead - it
builds QuantLibAddin for you as part of the dependency chain. Use this document
when you want to build or test the QuantLibAddin layer (or its C++ clients) on
its own.

For other options:

- To download a compiled QuantLibXL XLL, see
  <https://www.quantlib.org/quantlibxl/installation.html>.
- To compile various flavors of QuantLibAddin (including the QuantLibXL XLL) from
  an official release of source code (zip files / tarballs), see
  <https://www.quantlib.org/quantlibaddin/tutorials.html>.

---

## 1 The solution file

One solution file is provided:

| Solution file | Description |
|---|---|
| `QuantLibAddin\QuantLibAddin.sln` | Compiles QuantLib, the `QuantLibObjects` wrapper library, the C++ add-in (`AddinCpp`) and the C++ client demos (`ClientCppDemo`, `ClientCppInstrumentIn`, `ClientCppSwapOut`). |

The solution includes the `ohgensrc` and `qlgensrc` code-generation projects,
which run gensrc (a Python 3 script) to regenerate auto-generated source before
compilation. See section 2.3 for the Python prerequisite.

Because this solution **compiles QuantLib itself**, you must configure Boost for
QuantLib as well as for the add-in layer - see section 4.

---

## 2 Prerequisites

### 2.1 Visual Studio

Any recent version of Visual Studio with the **"Desktop development with C++"**
workload installed will work. The platform toolset is selected automatically by
`ore\QuantLib\QuantLib.props` from the `VisualStudioVersion` of the Visual Studio
instance that opens the solution:

| Visual Studio | `VisualStudioVersion` | Platform toolset |
|---|---|---|
| VS 2017 (v15) | 15.0 | v141 |
| VS 2019 (v16) | 16.0 | v142 |
| VS 2022 (v17) | 17.0 | v143 |
| VS 2026 (v18) | 18.0 | v145 |

No action is required: open the solution in any of these versions and the
correct toolset is selected for you.

### 2.2 Boost

QuantLib and QuantLibAddin both depend on Boost. You need the **compiled** Boost
libraries, not just the headers. Building Boost is outside the scope of this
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

How Boost is wired into the build is described in section 4 - because this
solution builds QuantLib, there are **two** configuration points to set up.

> **Boost library / toolset compatibility.** QuantLib and Boost use Boost's
> *auto-linking*: the name of the `.lib` it asks for encodes a compiler toolset
> (e.g. `libboost_*-vc143-mt-s-x64-1_83.lib`). The toolset tag in the library
> name must be one that your Boost build provides. Boost binaries are generally
> forward-compatible across adjacent MSVC toolsets (for example a `vc143` build
> links successfully from VS 2026 / v145), but if you ever see an
> `LNK1104: cannot open file 'libboost_...'` error it means the auto-linked
> library name does not exist in your `AdditionalLibraryDirectories`; provide a
> Boost build whose toolset tag matches, or add the correct directory.

### 2.3 Python 3

The `ohgensrc` and `qlgensrc` projects run gensrc, which is a Python 3 script.
Install Python 3 and make sure `python` is on the `PATH` (i.e. `python
--version` works from a command prompt). See <https://www.python.org/>.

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

---

## 3 Acquire the source code

The solution file refers to the prerequisite projects using **relative paths**,
so the directory layout matters. After cloning you must end up with this layout
(`QuantLibAddin` is the repository root - you may name the outer folder anything
you like):

```
QuantLibAddin\
  gensrc\         (code-generation framework)
  ObjectHandler\
  ore\            (git submodule: ore\QuantLib and ore\QuantExt)
  QuantExt\       (Visual Studio project for ore\QuantExt)
  QuantLibAddin\
```

### 3.1 Clone the main repository

`ObjectHandler` and `QuantLibAddin` are contained in the main repository. Clone
it:

```
git clone <repo-host>/<owner>/QuantLibAddIn.git
```

This creates the `QuantLibAddin` folder containing the sub-projects above.

### 3.2 Initialise the ore submodule

QuantLib and QuantExt come from the `ore` git submodule, the same as the cmake
build:

```
cd QuantLibAddin
git submodule update --init ore
```

The solutions build `ore\QuantLib\QuantLib.vcxproj` (shipped by ORE) and
`QuantExt\QuantExt.vcxproj`. ORE does not ship a Visual Studio project for
QuantExt, so `QuantExt.vcxproj` is generated from the source lists in
`ore\QuantExt\qle\CMakeLists.txt` by `QuantExt\generate_vcxproj.ps1`. After
updating the `ore` submodule, regenerate it and commit the result:

```
powershell -NoProfile -File QuantExt\generate_vcxproj.ps1
```

A pre-build step (`QuantExt\gitversion.ps1`) writes `qle\gitversion.hpp` (the
ORE commit hash) into the intermediate directory. The QuantExt libraries are
written to `QuantExt\lib` and are named as `qle\auto_link.hpp` expects (e.g.
`QuantExt-x64-mt-s.lib`); the QuantLibObjects projects define
`QLA_AUTOLINK_QUANTEXT` so that QuantExt is linked automatically.

The source lists of the add-in projects (`QuantLibAddin\QuantLibObjects*.vcxproj`
and `QuantLibAddin\Addins\Cpp\AddinCpp.vcxproj`) are maintained by hand and must
match the cmake source lists in `QuantLibAddin\CMakeLists.txt`; when gensrc
produces a new category of functions, add the generated `.cpp` files to both.

After this step the layout in section 3 should be in place.

---

## 4 Configure Boost (required)

There are **two** machine-local Boost configuration points, because this
solution builds two layers: QuantLib (the lowest layer) configures Boost for
itself, and ObjectHandler / QuantLibAddin share a separate sheet. Neither file
is part of the clone - you create both by hand. `ObjectHandler\boost.props` is
git-ignored. The QuantLib sheets live inside the `ore` submodule, where they are
untracked (they show up as untracked content in `git status`).

| Layer | File you create | Used by |
|---|---|---|
| QuantLib | `ore\QuantLib\MSVC\quantlib.x64.user.props` and/or `quantlib.Win32.user.props` (one per platform you build) | QuantLib only |
| Add-in stack | `ObjectHandler\boost.props` | ObjectHandler, QuantLibAddin |

The add-in sheet lives under `ObjectHandler` (not at the repository root) on
purpose: QuantLibAddin already depends on ObjectHandler, so importing
`..\ObjectHandler\boost.props` introduces no new cross-project dependency. No
project references the repository root, and QuantLib - which sits below
ObjectHandler - never references it either.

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

### 4.2 Configure Boost for ObjectHandler and QuantLibAddin

These projects do **not** import the QuantLib `MSVC` sheets. They each import
`ObjectHandler\boost.props` instead (the import is already present in the project
files, using a relative path such as `..\ObjectHandler\boost.props`). If this
file is missing the build fails with a compile error in the first project that
includes a Boost header, for example:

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
  compiled `.lib` files. Boost auto-linking selects the correct `.lib` from that
  directory, so you do not list individual libraries. The path is split per
  platform; fill in the `Win32` block only if you build Win32.
- The projects set `<LanguageStandard>stdcpp20</LanguageStandard>` themselves
  (C++20 is the minimum, the same as ORE), so `boost.props` does not need to set a
  language standard.

> **Tip.** The Boost paths in `ObjectHandler\boost.props` and in the QuantLib
> `MSVC` sheets normally point at the same Boost build. Keeping them in step
> avoids mixing two different Boost versions into one binary.

---

## 5 Build QuantLibAddin

1. Open `QuantLibAddin\QuantLibAddin.sln` in Visual Studio.
2. On the toolbar, choose the **solution configuration** and **platform**. The
   solution provides these configurations for **x64** and **Win32**:

   | Configuration | Runtime | Output produced |
   |---|---|---|
   | `Release` | dynamic (`/MD`) | release libraries, dynamic CRT |
   | `Debug` | dynamic (`/MDd`) | debug libraries, dynamic CRT |
   | `Release (static runtime)` | static (`/MT`) | release libraries, static CRT |
   | `Debug (static runtime)` | static (`/MTd`) | debug libraries, static CRT |

   Choose the configuration that matches how you intend to consume the output.
   When QuantLibAddin is built as part of QuantLibXL, the static-runtime x64
   configurations are the usual choice for distribution.
3. Select **Build > Build Solution** (`Ctrl+Shift+B`).

The `ohgensrc` and `qlgensrc` projects run first and regenerate the source code;
QuantLib, `QuantLibObjects` and the C++ add-in / client demos then compile in
dependency order.

---

## 6 Output

On success the QuantLibAddin wrapper library is written to `QuantLibAddin\lib\`.
The file name encodes the platform toolset, the platform, the runtime variant
and the version. The table below shows the name for a **VS 2026 (v145)**,
**Release (static runtime)**, **x64** build; the toolset tag reflects whichever
Visual Studio version you built with (e.g. `v143` for VS 2022):

| Component | Output file |
|---|---|
| QuantLibAddin wrapper library | `QuantLibAddin\lib\QuantLibObjects-v145-x64-mt-s-1_42_1.lib` |

The C++ add-in (`AddinCpp`) and the client demos (`ClientCppDemo`,
`ClientCppInstrumentIn`, `ClientCppSwapOut`) are also produced; they link against
`QuantLibObjects` and exercise the wrapper from plain C++.

---

## 7 Troubleshooting

**`error C1083: Cannot open include file: 'boost/config.hpp'`** in the
ObjectHandler or QuantLibAddin projects (while QuantLib itself compiles).
`ObjectHandler\boost.props` is missing or its include path is wrong. Re-check
section 4.2: the file must be named `boost.props`, sit in the `ObjectHandler`
directory, and its `AdditionalIncludeDirectories` must point at the folder that
contains the `boost\` sub-directory.

**`error MSB4019: The imported project "...\ore\QuantLib\MSVC\quantlib.x64.user.props"
was not found`** (or `quantlib.Win32.user.props`) before compilation starts.
The QuantLib Boost sheet for the platform you are building is missing. Create
it as described in section 4.1. If instead the missing file is
`...\ore\QuantLib\QuantLib.props`, the `QuantLib` folder itself is missing or
not initialised - see section 3.2.

**`error LNK1104: cannot open file 'libboost_...lib'`** at the link stage. The
Boost library directory is missing or wrong, or the auto-linked library name
(which encodes the toolset, e.g. `vc143`) is not present in that directory. Fix
`AdditionalLibraryDirectories` in `ObjectHandler\boost.props` (and the
`LibraryPath` in the QuantLib `MSVC` sheets), or provide a Boost build whose
toolset matches - see section 2.2.

---

## 8 Verify the build

`QuantLibObjects` is a static library, so the most direct way to confirm the
build is to run one of the bundled C++ clients, which link against it:

- `ClientCppDemo` - exercises a cross-section of the wrapped QuantLib objects.
- `ClientCppInstrumentIn` / `ClientCppSwapOut` - smaller, focused examples.

Build the solution, then run `ClientCppDemo` (set it as the startup project, or
launch the produced executable from its `bin` directory). If it runs to
completion and prints its results without error, the QuantLibAddin layer is good
and ready to be consumed by QuantLibXL.

