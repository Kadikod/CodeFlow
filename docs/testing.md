# Testing

## Framework

Tests use GoogleTest 1.15.2. CMake downloads it with FetchContent when `CODEFLOW_BUILD_TESTS` is on, which is the default. The test process creates a `QCoreApplication` so the playback controller can run a `QTimer`. It does not open a window.

## Run

```powershell
cmake --preset mingw-debug
cmake --build --preset mingw-debug
ctest --preset mingw-debug --output-on-failure
```

On Windows the test property prepends the Qt bin directory and the MinGW bin directory to `PATH`. Without those DLLs, the test process cannot start.

A single test binary is `build/ninja-debug/codeflow_tests.exe`. GoogleTest filters still work, for example `--gtest_filter=TracePlayerTest.*`.

## What is covered now

Array input:

- The assignment example `42, 17, 8, 99, 31, 54, 12`
- Duplicates `5, 2, 5, 1, 2`
- Surrounding whitespace and the signed 32-bit limits
- Empty input, empty tokens, non-numeric tokens, and values outside the 32-bit range
- One value rejected, 100 values accepted, 101 values rejected
- Random arrays from `std::mt19937`: same seed, same values, bounds 1 to 999, sizes 2 and 100 accepted, sizes 1 and 101 rejected
- Shuffle keeps the same multiset and size

Catalog:

- 10 planned algorithms, 0 marked implemented
- 4 planned structures, 0 marked implemented
- Unique ids and a missing-id lookup

Trace cursor:

- An empty trace does not dereference a bad index
- Next and previous move one snapshot
- Previous restores the earlier snapshot rather than recomputing it
- Restart returns to index 0
- The cursor does not move past either end

Controller:

- Play reaches the last snapshot and stops
- Pause leaves the index unchanged after a later wait
- Play after pause continues, and restart returns to the start
- Replacing the trace while playback is active stops the old timer
- An empty controller ignores play, pause, step, and restart
- A non-positive interval is ignored

Recent algorithms:

- Empty store, invalid records dropped, most-recent order, duplicate ids collapsed
- A malformed settings line is skipped
- Only the eight newest entries are kept

Playback flow:

- Manual next and previous read the same array snapshots the controller holds
- Automatic play ends on the last snapshot
- A second play after restart ends on that same snapshot again

## What is not covered yet

The assignment's sorting, searching, graph, and data-structure tables are not tests yet, because those types are not implemented. Writing them now would only assert the absence of the code.

Also still ahead:

- A widget test that the toolbar and the information panel follow the controller
- Graph editor interactions
- Comparison metrics and the median of five timed runs
- Line coverage. The targets are 90 percent for algorithms, 90 percent for data structures, and 85 percent for the execution engine. Nothing has been measured with gcovr yet. The engine tests above are the start of that 85 percent, not the measurement.

## Result

`ctest --test-dir build/ninja-debug` passed after the Qt and MinGW directories were available to the test process: 1 test process, 0 failures.

## Known bugs

No failure is known in the tests listed above.

The shell has not had an automated UI test. Check the window by launching it: six sections, the empty recent-run message, and a status-bar explanation when Play is pressed with no trace.

## Limitations

Playback tests wait on a real timer, bounded by two seconds. They assert that playback ends on the last index. They do not assert the exact millisecond gap.

GoogleTest's discovery is one CTest entry for the whole binary. A failure still prints the GoogleTest name.
