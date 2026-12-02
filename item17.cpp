#include <cassert>
#include <iostream>

class Tracker
{
public:
    Tracker() = default;
    Tracker(const Tracker&) { copies++; }
    Tracker(Tracker&&) noexcept { moves++; }
    static void Reset() { copies = 0; moves = 0; }

public:
    static inline int copies = 0;
    static inline int moves = 0;
};

class Plain
{

public:
    Tracker t;
};

class WithCopy
{
public:
    WithCopy() = default;
    WithCopy(const WithCopy&) = default;
public:
    Tracker t;
};

struct WithDestructor
{
    WithDestructor() = default;
    ~WithDestructor() = default;

    Tracker t;
};

int main()
{
    Plain a;
    Plain b = std::move(a);  
    assert(Tracker::moves == 1 && Tracker::copies == 0);
    
    Tracker::Reset();
    WithCopy c;
    WithCopy d = std::move(c);
    assert(Tracker::moves == 0 && Tracker::copies == 1);
    
    Tracker::Reset();
    WithDestructor e;
    WithDestructor f = std::move(e);
    assert(Tracker::moves == 0 && Tracker::copies == 1);
}