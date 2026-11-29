#pragma once

#include <cstdlib>
#include <cassert>

template <typename ENUM, typename T, size_t N>
struct EnumArray{
    T data[N]{};

    constexpr T& operator[](ENUM e){
        auto i = static_cast<size_t>(e);
        assert(i < N);
        return data[i];
    }

    constexpr const T& operator[](ENUM e) const {
        auto i = static_cast<size_t>(e);
        assert(i < N);
        return data[i];
    }
};