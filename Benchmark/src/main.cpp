#include "Timer.h"
#include <algorithm>
#include <deque>
#include <iostream>
#include <iterator>
#include <type_traits>
#include <list>
#include <numeric>
#include <string>
#include <vector>

template<class Container>
void RunContainerScenarios(const std::string& name, std::size_t n)
{
    std::cout << "\n[" << name << ", N=" << n << "]\n";
    {
        Container c;
        NBenchmark::CTimer timer("insert back");
        for (std::size_t i = 0; i < n; ++i) c.push_back(static_cast<int>(i));
    }
    {
        Container c;
        NBenchmark::CTimer timer("insert front");
        for (std::size_t i = 0; i < n; ++i) c.insert(c.begin(), static_cast<int>(i));
    }
    {
        Container c;
        for (std::size_t i = 0; i < n; ++i) c.push_back(static_cast<int>(i));
        NBenchmark::CTimer timer("insert middle (including position search)");
        auto it = c.begin();
        std::advance(it, static_cast<typename Container::difference_type>(n / 2));
        c.insert(it, -1);
    }
    {
        Container c;
        for (std::size_t i = 0; i < n; ++i) c.push_back(static_cast<int>(i));
        volatile long long sum = 0;
        NBenchmark::CTimer timer("sequential traversal");
        for (int value : c) sum += value;
        (void)sum;
    }
    {
        Container c;
        for (std::size_t i = 0; i < n; ++i) c.push_back(static_cast<int>(i));
        NBenchmark::CTimer timer("erase even values");
        if constexpr (std::is_same_v<Container, std::vector<int>>)
        {
            c.erase(std::remove_if(c.begin(), c.end(), [](int x) { return x % 2 == 0; }), c.end());
        }
        else
        {
            for (auto it = c.begin(); it != c.end(); )
                if (*it % 2 == 0) it = c.erase(it); else ++it;
        }
    }
}

void RunVectorCapacity(std::size_t n)
{
    {
        std::vector<int> v;
        std::size_t changes = 0, previous = v.capacity();
        NBenchmark::CTimer timer("vector push_back without reserve");
        for (std::size_t i = 0; i < n; ++i)
        {
            v.push_back(static_cast<int>(i));
            if (v.capacity() != previous) { ++changes; previous = v.capacity(); }
        }
        std::cout << "capacity changes (without reserve): " << changes << '\n';
    }
    {
        std::vector<int> v;
        v.reserve(n);
        std::size_t changes = 0, previous = v.capacity();
        NBenchmark::CTimer timer("vector push_back with reserve");
        for (std::size_t i = 0; i < n; ++i)
        {
            v.push_back(static_cast<int>(i));
            if (v.capacity() != previous) { ++changes; previous = v.capacity(); }
        }
        std::cout << "capacity changes (with reserve): " << changes << '\n';
    }
}

int main(int argc, char* argv[])
{
    std::vector<std::size_t> sizes = {1000, 10000, 100000};
    if (argc == 2 && std::string(argv[1]) == "--quick") sizes = {1000, 10000};

    for (auto n : sizes)
    {
        RunContainerScenarios<std::vector<int>>("vector", n);
        RunContainerScenarios<std::list<int>>("list", n);
        RunContainerScenarios<std::deque<int>>("deque", n);
        RunVectorCapacity(n);
    }
    return 0;
}
