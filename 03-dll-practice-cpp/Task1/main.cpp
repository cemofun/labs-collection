#include <iostream>
#include "MathLib.h"

int main() {
    int a = 0;
    int b = 0;

    std::cout << "Enter two integers: ";
    if (!(std::cin >> a >> b)) {
        std::cerr << "Invalid input\n";
        return 1;
    }

    std::cout << "Result: " << add(a, b) << '\n';
    return 0;
}