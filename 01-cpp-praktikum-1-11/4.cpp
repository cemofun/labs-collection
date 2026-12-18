#include <iostream>
#include <string>
#include <vector>

long long sumValues(const std::vector<int>& values) {
    long long sum = 0;
    for (int value : values) {
        sum += value;
    }
    return sum;
}

std::size_t countNegative(const std::vector<int>& values) {
    std::size_t count = 0;
    for (int value : values) {
        if (value < 0) {
            ++count;
        }
    }
    return count;
}

std::vector<int> selectPositive(const std::vector<int>& values) {
    std::vector<int> result;
    for (int value : values) {
        if (value > 0) {
            result.push_back(value);
        }
    }
    return result;
}

std::vector<std::string> splitTokens(const std::string& data) {
    std::vector<std::string> tokens;
    if (data.empty()) {
        return tokens;
    }

    std::size_t start = 0;
    while (true) {
        std::size_t separator = data.find('|', start);
        tokens.push_back(data.substr(
            start,
            separator == std::string::npos
                ? std::string::npos
                : separator - start
        ));

        if (separator == std::string::npos) {
            break;
        }
        start = separator + 1;
    }
    return tokens;
}

void printVector(const std::vector<int>& values) {
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

int main() {
    int count = 0;
    std::cout << "How many integers? ";
    if (!(std::cin >> count) || count < 0) {
        std::cerr << "Invalid element count\n";
        return 1;
    }

    std::vector<int> values;
    for (int i = 0; i < count; ++i) {
        int value = 0;
        if (!(std::cin >> value)) {
            std::cerr << "Invalid element\n";
            return 1;
        }
        values.push_back(value);
    }

    std::cout << "4.1 Size: " << values.size() << "\n\n";

    std::cout << "4.2 Indexed traversal:\n";
    for (std::size_t i = 0; i < values.size(); ++i) {
        std::cout << i << ": " << values[i] << '\n';
    }

    std::cout << "Range-based traversal:\n";
    for (int value : values) {
        std::cout << value << '\n';
    }

    std::cout << "\n4.3 Sum: " << sumValues(values) << '\n';
    std::cout << "Negative elements: "
              << countNegative(values) << '\n';

    std::vector<int> unchanged = values;
    for (int value : unchanged) {
        value = 0;
    }
    std::cout << "\n4.4 After changing copies: ";
    printVector(unchanged);

    std::vector<int> changed = values;
    for (int& value : changed) {
        value = 0;
    }
    std::cout << "After changing by reference: ";
    printVector(changed);

    std::vector<int> positive = selectPositive(values);
    std::cout << "\n4.5 Positive values: ";
    printVector(positive);

    std::vector<std::string> tokens = splitTokens("1||2|");
    std::cout << "\n4.6 Tokens from 1||2|:\n";
    for (std::size_t i = 0; i < tokens.size(); ++i) {
        std::cout << i + 1 << ": [" << tokens[i] << "]\n";
    }

    std::vector<int> returned = selectPositive(values);
    std::cout << "\n4.7 Returned vector: ";
    printVector(returned);

    return 0;
}