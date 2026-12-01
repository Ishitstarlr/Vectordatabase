# VectorForge

VectorForge is a small in-memory vector search engine written in C++17. It stores fixed-dimension floating-point vectors, compares them with selectable distance metrics, returns the closest top-K matches, and restores its data from an append-only change log after restart.

## Features

- Store vectors under unique string IDs.
- Reject empty IDs, empty vectors, non-finite values, and vectors with the wrong dimension.
- Update a stored vector when an existing ID is inserted again; delete records by ID.
- Select `l2`, `cosine`, or `dot` at runtime.
- Return top-K results in ascending score order. Dot-product distance is the negative dot product, so lower scores always rank first.
- Append insert/delete records with increasing sequence numbers and flush them before changing memory.
- Replay the log at startup, preserving IDs and floating-point values.
- Use RAII for file closure and prevent accidental copying of the log and engine.

Cosine distance is undefined for a zero vector. The metric throws `std::invalid_argument` for zero vectors or mismatched dimensions. Invalid records return `false`; invalid queries and unknown metric names report errors.

## Design

| Component | Responsibility |
| --- | --- |
| `VectorRecord` | Groups one ID and its float values. |
| `VectorStore` | Validates, inserts, updates, deletes, and exposes stored records. |
| `DistanceMetric` | Defines the common scoring interface; concrete classes implement L2, cosine, and dot-product distance. |
| `VectorSearcher` | Scores records through the interface, sorts them, and returns top-K results. |
| `ChangeLog` | Appends sequenced changes, flushes writes, and replays records on startup. |
| `VectorEngine` | Coordinates storage, the selected metric, search, and persistence. |

The demo program uses a two-dimensional sample dataset. The engine API accepts any positive dimension.

## Requirements

- CMake 3.16 or newer
- A C++17 compiler

On macOS, Apple Command Line Tools provide the compiler used by CMake.

## Build

Run these commands from the project root:

```sh
cmake -S . -B build
cmake --build build
```

## Run the demo

The first argument selects the metric and defaults to `l2`. The optional second argument chooses the log file path; by default, the program uses `vectorforge.log` in the current directory.

```sh
./build/vectorforge
./build/vectorforge cosine
./build/vectorforge dot /tmp/vectorforge-demo.log
```

The demo replays its log, inserts or updates three sample IDs, then prints the two closest matches to `[1, 2]`. Running it again with the same log first recovers the previous state. The sample inserts are upserts, so they keep the same three IDs in the store.

## Run checks

```sh
ctest --test-dir build --output-on-failure
```

The checks cover metric results and invalid inputs, storage validation and updates, top-K ordering, log sequencing, recovery after restart, IDs containing spaces, and the non-copyable persistence/engine objects.

## Project layout

```text
include/vectorforge/   Public declarations
src/                   Implementations and demo entry point
tests/                 Automated checks
CMakeLists.txt         C++17 build configuration
```
