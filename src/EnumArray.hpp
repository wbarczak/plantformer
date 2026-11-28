#pragma once

#include <cstdlib>
#include <array>
#include <cassert>

template <typename ENUM, typename T, size_t N>
struct EnumArray{
    std::array<T, N> data;

    constexpr T& operator[](ENUM e){
        auto i = static_cast<size_t>(e);
        assert(i < data.size());
        return data[i];
    }

    constexpr const T& operator[](ENUM e) const {
        auto i = static_cast<size_t>(e);
        assert(i < data.size());
        return data[i];
    }
};