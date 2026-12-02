#pragma once

#include <cstddef>
#include <cstdlib>
#include <cassert>
#include <algorithm>

// This should not be used with any types that allocate memory
template <typename T, size_t N>
struct StackVec{
    static constexpr size_t capacity = N;
    size_t size{};
    T data[N]{};

    constexpr auto& operator[](this auto& vec, size_t index){
        assert(index < vec.data.size());
        
        return vec.data[index];
    }

    constexpr auto* begin(this auto& vec){
        return vec.data;
    }

    constexpr auto* end(this auto& vec){
        return vec.data + vec.size;
    }

    constexpr void add(this auto& vec, const T& val){
        assert(vec.size < N);
    
        vec.data[vec.size] = val;
        vec.size += 1;
    }

    constexpr void remove(this auto& vec, size_t index){
        assert(index < vec.size);

        for(size_t i = index; i < vec.size; i++){
            vec.data[i] = vec.data[i + 1];
        }
        vec.size -= 1;
    }

    constexpr void remove(this auto& vec, T* ptr){
        const size_t index = ptr - vec.data;
        vec.remove(vec, index);
        return ptr;
    }

    constexpr void swap_remove(this auto& vec, size_t index){
        assert(index < vec.size);
    
        std::swap(vec.data[index], vec.data[vec.size - 1]);
        vec.size -= 1;
    }

    constexpr T* swap_remove(this auto& vec, T* ptr){
        const size_t index = ptr - vec.data;
        vec.swap_remove(vec, index);
        return ptr;
    }

    constexpr void clear(this auto& vec){
        vec.size = {};
    }

    constexpr bool empty(this const auto& vec){
        return vec.size == 0;
    }
    
    constexpr bool full(this const auto& vec){
        return vec.size == vec.capacity;
    }
};