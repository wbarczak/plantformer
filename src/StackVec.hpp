#pragma once

#include <cstddef>
#include <cstdlib>
#include <cassert>
#include <algorithm>
#include <initializer_list>

// This should not be used with any types that allocate memory
template <typename T, size_t N>
struct StackVec final{
    static constexpr size_t capacity = N;
    size_t size{};
    T data[N]{};

    constexpr StackVec() = default;

    constexpr StackVec(std::initializer_list<T> list){
        auto& vec = *this;
        assert(vec.capacity >= list.size());

        for(auto& it : list){
            vec.add(it);
        }
    }

    constexpr StackVec(const StackVec& other){
        auto& vec = *this;

        for(auto& it : other){
            vec.add(it);
        }
    }

    StackVec constexpr static make(size_t size, const T& fill){
        assert(capacity >= size);
        StackVec vec;

        for(size_t i{}; i < size; i++){
            vec.add(fill);
        }

        return vec;
    }

    constexpr const StackVec& operator=(this auto& vec, const StackVec& other){
        if(&vec == &other){
            return;
        }

        vec.clear();
        for(auto& it : other){
            vec.add(it);
        }

        return vec;
    }

    constexpr const StackVec& operator=(this auto& vec, std::initializer_list<T> list){
        assert(vec.capacity >= list.size());

        vec.clear();
        for(auto& it : list){
            vec.add(it);
        }

        return vec;
    }

    constexpr auto& operator[](this auto& vec, size_t index){
        assert(index < vec.size);
        
        return vec.data[index];
    }

    constexpr auto* begin(this auto& vec){
        return vec.data;
    }

    constexpr auto* end(this auto& vec){
        return vec.data + vec.size;
    }

    constexpr auto& front(this auto& vec){
        return vec[0];
    }

    constexpr auto& back(this auto& vec){
        return vec[vec.size - 1];
    }

    constexpr void add(this auto& vec, const T& val){
        assert(vec.size < N);
    
        vec.data[vec.size] = val;
        vec.size += 1;
    }

    constexpr size_t free_capacity(this auto& vec){
        return vec.capacity - vec.size;
    }

    constexpr void remove(this auto& vec, size_t index){
        assert(index < vec.size);

        for(size_t i = index; i + 1 < vec.size; i++){
            vec.data[i] = vec.data[i + 1];
        }
        vec.size -= 1;
    }

    constexpr T* remove(this auto& vec, T* ptr){
        const size_t index = ptr - vec.data;
        vec.remove(index);
        return ptr;
    }

    constexpr void swap_remove(this auto& vec, size_t index){
        assert(index < vec.size);
    
        if(index != vec.size - 1){
            std::swap(vec.data[index], vec.data[vec.size - 1]);
        }
        
        vec.size -= 1;
    }

    constexpr T* swap_remove(this auto& vec, T* ptr){
        const size_t index = ptr - vec.data;
        vec.swap_remove(index);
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