#pragma once

#include <cstddef>
#include <cstdlib>
#include <initializer_list>
#include <cassert>
#include <algorithm>

// This should not be used with any types that allocate memory
template <typename T, size_t N>
struct StackVector{
    T data[N]{};
    size_t size{};

    constexpr T& operator[](size_t i){
        assert(i < data.size());
        return data[i];
    }

    constexpr const T& operator[](size_t i) const {
        assert(i < data.size());
        return data[i];
    }

    constexpr T* begin(){
        return data;
    }

    constexpr const T* begin() const{
        return data;
    }

    constexpr T* end(){
        return data + size;
    }

    constexpr const T* end() const{
        return data + size;
    }
};

template <typename T, size_t N>
constexpr StackVector<T, N> make_stack_vector(std::initializer_list<T> list){
    assert(list.size() <= N);

    StackVector<T, N> vec{.size = list.size()};
    for(size_t i{}; i < list.size(); i++){
        vec.data[i] = list[i];
    }

    return vec;
}

template <typename T, size_t N>
constexpr void stack_vector_add(StackVector<T, N>& vec, T val){
    assert(vec.size < N);

    vec.data[vec.size] = val;
    vec.size += 1;
}

template <typename T, size_t N>
constexpr void stack_vector_remove(StackVector<T, N>& vec, size_t i){
    assert(i < vec.size);

    std::swap(vec.data[i], vec.data[vec.size - 1]);
    vec.size -= 1;
}

template <typename T, size_t N>
constexpr T* stack_vector_remove_by_ptr(StackVector<T, N>& vec, T* ptr){
    const size_t i = ptr - vec.data;
    stack_vector_remove(vec, i);
    return ptr;
}

template <typename T, size_t N>
constexpr void stack_vector_clear(StackVector<T, N>& vec){
    vec.size = {};
}

template <typename T, size_t N>
constexpr bool stack_vector_is_empty(StackVector<T, N>& vec){
    return vec.size == 0;
}

template <typename T, size_t N>
constexpr bool stack_vector_is_full(StackVector<T, N> vec){
    return vec.size == N;
}