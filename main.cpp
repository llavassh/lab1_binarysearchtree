#include "BinarySearchTree.hpp"
#include <iostream>

int main() {
    BinarySearchTree<int> tree;
    int choice;
    do {
        std::cout << "\n===== BINARY SEARCH TREE =====\n";
        std::cout << "1. Insert element\n";
        std::cout << "2. Find element\n";
        std::cout << "3. Remove element\n";
        std::cout << "0. Exit\n";
        std::cout << "Choice: ";

        cin << choice;

        switch(choice) {
            case 1:
                break;
            case 2:
                break;
            case 3:
                break;
            case 0:
                return 0;
            default:
                std::cout << "Invalid choice\n";
        }
    } while (true);
}