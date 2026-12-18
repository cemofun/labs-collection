#include <algorithm>
#include <iostream>
#include <stdexcept>

struct Node {
    int value;
    Node* left;
    Node* right;

    explicit Node(int number)
        : value(number), left(nullptr), right(nullptr) {}
};

long long sumTo(int n) {
    if (n < 0 || n > 100) {
        throw std::runtime_error(
            "n must be in the range 0..100"
        );
    }
    if (n == 0) {
        return 0;
    }
    return static_cast<long long>(n) + sumTo(n - 1);
}

void printPreorder(const Node* root) {
    if (root == nullptr) {
        return;
    }
    std::cout << root->value << ' ';
    printPreorder(root->left);
    printPreorder(root->right);
}

void printInorder(const Node* root) {
    if (root == nullptr) {
        return;
    }
    printInorder(root->left);
    std::cout << root->value << ' ';
    printInorder(root->right);
}

void printPostorder(const Node* root) {
    if (root == nullptr) {
        return;
    }
    printPostorder(root->left);
    printPostorder(root->right);
    std::cout << root->value << ' ';
}

std::size_t countNodes(const Node* root) {
    if (root == nullptr) {
        return 0;
    }
    return 1
        + countNodes(root->left)
        + countNodes(root->right);
}

long long sumSubtree(const Node* root) {
    if (root == nullptr) {
        return 0;
    }
    long long leftSum = sumSubtree(root->left);
    long long rightSum = sumSubtree(root->right);
    return static_cast<long long>(root->value)
        + leftSum
        + rightSum;
}

std::size_t treeHeight(const Node* root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + std::max(
        treeHeight(root->left),
        treeHeight(root->right)
    );
}

void destroyTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

int main() {
    try {
        std::cout << "sumTo(4): " << sumTo(4) << '\n';

        Node* root = nullptr;
        try {
            root = new Node(8);
            root->left = new Node(3);
            root->right = new Node(10);
            root->left->left = new Node(1);
            root->left->right = new Node(6);
        } catch (...) {
            destroyTree(root);
            throw;
        }

        std::cout << "Preorder: ";
        printPreorder(root);
        std::cout << "\nInorder: ";
        printInorder(root);
        std::cout << "\nPostorder: ";
        printPostorder(root);

        std::cout << "\nNode count: " << countNodes(root) << '\n';
        std::cout << "Tree sum: " << sumSubtree(root) << '\n';
        std::cout << "Left subtree sum: "
                  << sumSubtree(root->left) << '\n';
        std::cout << "Right subtree sum: "
                  << sumSubtree(root->right) << '\n';
        std::cout << "Tree height: " << treeHeight(root) << '\n';

        destroyTree(root);
        root = nullptr;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}