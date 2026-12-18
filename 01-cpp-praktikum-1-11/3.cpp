#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

void printCharacters(const std::string& text) {
    std::cout << "Length: " << text.size() << '\n';
    if (text.empty()) {
        std::cout << "The string is empty\n";
        return;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        std::cout << i << ": " << text[i] << '\n';
    }
}

void findSeparator(const std::string& text) {
    std::size_t separator = text.find('|');
    if (separator == std::string::npos) {
        std::cout << "Separator not found\n";
    } else {
        std::cout << "Separator index: "
                  << separator << '\n';
    }
}

void printThreeElements() {
    std::string text = "12|-7|+5";
    std::size_t firstSeparator = text.find('|');
    std::size_t secondSeparator =
        text.find('|', firstSeparator + 1);
    std::string first =
        text.substr(0, firstSeparator);
    std::string second =
        text.substr(
            firstSeparator + 1,
            secondSeparator - firstSeparator - 1
        );
    std::string third =
        text.substr(secondSeparator + 1);

    std::cout << first << '\n'
              << second << '\n'
              << third << '\n';
}

void printSubstringLengthExample(const std::string& text) {
    std::size_t start = 0;
    std::size_t separator = text.find('|');
    std::size_t length = 0;
    if (separator == std::string::npos) {
        length = std::string::npos;
    } else {
        length = separator - start;
    }

    std::cout << text.substr(start, length) << '\n';
}

void printSeparators(const std::string& text) {
    std::size_t position = text.find('|');
    while (position != std::string::npos) {
        std::cout << position << '\n';
        position = text.find('|', position + 1);
    }
}

void printTokens(const std::string& data) {
    if (data.empty()) {
        std::cout << "Empty sequence\n";
        return;
    }
    std::size_t start = 0;
    std::size_t number = 1;
    while (true) {
        std::size_t separator = data.find('|', start);
        std::string token = data.substr(
            start,
            separator == std::string::npos
                ? std::string::npos
                : separator - start
        );
        std::cout << number << ": [" << token << "]\n";
        if (separator == std::string::npos) {
            break;
        }
        start = separator + 1;
        ++number;
    }
}

void printDiagnosticMessage() {
    std::size_t position = 3;
    std::string reason = "empty element";
    std::string message =
        std::string("Error in element #") +
        std::to_string(position) +
        ": " +
        reason +
        ".";

    std::cout << message << '\n';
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

int main() {
    std::system("chcp 65001 > nul");
    const std::string text = "12|-7|+5";

    std::cout << "3.1 Characters:\n";
    printCharacters(text);

    std::cout << "\n3.2 Separator:\n";
    findSeparator(text);

    std::cout << "\n3.3 Three elements:\n";
    printThreeElements();

    std::cout << "\n3.4 Substring example:\n";
    printSubstringLengthExample("1234");

    std::cout << "\n3.5 Separator positions:\n";
    printSeparators(text);

    std::cout << "\n3.6 Tokens, including empty ones:\n";
    printTokens("10||20|");

    std::cout << "\n3.7 Diagnostic:\n";
    printDiagnosticMessage();

    std::cout << "\n3.8 Empty file and empty elements:\n";
    std::vector<std::string> emptyFileTokens = splitTokens("");
    std::vector<std::string> separatorTokens = splitTokens("|");

    std::cout << "Empty file token count: "
              << emptyFileTokens.size() << '\n';
    std::cout << "Input \"|\" token count: "
              << separatorTokens.size() << '\n';

    return 0;
}