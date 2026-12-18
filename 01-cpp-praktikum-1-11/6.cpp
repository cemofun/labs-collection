#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

std::string readTextFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error(
            "Cannot open input file: " + filename
        );
    }

    std::string data;
    char symbol = '\0';
    while (file.get(symbol)) {
        data.push_back(symbol);
    }

    if (file.bad() || !file.eof()) {
        throw std::runtime_error(
            "Cannot read file: " + filename
        );
    }

    return data;
}

std::vector<std::string> splitTokens(const std::string& data) {
    std::vector<std::string> tokens;
    if (data.empty()) {
        return tokens;
    }

    std::size_t start = 0;
    while (true) {
        const std::size_t separator = data.find('|', start);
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

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

int parseNumber(const std::string& token, std::size_t position) {
    const std::string prefix =
        "Error in element #" + std::to_string(position) + ": ";

    if (token.empty()) {
        throw std::runtime_error(prefix + "empty element.");
    }

    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }

    if (start == token.size()) {
        throw std::runtime_error(prefix + "no digits after sign.");
    }

    for (std::size_t i = start; i < token.size(); ++i) {
        if (!isDigit(token[i])) {
            throw std::runtime_error(
                prefix + "invalid character at position " +
                std::to_string(i + 1) + "."
            );
        }
    }

    std::size_t processed = 0;
    try {
        const int value = std::stoi(token, &processed, 10);
        if (processed != token.size()) {
            throw std::runtime_error(
                prefix + "number was not converted completely."
            );
        }
        return value;
    } catch (const std::out_of_range&) {
        throw std::runtime_error(prefix + "number is outside int range.");
    } catch (const std::invalid_argument&) {
        throw std::runtime_error(prefix + "cannot convert to number.");
    }
}

std::vector<int> readNumbers(const std::string& filename) {
    const std::string data = readTextFile(filename);
    const std::vector<std::string> tokens = splitTokens(data);
    std::vector<int> values;

    for (std::size_t i = 0; i < tokens.size(); ++i) {
        values.push_back(parseNumber(tokens[i], i + 1));
    }

    return values;
}

void writeResults(
    const std::string& filename,
    long long leftSum,
    long long rightSum
) {
    std::ofstream file(
        filename,
        std::ios::out | std::ios::trunc
    );
    if (!file.is_open()) {
        throw std::runtime_error(
            "Cannot open output file: " + filename
        );
    }

    file << "left_sum=" << leftSum << '\n';
    file << "right_sum=" << rightSum << '\n';
    file.close();

    if (!file) {
        throw std::runtime_error(
            "Cannot write or close file: " + filename
        );
    }
}

int main(int argc, char* argv[]) {
    try {
        if (argc != 3) {
            std::cerr << "Usage: program input.txt output.txt\n";
            return 1;
        }

        const std::string inputFilename = argv[1];
        const std::string outputFilename = argv[2];

        const std::vector<int> values = readNumbers(inputFilename);

        long long sum = 0;
        for (int value : values) {
            sum += value;
        }

        writeResults(outputFilename, sum, 0);

        std::cout << "Numbers read: " << values.size() << '\n';
        std::cout << "Result written to " << outputFilename << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}