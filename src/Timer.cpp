#include "Timer.hpp"

#include <algorithm>

#include "Global.hpp"

Timer Timer::make(float duration)
{
    Timer timer;
    timer.begin(duration);
    return timer;
}

void Timer::begin(this Timer& timer, float duration){
    timer.start = global.elapsed;
    timer.duration = duration;
}

float Timer::progress(this const Timer& timer){
    if(!timer.duration){
        return 1.f;
    }
    return std::min(1.f, timer.time_passed() / timer.duration);
}

bool Timer::done(this const Timer& timer){
    return timer.progress() >= 1.f;
}

void Timer::restart(this Timer& timer){
    timer.start = global.elapsed;
}

int32_t Timer::count_cycles(this Timer& timer){
    int32_t completions{};
    while(!timer.done()){
        timer.start += timer.duration;
        completions += 1;
    }
    return completions;
}

float Timer::end_time(this const Timer& timer){
    return timer.start + timer.duration;
}

float Timer::time_passed(this const Timer& timer){
    return global.elapsed - timer.start;
}

float Timer::time_left(this const Timer& timer){
    return std::max(0.f, timer.duration - timer.time_passed());
}