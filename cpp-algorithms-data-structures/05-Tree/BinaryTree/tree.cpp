#include "tree.h"

int main() {
    try {
        int mode;
        std::cout << "Choose operation: 1 = pointer-based binary tree, 2 = tree isomorphism\n";
        if (!(std::cin >> mode)) {
            std::cerr << "Invalid operation.\n";
            return 1;
        }

        if (mode == 1) {
            std::cout << "Input preorder sequence ('#' means nullptr):\n";
            tree<char>* t = creattree<char>();

            std::cout << "\nPreorder:\n";
            forwardread(t);
            std::cout << "\nInorder:\n";
            betweenread(t);
            std::cout << "\nPostorder:\n";
            behindread(t);
            std::cout << "\nLevel order:\n";
            aspectread(t);
            std::cout << "\nLeaf nodes (preorder):\n";
            forwardreadleaves(t);
            std::cout << "\nHeight (recursive postorder): " << behindreadheight_pass(t) << '\n';
            std::cout << "Height (iterative preorder): " << forwardreadheight(t) << '\n';

            destroytree(t);
        } else if (mode == 2) {
            treenode<char> t1[maxtree];
            treenode<char> t2[maxtree];
            std::cout << "Input the first tree (n, then n records: data left-index right-index; -1 means null):\n";
            int root1 = buildtree(t1);
            std::cout << "Input the second tree in the same format:\n";
            int root2 = buildtree(t2);
            std::cout << (isomorphic(root1, root2, t1, t2) ? "Isomorphic\n" : "Not isomorphic\n");
        } else {
            std::cerr << "Operation must be 1 or 2.\n";
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
