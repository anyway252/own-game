#include <Engine/timer.hpp>
#include <chrono>

namespace Engine
{
    Timer::Timer()
    {
        Reset();
    }

    void Timer::Reset()
    {
        auto now = Clock::now();

        m_start = now;
        m_previous = now;

        m_delta = 0.0;
        m_elapsed = 0.0;
    }

    void Timer::Tick()
    {
        auto now = Clock::now();

        m_delta = std::chrono::duration<double>(now - m_previous).count();
        m_elapsed = std::chrono::duration<double>(now - m_start).count();

        m_previous = now;
    }
}

