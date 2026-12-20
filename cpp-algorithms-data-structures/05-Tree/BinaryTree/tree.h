#pragma once

#include <iostream>
#include <queue>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <string>

template <typename T>
class tree;

template <typename T> tree<T>* creattree();
template <typename T> void forwardread(tree<T>* t);
template <typename T> void betweenread(tree<T>* t);
template <typename T> void behindread(tree<T>* t);
template <typename T> void aspectread(tree<T>* t);
template <typename T> void destroytree(tree<T>* t);
template <typename T> void forwardreadleaves(tree<T>* t);
template <typename T> int behindreadheight_pass(tree<T>* t);
template <typename T> int forwardreadheight(tree<T>* t);

template <typename T>
class tree {
    friend tree<T>* creattree<T>();
    friend void forwardread<T>(tree<T>* t);
    friend void betweenread<T>(tree<T>* t);
    friend void behindread<T>(tree<T>* t);
    friend void aspectread<T>(tree<T>* t);
    friend void destroytree<T>(tree<T>* t);
    friend void forwardreadleaves<T>(tree<T>* t);
    friend int behindreadheight_pass<T>(tree<T>* t);
    friend int forwardreadheight<T>(tree<T>* t);

private:
    T data;
    tree<T>* left;
    tree<T>* right;

    explicit tree(const T& elem) : data(elem), left(nullptr), right(nullptr) {}
};

// Build a binary tree from preorder tokens. '#' represents a null child.
// Values are whitespace-delimited, supporting char, int, double, etc.
template <typename T>
tree<T>* creattree() {
    std::string token;
    if (!(std::cin >> token)) {
        throw std::runtime_error("Unexpected end of input while creating the tree.");
    }
    if (token == "#") {
        return nullptr;
    }

    std::istringstream input(token);
    T data{};
    std::string extra;
    if (!(input >> data) || (input >> extra)) {
        throw std::invalid_argument("Invalid node value: " + token);
    }

    tree<T>* root = new tree<T>(data);
    try {
        root->left = creattree<T>();
        root->right = creattree<T>();
    } catch (...) {
        destroytree(root);
        throw;
    }
    return root;
}

// Preorder: root -> left -> right. O(n) time, O(h) auxiliary space.
template <typename T>
void forwardread(tree<T>* t) {
    std::stack<tree<T>*> s;
    tree<T>* current = t;
    while (current != nullptr || !s.empty()) {
        while (current != nullptr) {
            s.push(current);
            std::cout << current->data << '\n';
            current = current->left;
        }
        current = s.top();
        s.pop();
        current = current->right;
    }
}

// Inorder: left -> root -> right. O(n) time, O(h) auxiliary space.
template <typename T>
void betweenread(tree<T>* t) {
    std::stack<tree<T>*> s;
    tree<T>* current = t;
    while (current != nullptr || !s.empty()) {
        while (current != nullptr) {
            s.push(current);
            current = current->left;
        }
        current = s.top();
        s.pop();
        std::cout << current->data << '\n';
        current = current->right;
    }
}

// Postorder: left -> right -> root. 'pre' records the last visited node.
template <typename T>
void behindread(tree<T>* t) {
    std::stack<tree<T>*> s;
    tree<T>* current = t;
    tree<T>* pre = nullptr;
    while (current != nullptr || !s.empty()) {
        while (current != nullptr) {
            s.push(current);
            current = current->left;
        }
        current = s.top();
        s.pop();
        if (current->right == nullptr || current->right == pre) {
            std::cout << current->data << '\n';
            pre = current;
            current = nullptr;
        } else {
            s.push(current);
            current = current->right;
        }
    }
}

// Level order: breadth-first traversal using a queue. O(n) time, O(w) space.
template <typename T>
void aspectread(tree<T>* t) {
    if (t == nullptr) return;
    std::queue<tree<T>*> q;
    q.push(t);
    while (!q.empty()) {
        tree<T>* current = q.front();
        q.pop();
        std::cout << current->data << '\n';
        if (current->left != nullptr) q.push(current->left);
        if (current->right != nullptr) q.push(current->right);
    }
}

// Release all nodes in postorder.
template <typename T>
void destroytree(tree<T>* t) {
    if (t == nullptr) return;
    destroytree(t->left);
    destroytree(t->right);
    delete t;
}

// Print all leaf nodes in preorder order.
template <typename T>
void forwardreadleaves(tree<T>* t) {
    std::stack<tree<T>*> s;
    tree<T>* current = t;
    while (current != nullptr || !s.empty()) {
        while (current != nullptr) {
            s.push(current);
            if (current->left == nullptr && current->right == nullptr) {
                std::cout << current->data << '\n';
            }
            current = current->left;
        }
        current = s.top();
        s.pop();
        current = current->right;
    }
}

// Recursive postorder height calculation. Empty tree height is 0.
template <typename T>
int behindreadheight_pass(tree<T>* t) {
    if (t == nullptr) return 0;
    int leftHeight = behindreadheight_pass(t->left);
    int rightHeight = behindreadheight_pass(t->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

// Iterative height calculation using preorder traversal and a parallel depth stack.
template <typename T>
int forwardreadheight(tree<T>* t) {
    std::stack<tree<T>*> nodes;
    std::stack<int> depths;
    tree<T>* current = t;
    int maxHeight = 0;
    int currentDepth = 1;

    while (current != nullptr || !nodes.empty()) {
        while (current != nullptr) {
            nodes.push(current);
            depths.push(currentDepth);
            if (currentDepth > maxHeight) maxHeight = currentDepth;
            current = current->left;
            ++currentDepth;
        }
        current = nodes.top();
        nodes.pop();
        currentDepth = depths.top();
        depths.pop();
        current = current->right;
        ++currentDepth;
    }
    return maxHeight;
}
