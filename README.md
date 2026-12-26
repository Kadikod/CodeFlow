# CodeFlow

CodeFlow is a desktop application for learning algorithms and data structures by executing them and inspecting each step. This repository is at milestone 1: the Qt shell, the execution model, and the tests around that model. Sorting, searching, graph algorithms, and the data-structure editors are specified and not implemented yet.

## Features

| Area | In this build |
| --- | --- |
| Main window, dark theme, six sections | Yes |
| Dashboard with planned counts, recent runs, and quick access | Yes |
| Playback toolbar (play, pause, step, restart, speed) | Yes, over an empty trace until an algorithm exists |
| Execution trace, step cursor, and QTimer controller | Yes |
| Array input parser, random fill, and shuffle | Yes, covered by tests, not yet shown in the sorting page |
| Bubble, Selection, Insertion, Merge, and Quick Sort | Not yet |
| Linear Search and Binary Search | Not yet |
| Graph editor, BFS, DFS, Dijkstra | Not yet |
| Stack, circular queue, binary search tree | Not yet |
| Algorithm comparison and benchmarks | Not yet |

The dashboard reports 0 implemented algorithms out of 10 planned, and 0 implemented data structures out of 4 planned. Those numbers come from `algorithmCatalog()` and `structureCatalog()`.

## Technology

- C++20
- Qt 6 Widgets
- CMake and Ninja
- GoogleTest
- Windows 10/11

The algorithm core (`codeflow_core`) does not link Qt. The playback controller links Qt Core. The window links Qt Widgets.

## Install

Install these on Windows:

1. Qt 6 (this machine uses Qt 6.12 with the MinGW kit).
2. The MinGW g++ that shipped with that Qt kit. Do not point CMake at a different g++. A newer system compiler will not link this Qt build.
3. CMake 3.21 or newer.
4. Ninja.

Qt Creator can open this folder as a CMake project. Select the Qt MinGW kit.

## Build

From PowerShell, with the Qt kit on this machine:

```powershell
cmake --preset mingw-debug
cmake --build --preset mingw-debug
```

Release:

```powershell
cmake --preset mingw-release
cmake --build --preset mingw-release
```

The core library can be configured without Qt:

```powershell
cmake --preset core-only
cmake --build --preset core-only
```

The presets hard-code `C:/Qt/6.12.0/mingw_64` and `C:/Qt/Tools/mingw1310_64`. On another computer, configure explicitly:

```powershell
$env:PATH = "C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\Ninja;" + $env:PATH
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug `
  -DCMAKE_PREFIX_PATH="C:\Qt\6.12.0\mingw_64" `
  -DCMAKE_C_COMPILER="C:\Qt\Tools\mingw1310_64\bin\gcc.exe" `
  -DCMAKE_CXX_COMPILER="C:\Qt\Tools\mingw1310_64\bin\g++.exe"
cmake --build build
```

Turn tests off with `-DCODEFLOW_BUILD_TESTS=OFF`. Turn the window off with `-DCODEFLOW_BUILD_UI=OFF`.

## Run

The executable is `build/ninja-debug/CodeFlow.exe`. Qt and MinGW must be on `PATH` or the process will fail to start:

```powershell
$env:PATH = "C:\Qt\6.12.0\mingw_64\bin;C:\Qt\Tools\mingw1310_64\bin;" + $env:PATH
.\build\ninja-debug\CodeFlow.exe
```

The window opens at 1440 by 900 logical pixels and cannot be resized below 1100 by 700. Closing it writes the selected section to the user settings file and does not keep an execution trace, because no algorithm has produced one.

## Tests

```powershell
ctest --preset mingw-debug --output-on-failure
```

GoogleTest is downloaded the first time CMake configures the tests. Details are in [docs/testing.md](docs/testing.md).

## Documentation

- [Architecture](docs/architecture.md)
- [Algorithms](docs/algorithms.md)
- [Testing](docs/testing.md)
- [User guide](docs/user-guide.md)

## Known limitations

- No algorithm or data structure is executable from the window yet.
- Play, next, previous, and restart explain that in the status bar when the trace is empty.
- Screenshots of the finished visualizers do not exist yet. The window is the milestone 1 shell.
- Playback at 25 ms depends on the Windows timer. The delay is the gap between drawn steps, not a complexity measurement.
- Continuous integration installs Qt 6.8.3 with MinGW. Local development on this machine uses Qt 6.12. The source uses the common Qt 6 Widgets API.

## What comes next

Weeks 4 and 5 add the five sorting algorithms and the bar view. Week 6 adds search. Weeks 7 and 8 add the graph editor, BFS, DFS, and Dijkstra. Week 9 adds the stack, circular queue, and binary search tree. Week 10 adds comparison and benchmarks. The execution controller is already the playback path those modules will call.
