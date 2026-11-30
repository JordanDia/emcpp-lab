#include <type_traits>
#include <memory>
#include <list>
#include <vector>
#include <array>
#include <map>
#include <unordered_map>
#include <string>
#include <functional>
#include <cassert>
#include <tuple>
#include <cstdint>


constexpr
int pow(int base, int exp)
{
    int result = 1;
    for (int i = 0; i < exp; i++) result *= base;
    return result;
}

class Point
{
public:
    constexpr Point(int x = 0, int y = 0)
        : x(x), y(y) {}

    constexpr int GetX() const { return x; }
    constexpr int GetY() const { return y; }

    constexpr void SetX(int newX) { x = newX; }
    constexpr void SetY(int newY) { y = newY; }
private:
    int x, y;
};

constexpr Point reflection(const Point& p) noexcept
{
    Point result;

    result.SetX(-result.GetX());
    result.SetY(-result.GetY());

    return result;
}

constexpr Point midpoint(const auto& p1, const auto& p2) noexcept
{
    return Point((p1.GetX() + p2.GetX()) / 2, (p1.GetY() + p2.GetY()) / 2);
}


int main()
{
    
    std::array<int, pow(2,2)> arr;

    constexpr Point p1(2, 3);
    constexpr Point p2(4, 5);

    constexpr Point mid = midpoint(p1, p2);

    constexpr auto reflected = reflection(mid);
}