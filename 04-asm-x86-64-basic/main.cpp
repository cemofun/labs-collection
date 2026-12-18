#include <array>
#include <iostream>
#include <limits>

extern "C" int asm_add(int first, int second);
extern "C" int asm_subtract(int first, int second);
extern "C" int asm_multiply(int first, int second);
extern "C" int asm_divide(int dividend, int divisor);
extern "C" int asm_remainder(int dividend, int divisor);
extern "C" int asm_array_sum(const int* values, int count);
extern "C" int asm_array_max(const int* values, int count);

int main() {
    int first = 0;
    int second = 0;

    std::cout << "Enter two integers: ";
    if (!(std::cin >> first >> second)) {
        std::cerr << "Invalid input. Enter two whole numbers.\n";
        return 1;
    }

    std::cout << "\nResults calculated by x86-64 assembly:\n";
    std::cout << "Addition: " << asm_add(first, second) << '\n';
    std::cout << "Subtraction: " << asm_subtract(first, second) << '\n';
    std::cout << "Multiplication: " << asm_multiply(first, second) << '\n';

    if (second == 0) {
        std::cout << "Division and remainder: cannot divide by zero.\n";
    } else if (first == std::numeric_limits<int>::min() && second == -1) {
        std::cout << "Division and remainder: result is outside the int range.\n";
    } else {
        std::cout << "Integer division: " << asm_divide(first, second) << '\n';
        std::cout << "Remainder: " << asm_remainder(first, second) << '\n';
    }

    const std::array<int, 6> values = {4, -2, 7, 10, 1, -3};
    std::cout << "\nArray: ";
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i != 0) std::cout << ' ';
        std::cout << values[i];
    }
    std::cout << "\nArray sum: "
              << asm_array_sum(values.data(), static_cast<int>(values.size())) << '\n';
    std::cout << "Array maximum: "
              << asm_array_max(values.data(), static_cast<int>(values.size())) << '\n';

    return 0;
}