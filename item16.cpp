#include <mutex>
#include <atomic>
#include <thread>
#include <vector>
#include <cassert>
#include <type_traits>

class Polynomial
{
public:
    const std::vector<double>& roots() const
    {
        ++callCount;
        std::lock_guard<std::mutex> g(m);

        if (!rootsAreValid)
        {
            rootVals = { 1, 2 };
            rootsAreValid = true;
        }

        return rootVals;
    }

    unsigned calls() const { return callCount; }

private:
    mutable std::mutex m;
    mutable std::atomic<unsigned> callCount{0};
    mutable bool rootsAreValid = false;
    mutable std::vector<double> rootVals{};
};

int main()
{
    static_assert(!std::is_copy_constructible_v<Polynomial>);
    Polynomial p;

    std::vector<std::thread> threads;

    for (int i = 0; i < 4; i++)
    {
        threads.emplace_back([&p] {
            for (int j = 0; j < 10'000; j++)
                p.roots();
        });
    }

    for (auto& t : threads)
        t.join();

    assert(p.calls() == 40'000);
}