# Build 06: Data Structures and Complexity

## Benchmark Methodology

The benchmarks were performed on my MacBook Pro using the
course-release CMake preset. All four hand-written data
structures were tested with input sizes of 1,000, 10,000,
and 100,000 elements.

Timing was measured using std::chrono::steady_clock.
All results are reported in milliseconds per operation.
Repeated operations were averaged to reduce timing overhead.
Traversal and clear measurements represent the time required
to process the entire structure.

Integer values were used to reduce the influence of complex
data types. The binary search tree was tested using both
balanced and sorted insertion orders.

## 1. InventoryList

InventoryList is a singly linked list that maintains a head
pointer, tail pointer, and element count. Nodes are owned
using smart pointers.

### Predicted Complexity and Measured Results

| Operation | Predicted Big-O | 1,000 (ms) | 10,000 (ms) | 100,000 (ms) |
|---|---|---:|---:|---:|
| Insert | O(1) | 0.000044083 | 0.000036596 | 0.000025340 |
| Find | O(n) | 0.002742500 | 0.022735000 | 0.262900420 |
| Traverse | O(n) | 0.003917000 | 0.026333000 | 0.221500000 |
| Size | O(1) | 0.000003246 | 0.000002411 | 0.000000486 |
| Empty | O(1) | 0.000003054 | 0.000002410 | 0.000000493 |
| Remove | O(n) | 0.002333000 | 0.013750000 | 0.155583000 |
| Clear | O(n) | 0.061750000 | 0.520583000 | 5.067250000 |

### Complexity Explanation

Insertion is O(1) because the tail pointer provides direct
access to the end of the list. Finding and removing an
element are O(n) in the worst case because the list may
need to be searched from beginning to end. Traversal and
clear are O(n) because every node must be visited.
Size and empty are O(1) because the element count is
maintained as elements are added or removed.

Construction is O(1), while destruction is O(n) because
all remaining nodes must be released.

### Analysis and Disagreements

The results generally support the predicted complexities.
Finding the final element increased from 0.002742500 ms
to 0.262900420 ms, approximately 96 times slower when
the input size increased by 100 times.

Insertion, size, and empty became faster as the input
size increased. This does not contradict O(1), since
constant-time operations do not necessarily have identical
execution times. Memory allocation behavior, compiler
optimization, CPU conditions, and measurement overhead
may explain these differences.

Traversal, removal, and clear increased with input size,
although the increases were not exactly proportional.
Memory layout and caching may influence these measurements.

## 2. ActionStack

ActionStack is a linked stack that follows the last-in,
first-out (LIFO) principle. It supports undoing combat
actions in reverse order.

### Predicted Complexity and Measured Results

| Operation | Predicted Big-O | 1,000 (ms) | 10,000 (ms) | 100,000 (ms) |
|---|---|---:|---:|---:|
| Push | O(1) | 0.000043291 | 0.000034983 | 0.000024236 |
| Peek | O(1) | 0.000002837 | 0.000002433 | 0.000001926 |
| Size | O(1) | 0.000002856 | 0.000002411 | 0.000000480 |
| Empty | O(1) | 0.000002835 | 0.000002408 | 0.000000483 |
| Pop | O(1) | 0.000058375 | 0.000044567 | 0.000030908 |
| Clear | O(n) | 0.051791000 | 0.416334000 | 3.329291000 |

### Complexity Explanation

Push and pop are O(1) because they only modify the top
of the stack. Peek directly accesses the top element
without removing it. Size and empty use the maintained
element count, making both operations O(1).

Clear is O(n) because every node must be released.
Undoing k recorded actions requires O(k) stack operations.

Construction is O(1), while destruction is O(n).

### Analysis and Disagreements

Push, pop, peek, size, and empty did not become slower
as the number of elements increased. This supports their
predicted constant-time complexity.

Push and pop were faster at larger input sizes, possibly
because of memory allocator reuse, CPU conditions, and
the effect of averaging operations over larger batches.

Clear increased from 0.051791000 ms to 3.329291000 ms.
Although this is approximately a 64-fold increase rather
than exactly 100-fold, the overall growth is consistent
with linear complexity. Memory deallocation costs and
measurement variability may account for the difference.

## 3. TurnQueue

TurnQueue is a linked queue that follows the first-in,
first-out (FIFO) principle. It maintains front and rear
pointers to manage combat turn order efficiently.

### Predicted Complexity and Measured Results

| Operation | Predicted Big-O | 1,000 (ms) | 10,000 (ms) | 100,000 (ms) |
|---|---|---:|---:|---:|
| Enqueue | O(1) | 0.000048416 | 0.000029033 | 0.000026169 |
| Peek | O(1) | 0.000002870 | 0.000002190 | 0.000000492 |
| Size | O(1) | 0.000002839 | 0.000002141 | 0.000000491 |
| Empty | O(1) | 0.000002836 | 0.000002168 | 0.000000492 |
| Dequeue | O(1) | 0.000067375 | 0.000046462 | 0.000039671 |
| Clear | O(n) | 0.059709000 | 0.499500000 | 4.515791000 |

### Complexity Explanation

Enqueue is O(1) because the rear pointer allows direct
insertion at the end of the queue. Dequeue is O(1)
because removal occurs directly at the front.

Peek, size, and empty are O(1) because they do not
require traversal. Clear is O(n) because all nodes
must be released.

Construction is O(1), while destruction is O(n).

### Analysis and Disagreements

The measured results support the predicted complexities.
Enqueue and dequeue remained inexpensive regardless of
the number of elements stored in the queue.

The constant-time operations became faster at larger
input sizes instead of remaining numerically identical.
This may be caused by memory allocation behavior,
compiler optimization, and changes in CPU performance.

Clear increased from 0.059709000 ms to 4.515791000 ms.
The increase was approximately 76 times for a 100-fold
increase in input size. Although the ratio is not exact,
the overall trend supports O(n) complexity.

## 4. SkillTree

SkillTree is a hand-written binary search tree that
stores key-value pairs. It supports insertion, searching,
recursive in-order traversal, and iterative in-order
traversal using the hand-written ActionStack.

The tree is not self-balancing, so its performance
depends on the order in which keys are inserted.

### Predicted Complexity and Measured Results

| Operation | Predicted Big-O | 1,000 (ms) | 10,000 (ms) | 100,000 (ms) |
|---|---|---:|---:|---:|
| Insert (balanced) | O(log n) | 0.000107583 | 0.000145725 | 0.000104866 |
| Find (balanced) | O(log n) | 0.000012277 | 0.000063002 | 0.000062893 |
| Recursive traversal | O(n) | 0.003541000 | 0.027417000 | 0.241375000 |
| Iterative traversal | O(n) | 0.086875000 | 0.525791000 | 4.963000000 |
| Size | O(1) | 0.000002828 | 0.000000537 | 0.000000487 |
| Empty | O(1) | 0.000002770 | 0.000000556 | 0.000000489 |
| Clear | O(n) | 0.071292000 | 0.633542000 | 5.967459000 |
| Insert (sorted) | O(n) | 0.001224458 | 0.013181987 | 0.126022655 |
| Find (sorted) | O(n) | 0.002525840 | 0.029838330 | 0.265657080 |
| Iterative traversal (sorted) | O(n) | 0.048416000 | 0.295042000 | 2.900500000 |

### Complexity Explanation

Insertion and searching are O(h), where h represents
the height of the tree. A balanced tree has a height
of O(log n), while a degenerate tree can have a height
of O(n).

Sorted insertion creates a degenerate tree because each
new key becomes the right child of the previous key.
This causes the tree to behave similarly to a linked list.

Both recursive and iterative in-order traversal are
O(n) because every node is visited once. Recursive
traversal requires O(h) auxiliary call-stack space,
while iterative traversal requires up to O(h)
auxiliary space for its explicit stack.

Size and empty are O(1). Clear is O(n) because every
node must be released.

Construction is O(1), while destruction is O(n).

Building a balanced tree through insertion requires
O(n log n) time, while building a degenerate tree
through sorted insertion requires O(n^2) time.
The insertion measurements in the table represent
average time per insertion, not total construction time.

### Analysis and Disagreements

Balanced insertion did not consistently increase with
input size. It was slightly faster at 100,000 elements
than at 10,000 elements. Balanced searching also
remained nearly unchanged between the two largest sizes.

These results do not exactly follow the expected
logarithmic growth. However, logarithmic growth is
relatively small, and differences in memory allocation,
caching, compiler optimization, and timing overhead
can obscure the expected pattern.

The sorted insertion and search measurements showed
much clearer linear growth. Sorted searching increased
from 0.002525840 ms to 0.265657080 ms, approximately
105 times slower for a 100-fold increase in input size.

At 100,000 elements, sorted searching was approximately
4,224 times slower than balanced searching in this
benchmark. The sorted search targeted the final key,
while balanced searching used a range of keys.

Another surprising result was that recursive traversal
was significantly faster than iterative traversal.
At 100,000 elements, recursive traversal took
0.241375000 ms, while iterative traversal took
4.963000000 ms, making iterative traversal approximately
20.6 times slower.

Both operations have O(n) time complexity, but the
iterative implementation uses a linked ActionStack.
Allocating and releasing stack nodes introduces
additional overhead compared to recursive function calls.

Iterative traversal of the sorted tree was also faster
than iterative traversal of the balanced tree. Both
visit every node, but differences in tree shape,
memory layout, and traversal behavior may affect
their execution times.

Recursive traversal of the degenerate tree was not
benchmarked separately because its recursion depth
could reach 100,000 calls and cause a stack overflow.
The balanced recursive traversal was measured at
all three input sizes.

## 5. Benchmark Limitations

The results were collected from one benchmark run.
Although several operations were repeated and averaged,
the measurements do not represent medians across
multiple independent trials.

The smallest measurements include loop and accumulator
overhead, which can influence the reported times.
Construction and destruction complexities were analyzed
theoretically rather than timed separately.

Big-O describes how an operation scales as input size
increases. It does not guarantee an exact execution
time or an exact ratio between measurements.

## 6. Conclusion

The benchmark results generally support the predicted
time complexities of all four data structures.

InventoryList provides efficient insertion through its
tail pointer, but searching and removing elements
require linear traversal in the worst case.

ActionStack and TurnQueue maintain constant-time
insertion and removal, making them appropriate for
combat undo history and turn management.

SkillTree demonstrated the importance of tree shape.
Balanced insertion and searching were considerably
faster than operations on a degenerate tree.

The traversal results also demonstrated that two
algorithms with the same Big-O complexity can have
significantly different execution times because of
implementation details and memory management overhead.

Overall, the appropriate data structure depends on
the operations required by the program, rather than
time complexity alone.
