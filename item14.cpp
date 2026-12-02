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

struct Counts
{
    int copies = 0;
    int moves = 0;
};

struct NoexceptMove {
    Counts* c;

    explicit NoexceptMove(Counts* c)
        : c(c) {}
    NoexceptMove(const NoexceptMove& o)
        : c(o.c) { ++c->copies; }
    NoexceptMove(NoexceptMove&& o) noexcept
        : c(o.c) { ++c->moves; }
};

struct ThrowingMove { // same, but move ctor lacks noexcept
    Counts* c;

    explicit ThrowingMove(Counts* c)
        : c(c) {}
    ThrowingMove(const ThrowingMove& o)
        : c(o.c) { ++c->copies; }
    ThrowingMove(ThrowingMove&& o)
        : c(o.c) { ++c->moves; }
    ThrowingMove& operator=(const ThrowingMove& o) { ++c->copies; c = o.c; return *this; }
    ThrowingMove& operator=(ThrowingMove&& o) { ++c->moves; c = o.c; return *this; }
};

void f() noexcept {}
void g() {}

template<typename T>
void MySwap(T& a, T& b) noexcept(noexcept(std::swap(a, b)))
{
    std::swap(a, b);
}

#if 0
// crashes
void boom() noexcept
{
    throw 1;
}
#endif

int main()
{
    Counts a;
    std::vector<NoexceptMove> v1;
    v1.reserve(1);
    v1.emplace_back(&a);
    v1.emplace_back(&a); // v1 reallocates
    assert(a.moves == 1 && a.copies == 0);

    Counts b;
    std::vector<ThrowingMove> v2;
    v2.reserve(1);
    v2.emplace_back(&b);
    v2.emplace_back(&b); // v2 reallocates
    assert(b.moves == 0 && b.copies == 1);


    static_assert(noexcept(f()));
    static_assert(!noexcept(g()));

    static_assert(std::is_nothrow_move_constructible_v<NoexceptMove>);
    static_assert(!std::is_nothrow_move_constructible_v<ThrowingMove>);
    static_assert(std::is_nothrow_destructible_v<ThrowingMove>); // destructors are implicitly noexcept

    static_assert(noexcept(MySwap(std::declval<int&>(), std::declval<int&>())));
    static_assert(!noexcept(MySwap(std::declval<ThrowingMove&>(), std::declval<ThrowingMove&>())));

    void (*p1)() noexcept = f;
    // void (*p2)() noexcept = g; // errors
    
}