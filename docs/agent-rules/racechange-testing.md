# RaceChange Testing Rules

Use this when adding or moving RaceChange code. Keep root `AGENTS.md` as a router; put testing detail here or in project-local docs.

## Unit-Test Shape

- Mirror source files with focused test files under `RaceChange_Tests/Tests/`.
- Use `RaceChange_Tests/TestSupport/RaceChangeTest.h` as the shared Catch2 include point.
- Group tests with Catch2 `TEST_CASE("FunctionName", "[Module]")`.
- Put each behavior scenario in a clearly named `SECTION`.
- Cover null/missing/empty/invalid inputs before success paths.
- Do not test logging text unless logging behavior itself is the unit.

## Runtime Boundary

Kenshi classes such as `GameData`, `Character`, and `Dialogue` are runtime-owned. Do not construct them directly in unit tests unless a project-local fixture proves that path is safe.

When code needs those classes:

- Move decisions into a pure core file first.
- Keep Kenshi-facing files as thin adapters.
- Unit-test the pure core file.
- Runtime-test the adapter through `RaceChange_Extension/TEST_PLAN.md`.

`FcsDataCore` is the current example: unit tests use `FcsReferenceMap` and `FcsStringMap`, while `FcsData` adapts real `GameData` into those pure structures for diagnostics.

## Build-Chain Boundary

`RaceChange_Tests` is deliberately outside `RaceChange_Extension`.

- `RaceChange_Extension` is the shipped DLL and must stay on the v100 production artifact chain.
- `RaceChange_Tests` is not shipped and may use the modern Visual Studio toolset plus Catch2 v3.
- The test project compiles selected production decision files directly.
- Never add Catch2 headers, test-only compiler flags, or modern test project settings to `RaceChange_Extension.vcxproj`.

## Verification

Run both after RaceChange changes:

```powershell
RaceChange_Tests\run_tests.bat
RaceChange_Extension\build.bat
```

`RaceChange_Tests\run_tests_human.bat` prints the Catch2 test list and scenario report. Use it for review/readability, not as the default agent verification command.

`RaceChange_Tests` intentionally uses a modern compiler and Catch2 v3. Keep that isolated from `RaceChange_Extension`, which must still build as the VS2010/v100 production artifact.

After broad C++ moves or `.vcxproj` edits:

```powershell
powershell -ExecutionPolicy Bypass -File .tools/generate_compile_commands.ps1
```
