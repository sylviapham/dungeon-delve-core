# Concept Lab 6 — Two Traversals, One Tree

**Name:** Sylvia Pham    **Date:** December 3, 2026

---

## Step 1 — Get both traversals working.

```bash
cmake --preset course-debug
cmake --build --preset course-debug
./build/course-debug/two_traversals
./build/course-debug/two_traversals_tests
```

Every check in `two_traversals_tests` must say `ok` before you fill in the
rest of this file.

**Test result:** 0 check(s) failed.

**Did your two traversals produce byte-identical output on all five trees,
including the empty tree and the single-node tree?** Yes.

If no, stop here and fix it. Nothing below this line means anything until
the two walks agree, because the comparison you are about to make is
between two implementations of the *same* output.

---

## Step 2 — The measured table.

`./build/course-debug/two_traversals` prints this table. **Copy the numbers
it printed.** Every number in this table is a measurement — the recursive
column comes from `DepthMeter::peak`, the iterative column from
`NodeStack::peak_depth()`. There is nothing here to estimate, and a number
you reasoned out instead of reading off the program is the one thing this
lab will not accept.

| Tree | Nodes | Height | Recursive peak depth | Iterative peak depth |
|:--|--:|--:|--:|--:|
| empty | 0 | 0 | 0 | 0 |
| single | 1 | 1 | 1 | 1 |
| balanced | 15 | 4 | 4 | 4 |
| degenerate (ascending inserts) | 12 | 12 | 12 | 1 |
| descending (descending inserts) | 12 | 12 | 12 | 12 |

**Where did each number come from?** Name the member you read it off and the
line in `traversals.cpp` that maintains it.

*Recursive column:*

The recursive depth comes from `DepthMeter::peak`. The calls to
`meter.enter()` and `meter.leave()` in `traverse_recursive()` track the
current depth and allow the meter to record its maximum.

*Iterative column:*

The iterative depth comes from `NodeStack::peak_depth()`, which returns
the value of `peak_`. The line `if (count_ > peak_) peak_ = count_;`
inside `NodeStack::push()` maintains the maximum stack depth.

---

## Step 3 — The two spines.

`degenerate` and `descending` have the same node count, the same height, and
byte-identical in-order output. One of your two columns is the same in both
rows and the other is not.

**Which column changed, and by how much?**

*My answer:*

The iterative column increased from 1 to 12, a difference of 11.
The recursive column stayed at 12 for both trees.

**Why?** Walk through what your iterative traversal does to each spine, node
by node, for the first three nodes. Not "because of the shape" — say what
gets pushed and when it gets popped.

*On the right spine (degenerate):*

The traversal pushes node 1. Since there is no left child, it immediately
pops and visits node 1 before moving to node 2 on the right. It pushes
and pops node 2 the same way, then repeats the process for node 3.
Only one node is stored on the stack at a time.

*On the left spine (descending):*

The traversal pushes node 12, then follows its left child and pushes
node 11. It continues left and pushes node 10. None of these nodes
are popped yet because the traversal must reach the leftmost node
first. All 12 nodes are eventually pushed before the first pop,
resulting in a peak depth of 12.

---

## Step 4 — The two bounds.

`NodeStack::capacity` is 64. That is a number somebody chose and wrote down.

**What does your iterative traversal do when a tree is deeper than 64?**

*My answer:*

If the traversal needs to store more than 64 nodes at once,
`NodeStack::push()` returns false without changing the stack.
The traversal then returns early, leaving the output incomplete.
A tree deeper than 64 does not necessarily cause this failure,
since a right spine only needs one stack slot at a time.

**What does your recursive traversal do when a tree is deeper than the call
stack?** Do not test this on a lab machine. Say what the failure looks like,
and say what the program can do about it.

*My answer:*

The recursive traversal can cause a stack overflow when it runs
out of call stack space. This can crash the program. The program
cannot reliably recover from a stack overflow, so it should
prevent the problem by limiting recursion depth, balancing the
tree, or using an iterative traversal.

**One of those two failures can be handled by the calling code and one
cannot. Which, and what does the caller get to do about it?**

*My answer:*

The explicit stack failure can be handled because `push()` returns
false when the stack is full. The traversal can detect this failure
and stop safely. To let the engine respond directly, the traversal
could be changed to return a failure status so the caller can report
the problem, retry with a larger stack, or use another approach.
A call stack overflow does not provide the same reliable opportunity
for recovery.

---

## Step 5 — The recommendation. This is the graded artifact.

**Which traversal would you ship in Build 6, and at what tree shape does
your answer change?**

Two things have to be in the answer, and a submission missing either one
loses those marks:

1. **The ship decision, with the cost that drives it.** Not "the iterative
   one is better." Name the number or the failure mode you are buying.
2. **The shape at which it flips, named specifically.** "Deep trees" is not
   an answer — both of your spines are equally deep and the iterative cost
   is not the same on them. Say which shape, and say what the measured
   numbers were on either side of the flip.

A submission claiming one traversal is better in every respect loses the
marks for this section. Each of them is cheaper than the other on one of
the five supplied trees, you have the numbers for all five, and you are
expected to be able to say where the line is.

*My recommendation:*

I would ship the iterative traversal for a bestiary that tends to
grow toward the right. On the ascending spine, it only used one
stack slot compared to 12 recursive frames. It also allows the
program to detect when the explicit stack reaches its capacity
instead of risking an uncontrolled call stack overflow.

*The shape at which it flips:*

My recommendation changes for a descending left spine when the
tree is small and its depth is known to be safe for recursion.
The iterative traversal loses its depth advantage because it
must store every node before visiting the first one. In that
case, I would prefer the simpler recursive implementation.
For an unbounded tree, I would still favor an explicit stack
with proper failure handling.

*The measured numbers either side of it:*

On the ascending right spine, the recursive depth was 12 and
the iterative depth was 1. On the descending left spine, both
depths were 12. The iterative traversal has a clear depth
advantage on the right spine, but that advantage disappears
on the left spine. Both traversals still visit every node
and have O(n) time complexity.

---

## Step 6 — Build 6.

**The bestiary in the engine is currently a `std::vector<MonsterPtr>` that
`find_in_bestiary()` searches linearly. Build 6 turns it into a tree.
Which of your two traversals goes into the engine, and does the tree the
engine builds have the shape that makes that the right choice?**

Look at `build_bestiary()` in `src/dungeon_delve.cpp`. The species go in in
a fixed order that somebody typed. Say whether that order produces a
balanced tree, a spine, or something in between — and what that means for
the traversal you just chose.

*My answer:*

I would use the iterative traversal in Build 6. The species in
build_bestiary() are inserted in a fixed order that is neither
alphabetically ascending nor descending. This produces a tree
somewhere between a balanced tree and a spine when ordered by
species identifier. The iterative traversal is a reasonable
choice because it avoids recursive call stack overflow and
allows stack capacity failures to be detected. However, its
maximum stack depth still depends on the shape of the tree.


---

## What is being graded

| | |
|:--|:--|
| All checks in `two_traversals_tests` pass | required |
| Byte-identical output on all five trees, empty and single-node included | required |
| Step 2 table filled in from the program's output, not reasoned out | required — measured, not estimated |
| The iterative traversal uses your `NodeStack`, no standard-library container | required |
| Step 3 explains the flip node by node | required |
| Step 5 names the shape at which the choice flips | **the graded artifact** — passing tests alone is not |

Submit this file, completed, as directed on the assignment page.
