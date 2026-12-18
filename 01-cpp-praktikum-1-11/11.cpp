#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

struct Node {
    int value;
    Node* left;
    Node* right;

    explicit Node(int number)
        : value(number), left(nullptr), right(nullptr) {}
};

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

int parseNumber(const std::string& token, std::size_t position) {
    const std::string prefix =
        "Element " + std::to_string(position) + ": ";

    if (token.empty()) {
        throw std::runtime_error(prefix + "empty element");
    }

    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }

    if (start == token.size()) {
        throw std::runtime_error(prefix + "sign without digits");
    }

    for (std::size_t i = start; i < token.size(); ++i) {
        if (!isDigit(token[i])) {
            throw std::runtime_error(
                prefix + "invalid character at position "
                + std::to_string(i + 1)
            );
        }
    }

    std::size_t processed = 0;
    try {
        int value = std::stoi(token, &processed, 10);
        if (processed != token.size()) {
            throw std::runtime_error(prefix + "incomplete conversion");
        }
        return value;
    } catch (const std::out_of_range&) {
        throw std::runtime_error(prefix + "number is outside int range");
    } catch (const std::invalid_argument&) {
        throw std::runtime_error(prefix + "cannot convert to integer");
    }
}

Node* insertNodeIterative(Node*& root, int value) {
    Node** current = &root;

    while (*current != nullptr) {
        if (value < (*current)->value) {
            current = &((*current)->left);
        } else {
            current = &((*current)->right);
        }
    }

    *current = new Node(value);
    return *current;
}

void destroyTreeIterative(Node*& root) noexcept {
    while (root != nullptr) {
        if (root->left != nullptr) {
            Node* left = root->left;
            root->left = left->right;
            left->right = root;
            root = left;
        } else {
            Node* next = root->right;
            delete root;
            root = next;
        }
    }
}

Node* buildTreeFromFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open input file: " + filename);
    }

    Node* root = nullptr;
    std::string token;
    std::size_t position = 1;
    bool sawAnyCharacter = false;
    char symbol = '\0';

    try {
        while (file.get(symbol)) {
            sawAnyCharacter = true;

            if (symbol == '|') {
                insertNodeIterative(
                    root,
                    parseNumber(token, position)
                );
                token.clear();
                ++position;
            } else {
                token.push_back(symbol);
            }
        }

        if (file.bad() || !file.eof()) {
            throw std::runtime_error("Error reading input file: " + filename);
        }

        if (sawAnyCharacter) {
            insertNodeIterative(root, parseNumber(token, position));
        }

        return root;
    } catch (...) {
        destroyTreeIterative(root);
        throw;
    }
}

long long checkedAdd(long long a, long long b) {
    constexpr long long minimum =
        std::numeric_limits<long long>::min();
    constexpr long long maximum =
        std::numeric_limits<long long>::max();

    if (b > 0 && a > maximum - b) {
        throw std::overflow_error("Sum is too large");
    }
    if (b < 0 && a < minimum - b) {
        throw std::overflow_error("Sum is too small");
    }
    return a + b;
}

long long sumSubtreeIterative(const Node* root) {
    std::vector<const Node*> pending;
    const Node* current = root;
    long long sum = 0;

    while (current != nullptr || !pending.empty()) {
        while (current != nullptr) {
            pending.push_back(current);
            current = current->left;
        }

        current = pending.back();
        pending.pop_back();

        sum = checkedAdd(sum, current->value);
        current = current->right;
    }

    return sum;
}

void writeResults(
    const std::string& filename,
    long long leftSum,
    long long rightSum
) {
    std::ofstream file(
        filename,
        std::ios::binary | std::ios::trunc
    );

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open output file: " + filename);
    }

    file << "left_sum=" << leftSum
         << '\n'
         << "right_sum=" << rightSum;

    if (!file) {
        throw std::runtime_error("Error writing output file: " + filename);
    }

    file.close();
    if (!file) {
        throw std::runtime_error("Error closing output file: " + filename);
    }
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: 11.exe input.txt output.txt\n";
        return 1;
    }

    Node* root = nullptr;

    try {
        root = buildTreeFromFile(argv[1]);

        long long leftSum = 0;
        long long rightSum = 0;

        if (root != nullptr) {
            leftSum = sumSubtreeIterative(root->left);
            rightSum = sumSubtreeIterative(root->right);
        }

        writeResults(argv[2], leftSum, rightSum);
        destroyTreeIterative(root);
        return 0;
    } catch (const std::exception& error) {
        destroyTreeIterative(root);
        std::cerr << error.what() << '\n';
        return 1;
    } catch (...) {
        destroyTreeIterative(root);
        std::cerr << "Unknown error\n";
        return 1;
    }
}