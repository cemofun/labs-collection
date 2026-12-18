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

    explicit Node(int nodeValue)
        : value(nodeValue), left(nullptr), right(nullptr) {}
};

std::runtime_error tokenError(
    std::size_t position,
    const std::string& message
) {
    return std::runtime_error(
        "Элемент " + std::to_string(position) + ": " + message
    );
}

int parseNumber(const std::string& token, std::size_t position) {
    if (token.empty()) {
        throw tokenError(position, "пустой элемент");
    }
    if (token.find_first_of(" \t\r\n") != std::string::npos) {
        throw tokenError(
            position,
            "пробельные символы внутри элемента запрещены"
        );
    }
    std::size_t processed = 0;
    int value = 0;
    try {
        value = std::stoi(token, &processed);
    } catch (const std::invalid_argument&) {
        throw tokenError(
            position,
            "невозможно преобразовать в число"
        );
    } catch (const std::out_of_range&) {
        throw tokenError(
            position,
            "число выходит за диапазон int"
        );
    }
    if (processed != token.size()) {
        throw tokenError(
            position,
            "число преобразовано не полностью"
        );
    }
    return value;
}

std::string readTextFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error(
            "Ошибка открытия входного файла: " + filename
        );
    }
    std::string data;
    char symbol = '\0';
    while (file.get(symbol)) {
        data.push_back(symbol);
    }
    if (file.bad() || !file.eof()) {
        throw std::runtime_error(
            "Ошибка чтения файла: " + filename
        );
    }
    return data;
}

std::vector<int> parseSequence(const std::string& data) {
    std::vector<int> values;
    if (data.empty()) {
        return values;
    }
    std::size_t start = 0;
    std::size_t position = 1;
    while (true) {
        const std::size_t separator = data.find('|', start);
        const std::size_t length =
            separator == std::string::npos
                ? std::string::npos
                : separator - start;
        const std::string token = data.substr(start, length);
        values.push_back(parseNumber(token, position));
        if (separator == std::string::npos) {
            break;
        }
        start = separator + 1;
        ++position;
    }
    return values;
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

void destroyTree(Node* root) noexcept {
    if (root == nullptr) {
        return;
    }
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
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

long long sumSubtree(const Node* root) {
    if (root == nullptr) {
        return 0;
    }
    const long long leftSum = sumSubtree(root->left);
    const long long rightSum = sumSubtree(root->right);
    return checkedAdd(
        checkedAdd(
            static_cast<long long>(root->value),
            leftSum
        ),
        rightSum
    );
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
        throw std::runtime_error(
            "Ошибка открытия выходного файла: " + filename
        );
    }
    file << "left_sum=" << leftSum
         << '\n'
         << "right_sum=" << rightSum;
    if (!file) {
        throw std::runtime_error(
            "Ошибка записи в файл: " + filename
        );
    }
    file.close();
    if (!file) {
        throw std::runtime_error(
            "Ошибка закрытия выходного файла: " + filename
        );
    }
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr
            << "Usage: program input.txt output.txt\n";
        return 1;
    }
    Node* root = nullptr;
    try {
        const std::string data = readTextFile(argv[1]);
        const std::vector<int> values = parseSequence(data);
        root = buildTree(values);
        long long leftSum = 0;
        long long rightSum = 0;
        if (root != nullptr) {
            leftSum = sumSubtree(root->left);
            rightSum = sumSubtree(root->right);
        }
        writeResults(argv[2], leftSum, rightSum);
        destroyTree(root);
        root = nullptr;
        return 0;
    } catch (const std::exception& error) {
        destroyTree(root);
        root = nullptr;
        std::cerr << error.what() << '\n';
        return 1;
    } catch (...) {
        destroyTree(root);
        root = nullptr;
        std::cerr << "Unknown error\n";
        return 1;
    }
}