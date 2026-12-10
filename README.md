
# QuantLibAddin

This repo contains source code and examples for the QuantLibXL, QuantLibAddin, ObjectHandler, and gensrc projects.

## Documentation

The four projects are documented at the links below:

https://www.quantlibxl.org  
https://www.quantlibaddin.org  
https://www.objecthandler.org  
https://www.gensrc.org  

Compiled XLLs, example spreadsheets, and documentation are available for download at this link:

https://github.com/eehlers/QuantLibAddIn/releases/tag/v1.42.1

Below are instructions for building QuantLibXL (and other incarnations of QuantLibAddin) from source code.

NB: QuantLibAddin depends on ORE (Open Source Risk Engine), which is included as the git submodule `ore`.  QuantLib is taken not from the official QuantLib repo but from the ORE fork of QuantLib, which is a nested submodule of ORE (`ore/QuantLib`).  This release uses ORE v1.8.18.0 as published in https://github.com/eehlers/Engine (tag `v1.8.18.0-qla1.42.1`, identical to ORE v1.8.18.0 except that its QuantLib submodule points to https://github.com/eehlers/QuantLib), so everything can be built from the eehlers repositories alone.  QuantExt is taken from `ore/QuantExt`.

## Repository references

Throughout this documentation:

- `<repo-host>` refers to the host serving the repository you are currently reading (for example, the site you cloned this repository from).
- `<owner>` refers to the owner of the repository you are currently reading.  For example, if you are reading this in the repository at `<repo-host>/<owner>/QuantLibAddIn`, then use that same `<owner>` for the companion `QuantLib` repository.  If you fork the project, `<owner>` becomes your own account name.


## Building using GitHub Actions

- Fork <owner>/QuantLibAddIn.  There is no need to fork QuantLib or ORE: the workflow fetches the `ore` submodule (and its nested QuantLib submodule) from the ORE repository given by input `ore_url`, by default https://github.com/eehlers/Engine.git, at the commit pinned in this repository (or at the ref given in input `ore_ref`)
- In your copy of QuantLibAddin, under Actions, run "Build QuantLibXL XLL"
- If all goes well, the job should produce a zip file containing compiled XLLs and example spreadsheets

## Building from a git clone

There are two ways to build the projects:
1) Using Visual Studio solution files, which are maintained manually
2) Using cmake

### Building from Visual Studio solution files

Here are the instructions to build the various projects from Visual Studio solution files:

- QuantLibXL (including QuantLibAddin and ObjectHandler): [./QuantLibXL/md/build_vs.md](./QuantLibXL/md/build_vs.md)
- QuantLibAddin (including ObjectHandler): [./QuantLibAddin/md/build_vs.md](./QuantLibAddin/md/build_vs.md)
- ObjectHandler: [./ObjectHandler/md/build_vs.md](./ObjectHandler/md/build_vs.md)

### Building with cmake

There are two ways to build the projects with cmake:

1) Invoke the build from here in the root directory, which configures and builds the whole stack (QuantLib, ObjectHandler, QuantLibAddin, and QuantLibXL) together in a single step: [./QuantLibXL/md/build_cmake.md](./QuantLibXL/md/build_cmake.md#part-a---build-the-whole-stack-from-the-repository-root) (Part A)

2) Build the subprojects individually, as described in their respective documentation. Each subproject builds against the prebuilt prerequisites above it in the dependency chain (gensrc &lt;- ObjectHandler &lt;- QuantLibAddin &lt;- QuantLibXL):

   - ObjectHandler: [./ObjectHandler/md/build_cmake.md](./ObjectHandler/md/build_cmake.md)
   - QuantLibAddin (against prebuilt QuantLib and ObjectHandler): [./QuantLibAddin/md/build_cmake.md](./QuantLibAddin/md/build_cmake.md)
   - QuantLibXL (against prebuilt QuantLib, ObjectHandler, and QuantLibAddin): [./QuantLibXL/md/build_cmake.md](./QuantLibXL/md/build_cmake.md#part-b---build-quantlibxl-on-its-own-standalone) (Part B)

