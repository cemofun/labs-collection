#include "Geometry.h"

constexpr double PI = 3.14159265358979323846;

double rectangle_area(double width, double height) {
    return width * height;
}

double circle_area(double radius) {
    return PI * radius * radius;
}