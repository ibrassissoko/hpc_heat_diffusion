#include "timer.h"

namespace heat {

Timer::Timer() : start_(Clock::now()) {}

void Timer::reset() {
    start_ = Clock::now();
}

double Timer::elapsed_sec() const {
    return std::chrono::duration<double>(Clock::now() - start_).count();
}

}  // namespace heat
