#include "tree.h"

int main() {
    try {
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

        destroytree(t);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
