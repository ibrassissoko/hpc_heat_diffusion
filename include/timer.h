#pragma once

#include <chrono>

namespace heat {

class Timer {
public:
    Timer();
    void reset();
    [[nodiscard]] double elapsed_sec() const;

private:
    using Clock = std::chrono::steady_clock;
    Clock::time_point start_{};
};

}  // namespace heat
