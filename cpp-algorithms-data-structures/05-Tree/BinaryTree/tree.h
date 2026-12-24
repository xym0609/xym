#pragma once

#include <iostream>
#include <queue>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <string>

constexpr int maxtree = 10;
constexpr int null = -1;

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

// Build a pointer-based binary tree from preorder tokens; '#' represents nullptr.
template <typename T>
tree<T>* creattree() {
    std::string token;
    if (!(std::cin >> token)) {
        throw std::runtime_error("Unexpected end of input while creating the tree.");
    }
    if (token == "#") return nullptr;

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

template <typename T>
void destroytree(tree<T>* t) {
    if (t == nullptr) return;
    destroytree(t->left);
    destroytree(t->right);
    delete t;
}

template <typename T>
void forwardreadleaves(tree<T>* t) {
    std::stack<tree<T>*> s;
    tree<T>* current = t;
    while (current != nullptr || !s.empty()) {
        while (current != nullptr) {
            s.push(current);
            if (current->left == nullptr && current->right == nullptr)
                std::cout << current->data << '\n';
            current = current->left;
        }
        current = s.top();
        s.pop();
        current = current->right;
    }
}

template <typename T>
int behindreadheight_pass(tree<T>* t) {
    if (t == nullptr) return 0;
    int leftHeight = behindreadheight_pass(t->left);
    int rightHeight = behindreadheight_pass(t->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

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

// Array-based binary tree representation used by the isomorphism exercise.
template <typename T>
struct treenode {
    T data{};
    int left = null;
    int right = null;
};

// Read n records: data, left-child index, right-child index. Return the root index.
template <typename T>
int buildtree(treenode<T> t[]) {
    int n;
    if (!(std::cin >> n)) throw std::runtime_error("Failed to read the number of nodes.");
    if (n < 0 || n > maxtree)
        throw std::invalid_argument("The number of nodes must be between 0 and maxtree.");
    if (n == 0) return null;

    bool hasParent[maxtree] = {};
    for (int i = 0; i < n; ++i) {
        int leftChild, rightChild;
        if (!(std::cin >> t[i].data >> leftChild >> rightChild))
            throw std::runtime_error("Failed to read a node record.");

        const int children[2] = {leftChild, rightChild};
        for (int child : children) {
            if (child != null && (child < 0 || child >= n))
                throw std::invalid_argument("Child index is outside the valid node range.");
        }
        if (leftChild != null && leftChild == rightChild)
            throw std::invalid_argument("A node cannot use the same index as both children.");

        t[i].left = leftChild;
        t[i].right = rightChild;
        if (leftChild != null) {
            if (hasParent[leftChild]) throw std::invalid_argument("A node has more than one parent.");
            hasParent[leftChild] = true;
        }
        if (rightChild != null) {
            if (hasParent[rightChild]) throw std::invalid_argument("A node has more than one parent.");
            hasParent[rightChild] = true;
        }
    }

    int root = null;
    for (int i = 0; i < n; ++i) {
        if (!hasParent[i]) {
            if (root != null) throw std::invalid_argument("The input describes more than one root.");
            root = i;
        }
    }
    if (root == null) throw std::invalid_argument("The input contains no root; a cycle may exist.");
    return root;
}

// Compare two array-based trees; each node may keep or swap its left/right subtrees.
template <typename T>
int isomorphic(int r1, int r2, const treenode<T> t1[], const treenode<T> t2[]) {
    if (r1 == null && r2 == null) return 1;
    if (r1 == null || r2 == null) return 0;
    if (t1[r1].data != t2[r2].data) return 0;

    const bool sameOrder = isomorphic(t1[r1].left, t2[r2].left, t1, t2) &&
                           isomorphic(t1[r1].right, t2[r2].right, t1, t2);
    if (sameOrder) return 1;

    return isomorphic(t1[r1].left, t2[r2].right, t1, t2) &&
           isomorphic(t1[r1].right, t2[r2].left, t1, t2);
}
