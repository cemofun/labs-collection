#include <algorithm>
#include <iostream>
#include <vector>

struct Node {
    int value;
    Node* left;
    Node* right;

    explicit Node(int number)
        : value(number), left(nullptr), right(nullptr) {}
};

void destroyTree(Node* root) noexcept {
    if (root == nullptr) {
        return;
    }
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

void insertNode(Node*& root, int value) {
    if (root == nullptr) {
        root = new Node(value);
        return;
    }
    if (value < root->value) {
        insertNode(root->left, value);
    } else {
        insertNode(root->right, value);
    }
}

Node* buildTree(const std::vector<int>& values) {
    Node* root = nullptr;
    try {
        for (int value : values) {
            insertNode(root, value);
        }
    } catch (...) {
        destroyTree(root);
        throw;
    }
    return root;
}

bool contains(const Node* root, int value) {
    if (root == nullptr) {
        return false;
    }
    if (value == root->value) {
        return true;
    }
    if (value < root->value) {
        return contains(root->left, value);
    }
    return contains(root->right, value);
}

void collectInorder(
    const Node* root,
    std::vector<int>& values
) {
    if (root == nullptr) {
        return;
    }
    collectInorder(root->left, values);
    values.push_back(root->value);
    collectInorder(root->right, values);
}

int main() {
    const std::vector<int> values = {
        8, 3, 10, 1, 6, 14, 4, 7, 13
    };

    Node* root = buildTree(values);

    std::vector<int> ordered;
    collectInorder(root, ordered);

    const bool nondecreasing =
        std::is_sorted(ordered.begin(), ordered.end());

    std::cout << "Inorder: ";
    for (std::size_t i = 0; i < ordered.size(); ++i) {
        if (i > 0) {
            std::cout << ' ';
        }
        std::cout << ordered[i];
    }

    std::cout << "\nSorted: "
              << (nondecreasing ? "yes" : "no") << '\n';
    std::cout << "Contains 13: "
              << (contains(root, 13) ? "yes" : "no") << '\n';
    std::cout << "Contains 99: "
              << (contains(root, 99) ? "yes" : "no") << '\n';

    destroyTree(root);
    return 0;
}