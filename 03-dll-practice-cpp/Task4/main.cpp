#define NOMINMAX
#include <windows.h>
#include <iostream>

using RectangleArea = double (*)(double, double);
using CircleArea = double (*)(double);

int main() {
    HMODULE library = LoadLibraryA("Geometry.dll");
    if (library == nullptr) {
        std::cerr << "Could not load Geometry.dll. Keep it beside Task4.exe.\n";
        return 1;
    }

    auto rectangleArea = reinterpret_cast<RectangleArea>(GetProcAddress(library, "rectangle_area"));
    auto circleArea = reinterpret_cast<CircleArea>(GetProcAddress(library, "circle_area"));
    if (rectangleArea == nullptr || circleArea == nullptr) {
        std::cerr << "Could not find required function in Geometry.dll.\n";
        FreeLibrary(library);
        return 1;
    }

    int choice = -1;
    std::cout << "1 - Rectangle area\n2 - Circle area\nChoice: ";
    if (!(std::cin >> choice)) {
        std::cerr << "Invalid menu input.\n";
        FreeLibrary(library);
        return 1;
    }

    double first = 0.0;
    double second = 0.0;
    double result = 0.0;
    if (choice == 1) {
        std::cout << "Enter width and height: ";
        if (!(std::cin >> first >> second) || first < 0 || second < 0) {
            std::cerr << "Enter two non-negative numbers.\n";
            FreeLibrary(library);
            return 1;
        }
        result = rectangleArea(first, second);
    } else if (choice == 2) {
        std::cout << "Enter radius: ";
        if (!(std::cin >> first) || first < 0) {
            std::cerr << "Enter a non-negative number.\n";
            FreeLibrary(library);
            return 1;
        }
        result = circleArea(first);
    } else {
        std::cerr << "Unknown operation.\n";
        FreeLibrary(library);
        return 1;
    }

    std::cout << "Area: " << result << '\n';
    FreeLibrary(library);
    return 0;
}