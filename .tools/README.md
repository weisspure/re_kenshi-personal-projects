# Tooling Helpers

These scripts are optional. They are here for AI coding tools, Serena, clangd, and anyone who wants better C++ navigation outside Visual Studio.

They are not required to build the plugins.

## StatModification unit tests

From the repo root:

```cmd
StatModification_Tests\run_tests.bat
```

This builds and runs the `StatModification_Tests` v100 console test project. The project uses Boost.Test from `BOOST_INCLUDE_PATH` in header-only mode, so it does not add a separate test framework binary dependency.

## RaceChange unit tests

From the repo root:

```cmd
RaceChange_Tests\run_tests.bat
```

This builds and runs the `RaceChange_Tests` console project with the modern Visual Studio toolset and vendored Catch2 v3. The test executable is not shipped. Production artifact validation still comes from `RaceChange_Extension\build.bat`, which remains on the v100 toolset.

## Refresh Serena

From the repo root:

```powershell
powershell -ExecutionPolicy Bypass -File .tools\refresh_serena.ps1
```

This regenerates `compile_commands.json`, then runs:

```powershell
.tools\invoke_serena_project_index.ps1
```

The wrapper preserves Serena's exit code and filters known noisy LSP notification warnings such as `Unhandled method 'window/logMessage'`. If Serena is not installed or not on `PATH`, the compile database is still generated before the script reports the missing `serena` command.

## Reindex one solution project

Each `.vcxproj` and `.csproj` folder has its own Serena project and cache under that folder's `.serena` directory. Use the project-specific VS Code tasks when working in one solution project:

- `Reindex Serena: DialogueIdentityProbe`
- `Reindex Serena: RaceChange_Extension`
- `Reindex Serena: RaceChange_Tests`
- `Reindex Serena: SkillIncrease`
- `Reindex Serena: SkillIncrease_FCS`
- `Reindex Serena: StatModification_Extension`
- `Reindex Serena: StatModification_FCS`
- `Reindex Serena: StatModification_Tests`

The equivalent command is:

```powershell
powershell -ExecutionPolicy Bypass -File .tools\invoke_serena_project_index.ps1 -Project <project-folder>
```

Use `Refresh Serena` only when the repo-level compile database also needs regeneration.

The C# FCS folders include small local `.sln` files because Serena's OmniSharp backend requires a solution file in the project root.

## Generate compile_commands.json only

```powershell
powershell -ExecutionPolicy Bypass -File .tools\generate_compile_commands.ps1
```

The generator scans the repo for remaining production-era `*.vcxproj` files, reads their Release x64 include paths and defines, and writes a local `compile_commands.json`. It skips the modern Catch2 `RaceChange_Tests` project so code intelligence does not mix test-only compiler assumptions into the production artifact database.

The generated file is ignored by git because it contains absolute paths. Re-run the script after moving the repo, changing dependency paths, adding C++ files, or deleting projects.

## Dependency path inference

The generator first uses environment variables when they are available:

- `KENSHILIB_DIR`
- `KENSHILIB_DEPS_DIR`
- `BOOST_INCLUDE_PATH`
- `BOOST_ROOT`

If those are missing, it starts from the current repo path and looks for a deps folder next to it:

```text
<some folder>\<repo name>
<some folder>\<repo name>_deps
```

For example, if this repo is at `D:\Modding\KenshiLib_Examples`, the script will try `D:\Modding\KenshiLib_Examples_deps`.

Inside that deps folder it searches for:

- a KenshiLib folder containing `Include` and `Libraries`
- a Boost root folder named `boost_*` containing `boost` and `stage\lib`

It also infers `$(SolutionDir)` as the repo root so local project-to-project include paths resolve correctly.

## Serena MCP and KenshiLib headers

Serena indexes this repo, each solution project folder, and the dependency repo as separate projects. Do not create a root-level `deps` junction just for Serena indexing.

Reindex this repo after broad source changes:

```powershell
serena project index C:\Git\KenshiLib_Personal_Projects
```

Reindex the dependency repo only when dependency headers change:

```powershell
serena project index C:\Git\KenshiLib_Examples_deps
```

This keeps the caches independent, so refreshing `KenshiLib_Examples_deps` or one solution project does not reindex the rest of this repo. clangd uses absolute paths in `compile_commands.json` directly.
