#include "two_branch_tree.h"

#include <iostream>
using namespace std;

template <typename T>
class tree;

template <typename T>
tree<T>* insert(T elem, tree<T>* root);

template <typename T>
tree<T>* find(T elem, tree<T>* root);

template <typename T>
tree<T>* findmin(tree<T>* root);

template <typename T>
tree<T>* findmax(tree<T>* root);

template <typename T>
tree<T>* m_delete(T elem, tree<T>* root);

template <typename T>
void destroy(tree<T>* root);

template <typename T>
void inorder(tree<T>* root);

template <typename T>
class tree
{
    friend tree<T>* insert<T>(T elem, tree<T>* root);
    friend tree<T>* find<T>(T elem, tree<T>* root);
    friend tree<T>* findmin<T>(tree<T>* root);
    friend tree<T>* findmax<T>(tree<T>* root);
    friend tree<T>* m_delete<T>(T elem, tree<T>* root);
    friend void destroy<T>(tree<T>* root);
    friend void inorder<T>(tree<T>* root);

private:
    T data;
    tree<T>* left;
    tree<T>* right;
};

template <typename T>
tree<T>* insert(T elem, tree<T>* root)
{
    if (root == nullptr)
    {
        root = new tree<T>;
        root->data = elem;
        root->left = nullptr;
        root->right = nullptr;
    }
    else if (elem < root->data)
    {
        root->left = insert(elem, root->left);
    }
    else if (elem > root->data)
    {
        root->right = insert(elem, root->right);
    }
    // Duplicate values are ignored.
    return root;
}

template <typename T>
tree<T>* find(T elem, tree<T>* root)
{
    while (root != nullptr)
    {
        if (elem < root->data)
            root = root->left;
        else if (elem > root->data)
            root = root->right;
        else
            return root;
    }
    return nullptr;
}

template <typename T>
tree<T>* findmin(tree<T>* root)
{
    if (root == nullptr)
        return nullptr;

    while (root->left != nullptr)
        root = root->left;

    return root;
}

template <typename T>
tree<T>* findmax(tree<T>* root)
{
    if (root == nullptr)
        return nullptr;

    while (root->right != nullptr)
        root = root->right;

    return root;
}

template <typename T>
tree<T>* m_delete(T elem, tree<T>* root)
{
    if (root == nullptr)
        return nullptr;

    if (elem < root->data)
    {
        root->left = m_delete(elem, root->left);
    }
    else if (elem > root->data)
    {
        root->right = m_delete(elem, root->right);
    }
    else
    {
        // Case 1: the node is a leaf.
        if (root->left == nullptr && root->right == nullptr)
        {
            delete root;
            return nullptr;
        }
        // Case 2: the node has only a right child.
        else if (root->left == nullptr)
        {
            tree<T>* temp = root->right;
            delete root;
            return temp;
        }
        // Case 3: the node has only a left child.
        else if (root->right == nullptr)
        {
            tree<T>* temp = root->left;
            delete root;
            return temp;
        }
        // Case 4: the node has two children.
        else
        {
            tree<T>* successor = findmin(root->right);
            root->data = successor->data;
            root->right = m_delete(successor->data, root->right);
        }
    }

    return root;
}

template <typename T>
void inorder(tree<T>* root)
{
    if (root == nullptr)
        return;

    inorder(root->left);
    cout << root->data << ' ';
    inorder(root->right);
}

template <typename T>
void destroy(tree<T>* root)
{
    if (root == nullptr)
        return;

    destroy(root->left);
    destroy(root->right);
    delete root;
}

int main()
{
    tree<int>* root = nullptr;

    // Build a BST: 50, 30, 70, 20, 40, 60, 80.
    const int values[] = {50, 30, 70, 20, 40, 60, 80};
    for (int value : values)
        root = insert(value, root);

    cout << "Inorder: ";
    inorder(root);
    cout << '\n';

    tree<int>* minimum = findmin(root);
    tree<int>* maximum = findmax(root);
    cout << "Minimum: " << (minimum ? minimum->data : -1) << '\n';
    cout << "Maximum: " << (maximum ? maximum->data : -1) << '\n';
    cout << "Find 40: " << (find(40, root) ? "found" : "not found") << '\n';

    root = m_delete(20, root); // Delete a leaf.
    root = m_delete(30, root); // Delete a node with one child (after 20 is removed).
    root = m_delete(50, root); // Delete a node with two children.

    cout << "After deletion: ";
    inorder(root);
    cout << '\n';

    destroy(root);
    root = nullptr;
    return 0;
}
