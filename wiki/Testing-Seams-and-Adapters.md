# Testing Seams and Adapters

Runtime plugins often mix two kinds of code:

- decisions we own
- objects the game owns

Unit tests should focus on the decisions we own. When a decision needs unsafe runtime objects, add a seam.

## Separate Test Projects

Keep test projects outside shipped plugin projects when the production artifact has stricter build requirements than the tests.

This lets the shipped plugin stay on its required compiler/toolset while tests use a framework and compiler that are nicer to write against. The test project should compile the production decision files it needs, not duplicate their logic.

Example:

```text
RaceChange_Extension/     v100 production DLL
RaceChange_Tests/         modern Catch2 test executable
```

The boundary is important:

- production project must not include test framework headers
- test project may use modern compiler flags
- production build remains required verification
- tests should target pure seams and core files where possible

## What a Seam Is

A seam is a small boundary that lets tests call real production logic without constructing hard runtime objects.

In this repo, a good seam usually has:

- pure data structs
- pure functions
- no hooks
- no game allocation
- no logging dependency unless logging is the behavior under test

The runtime adapter then translates game objects into the pure data shape.

## Why Not Test Runtime Objects Directly

Kenshi classes such as `GameData`, `Character`, `Dialogue`, inventory containers, and terrain state are usually owned by the game runtime. A class may compile and still be unsafe to construct in a standalone test executable.

If a unit test needs those objects, ask first:

- Which decision am I trying to prove?
- Can that decision run on plain data?
- Can the runtime-facing function become a thin adapter?

## Pattern

```text
Game/runtime object
  -> adapter file
  -> pure core file
  -> unit tests
```

Example from RaceChange:

```text
GameData
  -> FcsData.cpp
  -> FcsDataCore.cpp
  -> FcsDataTests.cpp
```

`FcsDataCore` is production code. It is built into the plugin. It is not test-only scaffolding. Tests call it directly because it owns the real lookup and diagnostic behavior.

## Adapter Rules

Keep adapters boring:

- copy only fields the core logic needs
- keep null handling explicit
- avoid branching beyond translation and runtime safety checks
- do not duplicate core decisions in the adapter
- cover adapter behavior with runtime/manual tests when real game objects are required

## Core Rules

Keep core logic easy to test:

- use plain C++ data structures
- return explicit results for missing, empty, invalid, and unsupported inputs
- avoid hidden global state
- avoid side effects unless the function exists to perform that side effect
- document hostile-input behavior in tests

## Bad Signs

Refactor before adding more tests if:

- test setup needs a real game singleton
- test setup needs a fake `Character` with many unrelated fields
- a test crashes before calling the function under test
- a mock is mostly proving itself
- the same branch logic exists in both test helper and production code

## Naming

Use names that make production ownership clear:

- `SomethingCore` for pure production decisions
- `SomethingAdapter` only when a file mainly translates runtime objects
- avoid names like `TestSomething` in production source

The goal is not to hide production code from tests. The goal is to make production code small enough that tests can exercise real behavior directly.
