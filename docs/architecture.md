# Architecture

Milestone 1 establishes the window and the execution model. Algorithm classes are named in the tree and documented in [algorithms.md](algorithms.md). They do not contain implementations yet.

## Shape

```mermaid
flowchart TD
    ui["Qt Widgets pages and toolbar"]
    services["RecentAlgorithms"]
    engine["ExecutionController"]
    algorithms["Future algorithm classes"]
    core["codeflow_core"]
    ui --> services
    ui --> engine
    ui --> algorithms
    engine --> core
    algorithms --> core
    services --> core
```

Dependencies point toward `codeflow_core`. That library links neither Qt nor Windows APIs. `ExecutionController` links Qt Core because playback uses `QTimer`. Pages link Qt Widgets. An algorithm class will link only the core.

`cmake --preset core-only` builds `codeflow_core` with `-DCODEFLOW_BUILD_UI=OFF` and `-DCODEFLOW_BUILD_TESTS=OFF`.

## What the window does

`MainWindow` is a `QMainWindow`. It asks for 1440 by 900 logical pixels and refuses to go below 1100 by 700. If the desktop work area is smaller than 1440 by 900, the first show fits the frame inside that work area so the toolbar is not covered by the taskbar. A header shows the CodeFlow name. A `QListWidget` switches a `QStackedWidget`. An information panel describes the selected section. `ExecutionToolbar` sits on the bottom. The status bar reports navigation and playback.

The six sections are `AppSection`: Dashboard, Sorting, Searching, Graph, Data Structures, and Comparison. The selected row is stored in the user INI file. Navigation does not create a new process.

The dashboard reads the catalog for the implemented and planned counts. Recent runs come from `RecentAlgorithms`. The list is empty until some later milestone calls `record()` after a real execution. Quick-access buttons change the stacked page.

Module pages state which week they belong to and that the algorithm is absent. They do not draw a fake sort.

## Execution model

```mermaid
classDiagram
    class ISortAlgorithm {
        <<interface>>
        +name() string_view
        +run(input, order) ExecutionTrace
    }
    class ExecutionTrace {
        +add(step)
        +tryAt(index) ExecutionStep*
    }
    class TracePlayer {
        +reset(trace)
        +next() bool
        +previous() bool
        +restart()
        +current() ExecutionStep*
    }
    class ExecutionController {
        +setTrace(trace)
        +play()
        +pause()
        +nextStep()
        +previousStep()
        +restart()
    }
    class ExecutionStep {
        +operation
        +description
        +array
        +graph
        +tree
    }
    ISortAlgorithm --> ExecutionTrace : will produce
    ExecutionTrace --> ExecutionStep
    TracePlayer --> ExecutionTrace
    ExecutionController --> TracePlayer
```

`BubbleSort` and the other sorts will implement `ISortAlgorithm`. Nothing implements it yet, so the interface cannot drift away from a second copy of the algorithm hidden in a widget.

### Trace convention

Index 0 is the original input. Each later snapshot is one recorded operation. `ExecutionTrace::add()` assigns `stepNumber` from the insertion index, so the number and the position cannot disagree.

The toolbar prints `Step {index} / {last index}`. A trace with an initial snapshot and 150 operations contains 151 snapshots. Restart shows `Step 0 / 150`. The last step shows `Step 150 / 150`. The progress bar uses the same index. Its text is the label, not the color of the chunk.

`tryAt()` returns null for a negative index or an empty trace. Callers do not catch exceptions for a bad index.

`current()` is valid until the next `reset()`. The window copies the strings it needs during `refreshTransport()` and does not keep the pointer.

### Controller

`ExecutionController` owns a `TracePlayer` and a `QTimer`. It does not include a sorting header.

- `play()` starts the timer unless the trace is empty, already finished, or already playing.
- Each timeout moves exactly one step.
- Landing on the last snapshot stops the timer and emits `playbackFinished`.
- `pause()` stops the timer and leaves the index alone.
- `nextStep()` and `previousStep()` move one snapshot while playback is running or stopped.
- `restart()` returns to index 0 and stops the timer.
- `setTrace()` stops the timer before replacing the trace, so a new algorithm cannot keep playing the previous one.
- `setIntervalMs()` ignores non-positive values. The slider sends 1000, 500, 250, 100, or 25.

The timer runs on the GUI thread. The application does not call `sleep` or `std::this_thread::sleep_for` there. The interval is the delay between drawn steps. It is not the algorithm's execution time. Algorithm timing, when it exists, will use `std::chrono::steady_clock` while the trace is built, before playback starts.

Windows may round a 25 ms interval. That limit will be stated in the user guide next to the speed slider, which already says the delay is not the algorithm's runtime.

### How a future algorithm reaches the window

```mermaid
sequenceDiagram
    actor User
    participant Page as SortingPage
    participant Sort as ISortAlgorithm
    participant Trace as ExecutionTrace
    participant Player as ExecutionController
    participant View as ArrayVisualizer
    User->>Page: Start
    Page->>Sort: run(copy of the array, order)
    Sort->>Trace: add initial snapshot, then one step per operation
    Sort-->>Page: trace
    Page->>Player: setTrace(trace)
    Player-->>View: stateChanged
    User->>Player: Play
    loop until the last snapshot
        Player->>Player: next snapshot after the interval
        Player-->>View: stateChanged
    end
    User->>Player: Previous
    Player-->>View: earlier snapshot
```

`ArrayVisualizer` is not written yet. When it is, it will read `ExecutionStep::array` and draw it. It will not compare values or decide swaps. The information panel will show `title` and `description` from the same step, so color is not the only indication of state.

The window already connects toolbar signals to the controller. With an empty trace, the status bar explains why play and step do nothing.

### Backward movement

Sorting will store a full `ArrayState` on every step: the values and an `ElementRole` for each bar. Previous is an index decrement. The renderer does not invert a swap.

Graphs and trees will not copy the whole structure on every tiny operation. Those steps will carry a typed operation, and the player will keep periodic checkpoints in `ExecutionStep::graph` or `ExecutionStep::tree`. Moving backward inside a checkpoint span will replay the reversible commands from that checkpoint. Milestone 1 stores the optional snapshots and does not yet record graph commands. The cost of the sorting choice is about one integer array per step. At the interactive limit of 100 values, even a few thousand steps is a few megabytes. A 30-vertex graph copied on every relaxation would be smaller than that, but a long Dijkstra trace still does not need a full copy every time. Checkpoints keep memory proportional to the number of checkpoints plus the command log, at the cost of a little replay work when stepping backward.

## Patterns

**Strategy.** `ISortAlgorithm` and `ISearchAlgorithm` are the common interfaces. The page will hold the selected implementation and call `run()`. The controller never needs to know which class that was. Graph algorithms will get the same kind of interface once `Graph` exists, so the signature is not invented early and then thrown away.

**Command.** `ExecutionStep` is the command in the history. It names the operation, the affected indices, the explanation, and the state required to show it. The history list, when the sorting page exists, will be this sequence. Choosing an entry will set the player index. Undo for sorting is "show the snapshot". Undo for a graph edit will be a reversible command. Both sit behind the same step type.

**Model and view.** `ArrayState`, `GraphState`, and `TreeState` are plain data. `Graph` coordinates will not be the graph. Vertex positions live on `VertexVisual` for drawing. The adjacency list, when it is written, will not store x and y. Widgets do not implement sorts. `codeflow_core` does not include a Qt header.

## Metric convention

These counters are fields on `ExecutionStep`. They are running totals, not events by themselves.

| Counter | What increments it |
| --- | --- |
| Comparisons | One value-to-value comparison, such as `a[i] > a[j]` or `middle == target`. |
| Swaps | One exchange of the values in two positions. |
| Writes | One assignment into an array slot that is not part of a swap. |

A swap is one swap. It is not also three writes. Merge Sort's copies into the auxiliary buffer and back are writes. Insertion Sort's shifts are writes. The per-algorithm rules are in [algorithms.md](algorithms.md). The comparison page will use the same counters.

## Catalog

`AlgorithmMetadata` is the only list of algorithm names. The dashboard and the tests read it. An algorithm is marked `implemented` only when its translation unit exists and its tests pass. All ten are false in this milestone. The four structures are Stack, Circular Queue, Binary Search Tree, and Graph, also not implemented.

## Ownership

Widgets are children of the window or of the page that creates them. Qt deletes them with the parent. `RecentAlgorithms` is held by `std::unique_ptr` on the dashboard. `ExecutionController` is a child of the window. The core containers use `std::vector`. There is no owning raw pointer and no mutable global. The random engine is passed in by the caller so tests can fix the seed. `RecentAlgorithms` writes an INI file, either the per-user CodeFlow file or a path given to the constructor.

## Layout of the source

| Path | Role |
| --- | --- |
| `app/main.cpp` | Process entry and the style sheet |
| `include/core`, `src/core` | Steps, traces, the cursor, the controller, metadata, array text parsing |
| `include/algorithms` | Strategy interfaces now, algorithm bodies later |
| `include/models` | Snapshot types |
| `include/structures` | Placeholders for Stack, Circular Queue, BST, and Graph |
| `include/services` | `RecentAlgorithms`. `AlgorithmService` and `BenchmarkService` are placeholders |
| `include/ui`, `src/ui` | Window, pages, toolbar |
| `tests` | GoogleTest |
| `resources/styles/codeflow.qss` | Dark theme |

## Deviations from the assignment sketch

- Steps store `std::string`, not `QString`, so the core compiles without Qt. The window converts when it draws text.
- The operation enum adds `Initial` and `Note`. `Initial` marks the original input. `Note` is an explanation that does not change data.
- Types live in namespace `codeflow`.
- The Qt-free cursor is `TracePlayer`. `ExecutionController` is the `QTimer` wrapper around it. Splitting them lets the step tests run without a timer, and the playback tests use `QCoreApplication` rather than a widget.
- Array parsing lives in the core as `parseArrayInput`, `generateRandomArray`, and `shuffleArray`. The sorting page will call them later. The rules match the assignment: comma-separated signed 32-bit values, 2 to 100 of them, duplicates kept, `std::mt19937` for random data in the range 1 to 999.
- The window requests 1440 by 900. When the work area is smaller, the first show fits the frame inside it so the toolbar stays reachable. The minimum remains 1100 by 700.

## Requirement status

| Id | Milestone 1 |
| --- | --- |
| FR-01 | Window, sidebar, stack, information panel, toolbar, status bar, dark theme, size limits |
| FR-02 | Dashboard counts, empty recent list, quick access. Recording happens when an algorithm runs |
| FR-03 | Parser, random fill, and shuffle are implemented and tested. The sorting form is not on screen yet |
| FR-04 to FR-15 | Specified, not implemented |
| FR-16 | Trace, cursor, and controller exist. Algorithms do not produce traces yet |
| FR-17 | Directory layout and the three patterns are in place. Algorithm bodies are still one file each, currently a placeholder |
| FR-18 to FR-20 | Tests cover the core, the controller, recent history, and a playback flow. Algorithm tests are not written because the algorithms are not written |
| FR-22 | CMake builds the app and the tests in Debug and Release presets |
| FR-23 | GitHub Actions workflow builds and tests on Windows |
| FR-24 to FR-27 | These documents |
