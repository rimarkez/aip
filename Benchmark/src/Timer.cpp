#include "Timer.h"
#include <iostream>

namespace NBenchmark
{
CTimer::CTimer(const std::string& label)
    : m_label(label), m_startTime(std::chrono::steady_clock::now())
{
}

CTimer::~CTimer()
{
    const auto finish = std::chrono::steady_clock::now();
    const auto duration = std::chrono::duration_cast<std::chrono::microseconds>(finish - m_startTime);
    std::cout << m_label << ": " << duration.count() << " microseconds\n";
}
}
