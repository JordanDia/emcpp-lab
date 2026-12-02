#include <type_traits>
#include <memory>
#include <list>
#include <vector>
#include <map>
#include <unordered_map>
#include <string>
#include <functional>
#include <cassert>
#include <tuple>
#include <cstdint>
#include <algorithm>

template<typename C, typename V>
auto GetIt(const C& container, const V& targetVal)
{
    auto it = std::find(std::cbegin(container), std::cend(container), targetVal);
    return it;
}


int main()
{
    std::vector<int> v = { 1, 2, 3 };
    int arr[5] = { 1, 2, 3 };

    GetIt(v, 1);
    GetIt(arr, 1);

    static_assert(std::is_same_v<decltype(std::cbegin(v)), std::vector<int>::const_iterator>);
    static_assert(std::is_same_v<decltype(std::cbegin(arr)), const int*>);
}