#include "geo_set.h"

#include <iostream>

int main() {
    GeoCoordinateSet a;
    GeoCoordinateSet b;
    (a += {55.75, 37.62}) += {59.93, 30.31};
    (b += {59.93, 30.31}) += {56.84, 60.61};
    std::cout << "A = " << a << "\nB = " << b
              << "\nA | B = " << (a | b)
              << "\nA & B = " << (a & b)
              << "\nA - B = " << (a - b)
              << std::boolalpha
              << "\nIntersection <= A: " << ((a & b) <= a)
              << "\nA contains (55.75, 37.62): " << a({55.75, 37.62}) << '\n';
}
