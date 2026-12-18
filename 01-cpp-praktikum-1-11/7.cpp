#include <iostream>
#include <stdexcept>

struct Value {
    int value;
};

struct Node {
    int value;
    Node* left;
    Node* right;

    explicit Node(int number)
        : value(number),
          left(nullptr),
          right(nullptr) {}
};

void createNodeA(Node* root, int value) {
    root = new Node(value);
    delete root;
}

void createNodeB(Node*& root, int value) {
    if (root != nullptr) {
        throw std::logic_error(
            "createNodeB expects a null pointer"
        );
    }
    root = new Node(value);
}

int main() {
    Value item{};
    item.value = 10;
    std::cout << "Value: " << item.value << '\n';

    Node first(10);
    Node second{10};
    std::cout << "Nodes: " << first.value
              << ", " << second.value << '\n';

    Node node{20};
    Node* pointer = &node;
    std::cout << "Pointer: " << pointer->value << '\n';
    std::cout << "Same value: " << (*pointer).value << '\n';

    // 7.5. Динамический узел
    Node* dynamicNode = new Node(10);
    dynamicNode->value = 25;
    std::cout << "Dynamic node: " << dynamicNode->value << '\n';
    delete dynamicNode;
    dynamicNode = nullptr;

    Node* root = nullptr;
    createNodeA(root, 30);
    std::cout << "After createNodeA: "
              << (root == nullptr ? "nullptr" : "not nullptr")
              << '\n';

    createNodeB(root, 40);
    std::cout << "After createNodeB: "
              << root->value << '\n';
    delete root;
    root = nullptr;

    root = nullptr;
    try {
        root = new Node(8);
        root->left = new Node(3);
        root->right = new Node(10);

        std::cout << "Tree root: " << root->value << '\n';
        std::cout << "Left child: " << root->left->value << '\n';
        std::cout << "Right child: " << root->right->value << '\n';
    } catch (...) {
        if (root != nullptr) {
            delete root->left;
            delete root->right;
            delete root;
        }
        throw;
    }

    delete root->left;
    delete root->right;
    delete root;
    root = nullptr;

    Node mutableNode{50};
    Node* changeablePointer = &mutableNode;
    changeablePointer->value = 51;

    const Node* pointerToConst = &mutableNode;
    std::cout << "Through pointer to const: "
              << pointerToConst->value << '\n';

    Node* const constantPointer = nullptr;
    (void)constantPointer;

    std::cout << "Updated node: " << mutableNode.value << '\n';

    return 0;
}