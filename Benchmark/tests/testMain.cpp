#include "Sorting.h"
#include <algorithm>
#include <iostream>
#include <random>
#include <string>
#include <vector>

struct TestCase { std::string name; int (*run)(); };

int TestEmptyVector()
{
    std::vector<int> v;
    NBenchmark::BubbleSortClassic(v);
    return std::is_sorted(v.begin(), v.end()) ? 0 : 1;
}
int TestOneElement()
{
    std::vector<int> v{42};
    NBenchmark::BubbleSortClassic(v);
    return std::is_sorted(v.begin(), v.end()) ? 0 : 1;
}
int TestTwoElements()
{
    std::vector<int> v{2, 1};
    NBenchmark::BubbleSortClassic(v);
    return std::is_sorted(v.begin(), v.end()) ? 0 : 1;
}
int TestIntegerSorting()
{
    std::vector<int> v{5, -1, 8, 0, 5, 2};
    auto expected = v;
    std::sort(expected.begin(), expected.end());
    NBenchmark::BubbleSortClassic(v);
    return v == expected && std::is_sorted(v.begin(), v.end()) ? 0 : 1;
}
int TestDoubleSorting()
{
    std::vector<double> v{3.5, -2.0, 0.1, 3.5};
    NBenchmark::BubbleSortClassic(v);
    return std::is_sorted(v.begin(), v.end()) ? 0 : 1;
}
int TestStringSorting()
{
    std::vector<std::string> v{"pear", "apple", "orange"};
    NBenchmark::BubbleSortClassic(v);
    return std::is_sorted(v.begin(), v.end()) ? 0 : 1;
}


int TestSameInputForBothAlgorithms()
{
    std::vector<int> original(2000);
    std::mt19937 rng(12345);
    std::uniform_int_distribution<int> dist(-10000, 10000);
    for (auto& value : original) value = dist(rng);

    auto bubble = original;
    auto standard = original;
    NBenchmark::BubbleSortClassic(bubble);
    NBenchmark::StdSort(standard);
    return bubble == standard && std::is_sorted(bubble.begin(), bubble.end()) ? 0 : 1;
}

int main()
{
    const std::vector<TestCase> tests = {
        {"Empty vector", TestEmptyVector},
        {"One element", TestOneElement},
        {"Two elements", TestTwoElements},
        {"Integer sorting", TestIntegerSorting},
        {"Double sorting", TestDoubleSorting},
        {"String sorting", TestStringSorting},
        {"Same input: bubble vs std::sort", TestSameInputForBothAlgorithms}
    };
    int passed = 0, failed = 0;
    std::cout << "Running " << tests.size() << " tests...\n";
    for (const auto& test : tests)
    {
        if (test.run() == 0) { ++passed; std::cout << "[PASS] " << test.name << '\n'; }
        else { ++failed; std::cout << "[FAIL] " << test.name << '\n'; }
    }
    std::cout << "Results: " << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
