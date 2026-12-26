# Binary Search Tree

A template-based binary search tree (BST) implementation using dynamically allocated nodes.

## Features

- Insert values into the BST; duplicate values are ignored.
- Search for a value iteratively.
- Find the minimum and maximum values.
- Delete nodes in all four cases:
  - Leaf node.
  - Node with only a right child.
  - Node with only a left child.
  - Node with two children (using the inorder successor).
- Print the tree in inorder traversal.
- Recursively release all allocated nodes.

## Build and run

The template definitions and demonstration `main` are kept in `two_branch_tree.cpp`, so compile this file as one translation unit:

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic two_branch_tree.cpp -o bst
./bst
```

## Expected output

```text
Inorder: 20 30 40 50 60 70 80
Minimum: 20
Maximum: 80
Find 40: found
After deletion: 40 60 70 80
```

## Complexity

Let `h` be the height of the tree:

| Operation | Time |
|---|---:|
| Insert | O(h) |
| Search | O(h) |
| Find minimum / maximum | O(h) |
| Delete | O(h) |
| Inorder traversal | O(n) |
| Destroy | O(n) |

For a balanced BST, `h = O(log n)`; for a severely skewed BST, `h = O(n)`.

## Notes

- The implementation uses raw pointers for data-structure practice.
- Always call `destroy(root)` when the tree is no longer needed.
- The current implementation is an ordinary BST, not a self-balancing tree.
