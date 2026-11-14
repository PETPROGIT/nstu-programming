#include "Task5.h"
#include "AvlTree.h"
#include <iostream>

namespace Algorithms {

void printLeaves(AvlTree::Node* node) {
    if (node == nullptr) return;
    
    printLeaves(node->left);
    
    if (node->left == nullptr && node->right == nullptr) {
        std::cout << node->value << " ";
    }
    
    printLeaves(node->right);
}

void runTask5() {
    std::cout << "Последовательность (0 для конца): ";
    AvlTree::AvlTree tree;
    
    int num;
    while (std::cin >> num && num != 0) {
        AvlTree::Insert(tree, num);
    }
    
    std::cout << "Листья: ";
    printLeaves(tree.root);
    std::cout << std::endl;

    AvlTree::Clear(tree);
}

}