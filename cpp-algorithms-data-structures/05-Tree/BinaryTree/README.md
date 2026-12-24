# Binary Tree

This directory contains two binary-tree representations and the related algorithms:

- **Pointer-based binary tree**: preorder construction, iterative traversals, leaf-node output, height calculation, and recursive destruction.
- **Array-based binary tree**: indexed child links, tree construction, and structural isomorphism checking (left/right children may be swapped).

## Features

### Pointer-based tree

- Build from preorder input; `#` represents a null child.
- Iterative preorder, inorder, postorder, and level-order traversals.
- Output leaf nodes in preorder order.
- Calculate height recursively (postorder) or iteratively (preorder + depth stack).
- Destroy dynamically allocated nodes in postorder.
- Parse whitespace-delimited values for types such as `char`, `int`, and `double`.

### Array-based tree

- Store each node as `data`, `left` child index, and `right` child index.
- Build a tree from indexed records; `-1` represents a missing child.
- Check whether two trees are isomorphic, allowing left/right subtrees to be exchanged at any node.
- Validate node count, child-index ranges, duplicate parents, and root count while reading.

## Build

Requires a C++11-or-later compiler (the example below uses C++17):

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic tree.cpp -o tree
./tree
```

## Run mode 1: pointer-based tree

Choose `1`, then enter a preorder serialization. Example:

```text
1
A B D # # E # # C # F # #
```

The tree is:

```text
        A
       / \\
      B   C
     / \\   \\
    D   E   F
```

Expected traversal results:

| Operation | Result |
|---|---|
| Preorder | A B D E C F |
| Inorder | D B E A C F |
| Postorder | D E B F C A |
| Level order | A B C D E F |
| Leaf nodes | D E F |
| Height (recursive / iterative) | 3 / 3 |

## Run mode 2: array-based tree isomorphism

Choose `2`. For each tree, enter:

1. The number of nodes `n`.
2. Exactly `n` records, each containing `data left-index right-index`.
3. Use `-1` for a missing child; node indices range from `0` to `n-1`.

Example (the second tree swaps the root's left and right subtrees, so the trees are isomorphic):

```text
2
3
A 1 2
B -1 -1
C -1 -1
3
A 2 1
B -1 -1
C -1 -1
```

Output:

```text
Isomorphic
```

## Complexity

For a pointer-based tree with `n` nodes, height `h`, and maximum width `w`:

| Operation | Time | Auxiliary space |
|---|---:|---:|
| Construction | O(n) | O(h) recursive call stack |
| Preorder / inorder / postorder | O(n) | O(h) stack |
| Level order | O(n) | O(w) queue |
| Leaf-node output | O(n) | O(h) stack |
| Height calculation | O(n) | O(h) |
| Destruction | O(n) | O(h) recursive call stack |

For array-based tree construction, time is O(n) and auxiliary space is O(n). Isomorphism checking is O(n1 × n2) in the worst case due to trying both child alignments recursively; typical cases prune quickly when node values differ.

## Notes

- Pointer-tree input must include a `#` marker for every missing child.
- A tree with `n` real nodes has `n + 1` null markers in its full preorder serialization.
- The pointer-based tree owns its dynamically allocated nodes. Do not destroy the same tree more than once.
- Raw pointers are used here for data-structure learning; production code would generally prefer RAII and smart pointers.
- The array-based representation has a fixed capacity of `maxtree = 10`; increase it if larger examples are needed.
