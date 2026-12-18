#include <iostream>
#include "MathLib.h"

int main() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n1 - Add\n2 - Subtract\n3 - Multiply\n4 - Divide\n5 - Remainder\n0 - Exit\nChoice: ";
        if (!(std::cin >> choice)) {
            std::cerr << "Invalid menu input\n";
            return 1;
        }
        if (choice == 0) break;
        if (choice < 1 || choice > 5) {
            std::cout << "Unknown operation\n";
            continue;
        }
        int first = 0, second = 0;
        std::cout << "Enter two numbers: ";
        if (!(std::cin >> first >> second)) {
            std::cerr << "Invalid number\n";
            return 1;
        }
        if ((choice == 4 || choice == 5) && second == 0.0) {
            std::cout << "Error: division by zero\n";
            continue;
        }
        switch (choice) {
        case 1: std::cout << "Result: " << add(first, second) << '\n'; break;
        case 2: std::cout << "Result: " << subtract(first, second) << '\n'; break;
        case 3: std::cout << "Result: " << multiply(first, second) << '\n'; break;
        case 4: std::cout << "Result: " << divide(first, second) << '\n'; break;
        case 5: std::cout << "Result: " << integer_remainder(first, second) << '\n'; break;
        }
    }
    return 0;
}
