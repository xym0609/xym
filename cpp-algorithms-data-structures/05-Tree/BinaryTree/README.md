# Binary Tree

A template-based binary tree implementation using raw pointers, with recursive construction/destruction and four traversal methods.

## Features

- Build a binary tree from preorder input (`#` represents a null child).
- Iterative preorder traversal (stack).
- Iterative inorder traversal (stack).
- Iterative postorder traversal (stack + last-visited pointer).
- Level-order traversal (queue).
- Recursive postorder destruction to release dynamically allocated nodes.
- Node values are parsed from whitespace-delimited tokens, supporting types such as `char`, `int`, and `double`.

## Build and run

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic tree.cpp -o tree
./tree
```

## Example

Input:

```text
A B D # # E # # C # F # #
```

Tree:

```text
        A
       / \\
      B   C
     / \\   \\
    D   E   F
```

Expected traversal sequences:

| Traversal | Result |
|---|---|
| Preorder | A B D E C F |
| Inorder | D B E A C F |
| Postorder | D E B F C A |
| Level order | A B C D E F |

## Complexity

Let `n` be the number of nodes, `h` the tree height, and `w` the maximum width.

| Operation | Time | Auxiliary space |
|---|---:|---:|
| Construction | O(n) | O(h) recursive call stack |
| Preorder | O(n) | O(h) stack |
| Inorder | O(n) | O(h) stack |
| Postorder | O(n) | O(h) stack |
| Level order | O(n) | O(w) queue |
| Destruction | O(n) | O(h) recursive call stack |

## Notes

- Input must be a complete preorder serialization, including `#` for every missing child.
- The demo uses `char` nodes. The parser also accepts values representable by one whitespace-delimited token, such as integers and floating-point values.
- The tree owns its dynamically allocated nodes. Do not destroy the same tree more than once.
