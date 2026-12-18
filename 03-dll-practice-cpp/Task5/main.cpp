#define NOMINMAX
#include <windows.h>
#include <iostream>

using SumFunction = int (*)(const int*, int);
using AverageFunction = double (*)(const int*, int);
using CountFunction = int (*)(const int*, int);
using VersionFunction = const char* (*)();

int main() {
    HMODULE library = LoadLibraryA("Statistics.dll");
    if (library == nullptr) {
        std::cerr << "Could not load Statistics.dll. Keep it beside Task5.exe.\n";
        return 1;
    }

    auto sum = reinterpret_cast<SumFunction>(GetProcAddress(library, "stats_sum"));
    auto average = reinterpret_cast<AverageFunction>(GetProcAddress(library, "stats_average"));
    auto positive = reinterpret_cast<CountFunction>(GetProcAddress(library, "stats_count_positive"));
    auto negative = reinterpret_cast<CountFunction>(GetProcAddress(library, "stats_count_negative"));
    auto version = reinterpret_cast<VersionFunction>(GetProcAddress(library, "stats_version"));
    if (sum == nullptr || average == nullptr || positive == nullptr || negative == nullptr || version == nullptr) {
        std::cerr << "Could not find all required functions in Statistics.dll.\n";
        FreeLibrary(library);
        return 1;
    }

    const int values[] = {12, -5, 0, 7, -3, 18, 2, -10, 4, 1};
    constexpr int size = static_cast<int>(sizeof(values) / sizeof(values[0]));

    std::cout << "Library: " << version() << "\nValues: ";
    for (int i = 0; i < size; ++i) {
        if (i > 0) std::cout << ' ';
        std::cout << values[i];
    }
    std::cout << "\nSum: " << sum(values, size)
              << "\nAverage: " << average(values, size)
              << "\nPositive elements: " << positive(values, size)
              << "\nNegative elements: " << negative(values, size) << '\n';

    FreeLibrary(library);
    return 0;
}