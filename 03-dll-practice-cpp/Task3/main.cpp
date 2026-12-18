#include <iostream>
#include "ArrayLib.h"

void showArray(const int* values, int size) {
    std::cout << "{";
    for (int i = 0; i < size; ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << values[i];
    }
    std::cout << "}\n";
}

void testArray(const int* values, int size) {
    showArray(values, size);
    std::cout << "Sum: " << array_sum(values, size)
              << ", min: " << array_min(values, size)
              << ", max: " << array_max(values, size)
              << ", average: " << array_average(values, size)
              << ", count > 4: " << count_greater(values, size, 4) << "\n\n";
}

int main() {
    const int first[] = {4, -2, 7, 10, 1};
    const int second[] = {5};
    const int third[] = {-4, -8, -1};
    const int fourth[] = {0, 0, 0};
    testArray(first, 5);
    testArray(second, 1);
    testArray(third, 3);
    testArray(fourth, 3);
    std::cout << "Invalid array checks: sum(nullptr, 3) = " << array_sum(nullptr, 3)
              << ", average(first, 0) = " << array_average(first, 0) << '\n';
    return 0;
}
