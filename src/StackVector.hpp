#pragma once

#include <cstddef>
#include <cstdlib>
#include <initializer_list>
#include <cassert>
#include <algorithm>

// This should not be used with any types that allocate memory
template <typename T, size_t N>
struct StackVector{
    static constexpr size_t capacity = N;
    T data[N]{};
    size_t size{};

    constexpr auto& operator[](this auto& vec, size_t i){
        assert(i < vec.data.size());
        return vec.data[i];
    }

    constexpr auto* begin(this auto& vec){
        return vec.data;
    }

    constexpr auto* end(this auto& vec){
        return vec.data + vec.size;
    }

    constexpr void add(this auto& vec, T val){
        assert(vec.size < N);
    
        vec.data[vec.size] = val;
        vec.size += 1;
    }

    constexpr void remove(this auto& vec, size_t i){
        assert(i < vec.size);
    
        std::swap(vec.data[i], vec.data[vec.size - 1]);
        vec.size -= 1;
    }

    constexpr T* remove(this auto& vec, T* ptr){
        const size_t i = ptr - vec.data;
        stack_vector_remove(vec, i);
        return ptr;
    }

    constexpr void clear(this auto& vec){
        vec.size = {};
    }

    constexpr bool empty(this auto& vec){
        return vec.size == 0;
    }
    
    constexpr bool full(this auto& vec){
        return vec.size == vec.capacity;
    }
};