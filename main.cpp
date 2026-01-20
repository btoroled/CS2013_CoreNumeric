#include <iostream>
#include <iostream>
#include <vector>
#include <string>
#include "include/core_numerics.h"

struct Vec2 {
    double x{}, y{};

    Vec2() = default;
    Vec2(double x_, double y_) : x(x_), y(y_) {}

    friend Vec2 operator+(const Vec2& a, const Vec2& b) { return {a.x + b.x, a.y + b.y}; }
    friend Vec2 operator-(const Vec2& a, const Vec2& b) { return {a.x - b.x, a.y - b.y}; }
    friend Vec2 operator*(const Vec2& a, const Vec2& b) { return {a.x * b.x, a.y * b.y}; }
    friend Vec2 operator/(const Vec2& a, std::size_t n) { return {a.x / n, a.y / n}; }

    friend bool operator<(const Vec2& a, const Vec2& b) {
        double ma = a.x*a.x + a.y*a.y;
        double mb = b.x*b.x + b.y*b.y;
        return ma < mb;
    }

    friend std::ostream& operator<<(std::ostream& os, const Vec2& v) {
        return os << "(" << v.x << ", " << v.y << ")";
    }
};

int main() {
    std::vector<double> v{1.0, 2.0, 3.0};

    std::cout << "sum(v) = " << core_numeric::CoreNumeric::sum(v) << "\n";
    std::cout << "mean(v) = " << core_numeric::CoreNumeric::mean(v) << "\n";
    std::cout << "variance(v) = " << core_numeric::CoreNumeric::variance(v) << "\n";
    std::cout << "max(v) = " << core_numeric::CoreNumeric::max(v) << "\n";

    auto tr = core_numeric::CoreNumeric::transform_reduce(v, [](double x){ return x * x; });
    std::cout << "transform_reduce(v, x^2) = " << tr << "\n";

    std::cout << "sum_variadic = " << core_numeric::CoreNumeric::sum_variadic(1,2,33,4) << "\n";
    std::cout << "mean_variadic = " << core_numeric::CoreNumeric::mean_variadic(0.1,2,3,4) << "\n";
    std::cout << "variance_variadic = " << core_numeric::CoreNumeric::variance_variadic(1,2,3,4) << "\n";
    std::cout << "max_variadic = " << core_numeric::CoreNumeric::max_variadic(1,2.7,3,4) << "\n";

    std::vector<int> vi{1,2,3};
    std::cout << "mean(vi) = " << core_numeric::CoreNumeric::mean(vi) << "\n";

    std::vector<Vec2> pts{{3,4}, {1,1}, {2,2}};
    std::cout << "sum(pts) = " << core_numeric::CoreNumeric::sum(pts) << "\n";
    std::cout << "mean(pts) = " << core_numeric::CoreNumeric::mean(pts) << "\n";
    std::cout << "max(pts) = " << core_numeric::CoreNumeric::max(pts) << "\n";

    /*
    std::vector<std::string> words{"Hola", "Mundo"};
    auto s = core_numeric::CoreNumeric::sum(words);
    auto mx = core_numeric::CoreNumeric::max(words);

    std::vector<char> vc{'a','b','c'};
    auto s2 = core_numeric::CoreNumeric::sum(vc);
    */

    return 0;
}
