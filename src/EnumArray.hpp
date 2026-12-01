#pragma once

#include <cstdlib>
#include <cassert>

template <typename ENUM, typename T, size_t N>
struct EnumArray{
    T data[N]{};

    constexpr auto& operator[](this auto& arr, ENUM e){
        auto i = static_cast<size_t>(e);
        assert(i < N);
        return arr.data[i];
    }
};