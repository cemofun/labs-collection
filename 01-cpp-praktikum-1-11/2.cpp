#include <iostream>
#include <string>

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

int maximum(int first, int second) {
    if (first >= second) {
        return first;
    }
    return second;
}

void changeValue(int value) {
    value = 100;
    std::cout << "Inside function: " << value << '\n';
}

void changeValueByReference(int& value) {
    value = 100;
}

void printText(const std::string& text) {
    std::cout << text << '\n';
}

bool containsOnlyDigits(const std::string& text) {
    if (text.empty()) {
        return false;
    }
    for (char symbol : text) {
        if (!isDigit(symbol)) {
            return false;
        }
    }
    return true;
}

int main() {
    std::cout << std::boolalpha;

    std::cout << "isDigit('7'): "
              << isDigit('7') << '\n';

    std::cout << "maximum(4, 9): "
              << maximum(4, 9) << '\n';

    int number = 7;
    changeValue(number);
    std::cout << "After changeValue: "
              << number << '\n';

    changeValueByReference(number);
    std::cout << "After changeValueByReference: "
              << number << '\n';

    const std::string text = "12345";
    printText(text);
    std::cout << "containsOnlyDigits: "
              << containsOnlyDigits(text) << '\n';

    return 0;
}