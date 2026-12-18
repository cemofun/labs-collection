#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

void requireNonNegative(int value) {
    if (value < 0) {
        throw std::runtime_error(
            "Negative value is not allowed"
        );
    }
}

void validateNumberToken(
    const std::string& token,
    std::size_t position
) {
    std::string prefix =
        std::string("Error in element #") +
        std::to_string(position) +
        ": ";

    if (token.empty()) {
        throw std::runtime_error(
            prefix + "empty element."
        );
    }

    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }

    if (start == token.size()) {
        throw std::runtime_error(
            prefix + "no digits after sign."
        );
    }

    for (std::size_t i = start; i < token.size(); ++i) {
        if (!isDigit(token[i])) {
            throw std::runtime_error(
                prefix +
                "invalid character at position " +
                std::to_string(i + 1) +
                "."
            );
        }
    }
}

int parseNumber(
    const std::string& token,
    std::size_t position
) {
    validateNumberToken(token, position);

    std::string prefix =
        std::string("Error in element #") +
        std::to_string(position) +
        ": ";

    std::size_t processed = 0;
    int value = 0;

    try {
        value = std::stoi(token, &processed, 10);
    } catch (const std::invalid_argument&) {
        throw std::runtime_error(
            prefix + "cannot convert to number."
        );
    } catch (const std::out_of_range&) {
        throw std::runtime_error(
            prefix + "number is outside int range."
        );
    }

    if (processed != token.size()) {
        throw std::runtime_error(
            prefix + "number was not converted completely."
        );
    }

    return value;
}

int main() {
    try {
        requireNonNegative(-3);
    } catch (const std::runtime_error& error) {
        std::cout << "5.1 Exception: "
                  << error.what() << "\n\n";
    }

    const std::string token = "-42";
    std::size_t processed = 0;
    int convertedValue = std::stoi(token, &processed, 10);

    std::cout << "5.2 Converted value: "
              << convertedValue << '\n';
    std::cout << "Characters processed: "
              << processed << "\n\n";

    try {
        std::cout << "5.4-5.6 Parsed value: "
                  << parseNumber("+17", 1) << '\n';
        std::cout << "Invalid token result: "
                  << parseNumber("12abc", 2) << '\n';
    } catch (const std::exception& error) {
        std::cout << "Caught error: "
                  << error.what() << "\n\n";
    }

    const std::string minimumText =
        std::to_string(std::numeric_limits<int>::min());
    const std::string maximumText =
        std::to_string(std::numeric_limits<int>::max());

    const std::string tooLarge = maximumText + "0";
    const std::string tooSmall = minimumText + "0";

    std::cout << "5.7 int minimum: " << minimumText << '\n';
    std::cout << "int maximum: " << maximumText << '\n';

    try {
        std::cout << "Too large: "
                  << parseNumber(tooLarge, 1) << '\n';
    } catch (const std::exception& error) {
        std::cout << "Too large check: "
                  << error.what() << '\n';
    }

    try {
        std::cout << "Too small: "
                  << parseNumber(tooSmall, 1) << '\n';
    } catch (const std::exception& error) {
        std::cout << "Too small check: "
                  << error.what() << '\n';
    }

    std::cout << "\n5.8: lexical validation runs before std::stoi.\n";

    return 0;
}