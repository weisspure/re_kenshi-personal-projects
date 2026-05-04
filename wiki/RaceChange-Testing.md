# RaceChange Testing

RaceChange uses unit tests for pure decisions and manual runtime tests for Kenshi-owned behavior.

## Pattern

- Put test helpers in `RaceChange_Tests/TestSupport/`.
- Put source-mirrored tests in `RaceChange_Tests/Tests/`.
- Keep tests readable: Catch2 test cases describe the function, sections describe the scenario.
- Cover hostile inputs such as null pointers, missing keys, empty collections, wrong action keys, wrong referenced types, and unsupported intent values.
- Avoid testing logs unless the logging unit is the thing under test.

## Separate Build Chains

`RaceChange_Tests` sits outside `RaceChange_Extension` on purpose. The shipped DLL must keep building with the old v100 toolset because Kenshi/RE_Kenshi compatibility depends on that artifact chain. The test executable is not shipped, so it can use a modern compiler and Catch2 v3.

The tests compile selected production `.cpp` files directly, such as `ActionCore.cpp` and `FcsDataCore.cpp`. That proves the production decision code while keeping test-only dependencies and modern compiler flags out of the plugin project.

Always run both chains before claiming safety:

- `RaceChange_Tests\run_tests.bat`
- `RaceChange_Extension\build.bat`

## Runtime Seams

Do not unit-test by constructing Kenshi runtime classes casually. If a function is hard to test because it needs `GameData`, `Character`, `Dialogue`, inventory containers, or terrain/runtime state, split it:

- pure core: owns decisions and failure behavior
- runtime adapter: translates Kenshi objects into the pure core shape
- runtime plan: proves the adapter in game

`FcsDataCore` is the first example. It owns reference lookup and diagnostic string decisions. `FcsData` stays as the `GameData` adapter.

For the general pattern, see [Testing Seams and Adapters](Testing-Seams-and-Adapters).

## Commands

```powershell
RaceChange_Tests\run_tests.bat
RaceChange_Extension\build.bat
```

Use `RaceChange_Tests\run_tests.bat` for quiet pass/fail output. Use `RaceChange_Tests\run_tests_human.bat` when you want to see the Catch2 test list and each scenario outcome.

`RaceChange_Tests` uses Catch2 v3 and a modern Visual Studio toolset. That is allowed because the test executable is not shipped. `RaceChange_Extension\build.bat` remains the production artifact check and must keep using the v100 toolset.

For in-game coverage, follow `RaceChange_Extension/TEST_PLAN.md`.
