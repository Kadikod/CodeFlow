# Algorithms

None of the algorithms below are implemented. The pseudocode and the counter rules are the contract for the later milestones. Complexity is the standard textbook bound for the algorithm as specified here, not a measurement of this program.

Input values for sorting and searching are signed 32-bit integers. Duplicates are preserved. Interactive arrays contain 2 to 100 values. Benchmarks, later, may use larger arrays and will not animate every step.

## Shared counters

A comparison is one value-to-value test. A swap is one exchange of two positions and is not also counted as writes. A write is one assignment into an array slot outside a swap. Running totals are stored on each `ExecutionStep`.

Every sorting trace starts with an `Initial` snapshot of the input. Later snapshots follow one operation each.

## Bubble Sort

Repeatedly compare adjacent values and swap them when they are out of order. Stop early when a pass performs no swaps.

```
procedure bubbleSort(a, ascending):
    n = length(a)
    repeat
        swapped = false
        for i = 0 to n - 2:
            compare a[i] and a[i + 1]
            if they are in the wrong order:
                swap them
                swapped = true
        n = n - 1
    until not swapped
```

| Case | Time | Space |
| --- | --- | --- |
| Best | O(n), already in order, one clean pass | O(1) extra |
| Average | O(n^2) | O(1) extra |
| Worst | O(n^2), reverse order | O(1) extra |

Each adjacent test is one comparison. Each exchange is one swap. The final snapshot marks every index sorted.

## Selection Sort

For each prefix index, find the extreme remaining value and swap it into place. The extreme is the minimum for ascending order and the maximum for descending order.

```
procedure selectionSort(a, ascending):
    for i = 0 to n - 2:
        extreme = i
        for j = i + 1 to n - 1:
            compare a[j] and a[extreme]
            if a[j] should come first:
                extreme = j
        if extreme != i:
            swap a[i] and a[extreme]
        mark i sorted
    mark n - 1 sorted
```

| Case | Time | Space |
| --- | --- | --- |
| Best | O(n^2) | O(1) extra |
| Average | O(n^2) | O(1) extra |
| Worst | O(n^2) | O(1) extra |

The scan comparisons count. The placement counts as a swap only when the extreme index is not already `i`.

## Insertion Sort

The first value starts out sorted. Each later value is the key. Larger values, for ascending order, shift one slot right until the key can be written.

```
procedure insertionSort(a, ascending):
    mark index 0 sorted
    for i = 1 to n - 1:
        key = a[i]
        j = i - 1
        while j >= 0 and a[j] should come after key:
            compare a[j] and key
            a[j + 1] = a[j]
            j = j - 1
        a[j + 1] = key
```

| Case | Time | Space |
| --- | --- | --- |
| Best | O(n), already in order | O(1) extra |
| Average | O(n^2) | O(1) extra |
| Worst | O(n^2) | O(1) extra |

Each key test is a comparison. Each shift is a write. Placing the key is a write. This algorithm records no swaps.

## Merge Sort

Divide until one element remains, then merge sorted runs through an auxiliary buffer. The trace must show each division and each merge, including the auxiliary values.

```
procedure mergeSort(a, left, right, ascending):
    if left >= right:
        return
    mid = left + (right - left) / 2
    mergeSort(a, left, mid, ascending)
    mergeSort(a, mid + 1, right, ascending)
    merge the two runs into an auxiliary buffer
    copy the buffer back into a[left..right]
```

| Case | Time | Space |
| --- | --- | --- |
| Best | O(n log n) | O(n) extra |
| Average | O(n log n) | O(n) extra |
| Worst | O(n log n) | O(n) extra |

Each ordering test inside the merge is a comparison. Each copy into the buffer and each copy back is a write. There are no swaps. Auxiliary positions use the purple role `Auxiliary` while they are the temporary values.

## Quick Sort

The pivot is the last element of the current range. Partition with the Lomuto scheme. Do not substitute another partition.

```
procedure quickSort(a, low, high, ascending):
    if low >= high:
        return
    pivot = a[high]
    i = low - 1
    for j = low to high - 1:
        compare a[j] and pivot
        if a[j] belongs on the pivot's left:
            i = i + 1
            swap a[i] and a[j]
    swap a[i + 1] and a[high]
    quickSort(a, low, i, ascending)
    quickSort(a, i + 2, high, ascending)
```

| Case | Time | Space |
| --- | --- | --- |
| Best | O(n log n) | O(log n) recursion stack |
| Average | O(n log n) | O(log n) recursion stack |
| Worst | O(n^2), unbalanced partitions | O(n) recursion stack |

Highlight the pivot, the value being compared with it, and the partition bounds. Each exchange is a swap, not a write.

## Linear Search

Start at index 0. Compare each value with the target. On a match, mark that index found and stop. If the scan ends, report that the target was not found.

```
procedure linearSearch(a, target):
    for i = 0 to n - 1:
        compare a[i] and target
        if equal:
            return i
    return not found
```

| Case | Time | Space |
| --- | --- | --- |
| Best | O(1), target at index 0 | O(1) extra |
| Average | O(n) | O(1) extra |
| Worst | O(n), missing or at the end | O(1) extra |

Comparisons and iterations are both reported. The iteration count is the number of positions examined.

## Binary Search

The input must already be sorted. The application will not sort it silently. It will warn, offer a Sort Input action, require confirmation, and keep the original values.

The search is iterative and returns the first occurrence when the target is duplicated.

```
procedure binarySearch(a, target):
    require a sorted ascending
    left = 0
    right = n - 1
    answer = not found
    while left <= right:
        mid = left + (right - left) / 2
        compare a[mid] and target
        if a[mid] == target:
            answer = mid
            right = mid - 1
        else if a[mid] < target:
            left = mid + 1
        else:
            right = mid - 1
    return answer
```

| Case | Time | Space |
| --- | --- | --- |
| Best | O(1) | O(1) extra |
| Average | O(log n) | O(1) extra |
| Worst | O(log n) | O(1) extra |

Finding the first occurrence still takes O(log n): after a match, the search continues left. Each middle comparison counts. Each loop is one iteration. Highlight the left bound, the right bound, and the middle. Unsorted input is a rejected request, not a search result.

## Breadth-first search

BFS uses a queue. Adjacent vertices are considered in ascending identifier order so the trace is deterministic.

```
procedure bfs(graph, start):
    mark start discovered
    enqueue start
    while the queue is not empty:
        current = dequeue
        mark current visited
        for each neighbor of current, in ascending id order:
            if neighbor is undiscovered:
                mark neighbor discovered
                enqueue neighbor
```

| Case | Time | Space |
| --- | --- | --- |
| Connected graph | O(V + E) | O(V) for the queue and colors |
| Disconnected graph | The search covers only the start vertex's component | O(V) |

The view shows the current vertex, visited vertices, undiscovered vertices, the queue contents, and the traversal order. Each enqueue and dequeue is its own step.

## Depth-first search

DFS uses an explicit stack, not recursion. Neighbors are pushed in descending identifier order so the next pop is the smallest pending neighbor. That processes adjacent vertices in ascending identifier order.

```
procedure dfs(graph, start):
    push start
    while the stack is not empty:
        current = pop
        if current was already visited:
            continue
        mark current visited
        for each neighbor of current, in descending id order:
            if neighbor is unvisited:
                push neighbor
```

| Case | Time | Space |
| --- | --- | --- |
| Whole traversal | O(V + E) | O(V) for the stack |

The view shows the current vertex, visited vertices, the stack, and the traversal order.

## Dijkstra

Dijkstra uses a min-priority queue of tentative distances. It does not scan every vertex to find the next minimum. Weights are positive integers. Zero and negative weights are rejected before the search starts.

```
procedure dijkstra(graph, start, destination):
    distance[start] = 0
    distance[other] = infinity
    insert start into the priority queue
    while the queue is not empty:
        current = extract the smallest tentative distance
        if current is already finalized:
            continue
        mark current finalized
        if current is destination:
            break
        for each outgoing edge current -> next with weight w:
            alternative = distance[current] + w
            if alternative < distance[next]:
                distance[next] = alternative
                predecessor[next] = current
                insert next into the priority queue
    reconstruct the path by following predecessors from destination
```

| Case | Time | Space |
| --- | --- | --- |
| Binary heap | O((V + E) log V) | O(V) |

The view shows the current vertex, the examined edge, the tentative distance, finalized vertices, the priority queue, and the path discovered so far. If the destination is never finalized, the result says that no path exists. Directed and undirected graphs, and disconnected graphs, are in scope. Undirected edges are stored as two directed adjacency entries of the same weight.

The path is rebuilt from predecessors. The visual layout of the nodes is not used.

## Data structures

These are not sorting algorithms. They are included here so the operation rules have one place.

### Stack

A dynamic array with capacity 20. Push adds at the top. Pop removes the top. Peek reads the top and does not remove it. Pop on an empty stack and push on a full stack are errors. The top block is visually distinct.

### Circular queue

A fixed array of 20 slots. `head` is the front and `tail` is the next free slot. Enqueue writes at `tail` and advances it modulo 20. Dequeue reads at `head` and advances it modulo 20. Size distinguishes empty from full, so the buffer does not waste a slot and does not shift elements. Enqueue on a full queue and dequeue on an empty queue are errors. The drawing shows front, rear, and the wrap.

### Binary search tree

Smaller values go left. Larger values go right. A duplicate insert is rejected.

Delete has three cases. A leaf is unlinked. A node with one child is replaced by that child. A node with two children is replaced by its in-order successor, and the successor is then removed from its original place.

Traversals are in-order, pre-order, and post-order. The view highlights nodes in visit order. The root is distinguishable. New inserts and the search path are highlighted.

### Graph model

An adjacency list. Identifiers are unique. At most 30 vertices. No self-loops. No second edge for the same ordered pair. Weights are positive integers. The editor's x and y positions are not part of this model.
