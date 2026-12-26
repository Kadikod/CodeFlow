# User guide

This build is the CodeFlow shell. You can move through the application and use the playback buttons. You cannot run a sort, a search, or a graph algorithm yet. Pages that are not ready say so.

## Start

Build `CodeFlow.exe` as described in the README, then start it with the Qt MinGW kit on `PATH`. The window opens at 1440 by 900 pixels when the desktop has room for it. On a smaller work area it shrinks so the playback bar stays above the taskbar, and it never goes below 1100 by 700. You can resize it.

The title in the window is CodeFlow. The left column is the section list. The center is the current page. The right column explains that page. The bar along the bottom is the execution control. The status bar is the line under that.

## Move around

Select a section with the mouse or with the keyboard. The list is a normal list: arrow keys move the highlight when it has focus, and Enter activates a button that has focus.

The sections are:

- Dashboard
- Sorting Algorithms
- Searching Algorithms
- Graph Algorithms
- Data Structures
- Algorithm Comparison

The selected section stays highlighted. Choosing another one does not close the program. The last section is restored the next time you open CodeFlow.

The dashboard shows:

- A short description of the application
- How many algorithms and data structures are implemented, and how many are planned
- Recently executed algorithms, or the message that none have been executed
- Quick-access buttons for the other sections

A quick-access button opens that section. A recent algorithm, once one exists, will do the same.

## Playback controls

The buttons are Play, Pause, Previous, Next, and Restart. The speed slider has five stops:

| Label | Delay between steps |
| --- | --- |
| Very slow | 1000 ms |
| Slow | 500 ms |
| Normal | 250 ms |
| Fast | 100 ms |
| Very fast | 25 ms |

The delay is the pause between pictures. It is not how long the algorithm takes to run. Very fast depends on the Windows timer and may be a little slower than 25 ms.

These keys work even when the buttons are not focused:

| Key | Action |
| --- | --- |
| F5 | Play |
| F6 | Pause |
| F7 | Previous |
| F8 | Next |
| F9 | Restart |

Step 0 is the original input. The label `Step 0 / 0` means no trace is loaded. Pressing Play, Next, Previous, or Restart in that state leaves the program where it is and explains that in the status bar.

When a trace exists, Play walks forward until the last step and then stops. Pause keeps the current step. Next and Previous move one step. Previous shows the stored snapshot. It does not run the algorithm again. Restart returns to step 0 and stops playback.

The word Playing or Paused is written on the toolbar. The progress bar repeats the same position.

## Errors

There is no array form in this build, so there is nothing to type yet. The parser that will serve that form rejects empty entries, words, values outside the signed 32-bit range, fewer than 2 numbers, and more than 100 numbers. The message names the problem. It does not start an algorithm.

## Close

Close the window normally. CodeFlow writes the selected section and, later, the recent-algorithm list. It does not write a trace. Closing does not delete those settings.

The settings file is the per-user INI file for the organization CodeFlow and the application CodeFlow, under your AppData directory.
