#pragma once

#include <cstdint>

struct Timer{
    float start{}, duration{};

    Timer static make(float duration);
    void begin(this Timer& timer, float duration);
    float progress(this const Timer& timer);
    bool done(this const Timer& timer);
    void restart(this Timer& timer);
    // The returned int is a number of cycles that were completed
    int32_t count_cycles(this Timer& timer);
    float end_time(this const Timer& timer);
    float time_passed(this const Timer& timer);
    float time_left(this const Timer& timer);
};