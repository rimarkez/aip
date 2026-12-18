#include "Converter.h"
#include <cmath>
#include <functional>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

struct TestCase
{
    std::string name;
    std::function<int()> function;
};

class CFixture
{
public:
    void AddTest(const std::string& name, std::function<int()> test)
    {
        tests.push_back({name, std::move(test)});
    }

    int Run()
    {
        int passed = 0;
        int failed = 0;
        std::cout << "Running " << tests.size() << " tests...\n";
        for (const auto& test : tests)
        {
            try
            {
                if (test.function() == 0)
                {
                    ++passed;
                    std::cout << "[PASS] " << test.name << '\n';
                }
                else
                {
                    ++failed;
                    std::cout << "[FAIL] " << test.name << '\n';
                }
            }
            catch (const std::exception& e)
            {
                ++failed;
                std::cout << "[FAIL] " << test.name << ": " << e.what() << '\n';
            }
        }
        std::cout << "Results: " << passed << " passed, " << failed << " failed\n";
        return failed == 0 ? 0 : 1;
    }
private:
    std::vector<TestCase> tests;
};

using NConverter::EConversionType;
using NConverter::Convert;

bool Near(double a, double b, double eps = 1e-9)
{
    return std::fabs(a - b) <= eps * (1.0 + std::fabs(b));
}

int TestAllForwardConversions()
{
    return Near(Convert(1500, EConversionType::MillimeterToMeter), 1.5) &&
           Near(Convert(150, EConversionType::CentimeterToMeter), 1.5) &&
           Near(Convert(15, EConversionType::DecimeterToMeter), 1.5) &&
           Near(Convert(1500, EConversionType::MeterToKilometer), 1.5) ? 0 : 1;
}

int TestAllReverseConversions()
{
    return Near(Convert(1.5, EConversionType::MeterToMillimeter), 1500) &&
           Near(Convert(1.5, EConversionType::MeterToCentimeter), 150) &&
           Near(Convert(1.5, EConversionType::MeterToDecimeter), 15) &&
           Near(Convert(1.5, EConversionType::KilometerToMeter), 1500) ? 0 : 1;
}

int TestZeroIsValid()
{
    for (int i = 0; i < 8; ++i)
        if (Convert(0.0, static_cast<EConversionType>(i)) != 0.0) return 1;
    return 0;
}

int TestNegativeInputAndMessage()
{
    try { Convert(-1.0, EConversionType::MeterToMillimeter); }
    catch (const std::invalid_argument& e)
    {
        return std::string(e.what()) == "Input value must be non-negative" ? 0 : 1;
    }
    return 1;
}

int TestUnsupportedType()
{
    try { Convert(1.0, EConversionType::UnsupportedConversion); }
    catch (const std::invalid_argument&) { return 0; }
    return 1;
}

int TestRoundTrips()
{
    const double values[] = {0.0, 1.0, 0.001, 123456.789};
    const EConversionType forward[] = {
        EConversionType::MillimeterToMeter, EConversionType::CentimeterToMeter,
        EConversionType::DecimeterToMeter, EConversionType::MeterToKilometer
    };
    const EConversionType reverse[] = {
        EConversionType::MeterToMillimeter, EConversionType::MeterToCentimeter,
        EConversionType::MeterToDecimeter, EConversionType::KilometerToMeter
    };
    for (double value : values)
        for (int i = 0; i < 4; ++i)
            if (!Near(Convert(Convert(value, forward[i]), reverse[i]), value, 1e-8))
                return 1;
    return 0;
}

int TestNaNRejected()
{
    try { Convert(std::nan(""), EConversionType::MeterToMillimeter); }
    catch (const std::invalid_argument&) { return 0; }
    return 1;
}

int TestInfinityRejected()
{
    try { Convert(std::numeric_limits<double>::infinity(), EConversionType::MeterToMillimeter); }
    catch (const std::invalid_argument&) { return 0; }
    return 1;
}

int main()
{
    CFixture fixture;
    fixture.AddTest("TestAllForwardConversions", TestAllForwardConversions);
    fixture.AddTest("TestAllReverseConversions", TestAllReverseConversions);
    fixture.AddTest("TestZeroIsValid", TestZeroIsValid);
    fixture.AddTest("TestNegativeInputAndMessage", TestNegativeInputAndMessage);
    fixture.AddTest("TestUnsupportedType", TestUnsupportedType);
    fixture.AddTest("TestRoundTrips", TestRoundTrips);
    fixture.AddTest("TestNaNRejected", TestNaNRejected);
    fixture.AddTest("TestInfinityRejected", TestInfinityRejected);
    return fixture.Run();
}
