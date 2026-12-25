#pragma once
#include <chrono>
#include <ctime>

namespace Engine {
    class Timer
    {
        public:
            Timer();

            void Reset();
            void Tick();

            double DeltaSeconds()const{return m_delta;}
            double ElapsedSeconds()const{return m_elapsed;}


        private:
            using Clock = std::chrono::steady_clock;

            Clock::time_point m_start;
            Clock::time_point m_previous;
            
            double m_delta{0.0};
            double m_elapsed{0.0};
    };
}