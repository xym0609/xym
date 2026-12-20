# Binary Tree

A template-based binary tree using raw pointers, recursive construction/destruction, iterative traversals, leaf-node output, and two height calculations.

## Features

- Build a binary tree from preorder input; `#` represents a null child.
- Iterative preorder traversal (stack).
- Iterative inorder traversal (stack).
- Iterative postorder traversal (stack + last-visited pointer).
- Level-order traversal (queue).
- Output leaf nodes in preorder order.
- Calculate height recursively using postorder traversal.
- Calculate height iteratively using preorder traversal and a parallel depth stack.
- Destroy the tree recursively in postorder to release dynamically allocated nodes.
- Parse whitespace-delimited values for types such as `char`, `int`, and `double`.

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
       / \
      B   C
     / \   \
    D   E   F
```

Expected results:

| Operation | Result |
|---|---|
| Preorder | A B D E C F |
| Inorder | D B E A C F |
| Postorder | D E B F C A |
| Level order | A B C D E F |
| Leaf nodes | D E F |
| Height (recursive) | 3 |
| Height (iterative) | 3 |

## Complexity

Let `n` be the number of nodes, `h` the tree height, and `w` the maximum width.

| Operation | Time | Auxiliary space |
|---|---:|---:|
| Construction | O(n) | O(h) recursive call stack |
| Preorder | O(n) | O(h) stack |
| Inorder | O(n) | O(h) stack |
| Postorder | O(n) | O(h) stack |
| Level order | O(n) | O(w) queue |
| Leaf-node output | O(n) | O(h) stack |
| Recursive height | O(n) | O(h) recursive call stack |
| Iterative height | O(n) | O(h) stacks |
| Destruction | O(n) | O(h) recursive call stack |

## Notes

- Input must be a complete preorder serialization, including `#` for every missing child. A tree with `n` nodes has `n + 1` null markers.
- The demo uses `char` nodes. The parser also supports tokenized values such as integers and floating-point numbers when instantiated with the corresponding type.
- The tree owns its dynamically allocated nodes. Do not destroy the same tree more than once.
- The current implementation uses raw pointers for learning purposes; a production implementation would generally prefer RAII and smart pointers.
