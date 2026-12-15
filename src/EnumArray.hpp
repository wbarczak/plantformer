#pragma once

#include <cstdlib>
#include <cassert>

#ifdef CHECK
#include <type_traits>
#endif

template <typename ENUM, typename T, size_t N>
struct EnumArray{
    T data[N]{};
    #ifdef CHECK
    bool checklist[N]{};
    #endif

    template <typename Self>
    constexpr auto& operator[](this Self& arr, ENUM e){
        auto i = static_cast<size_t>(e);
        assert(i < N);
        #ifdef CHECK
        if constexpr(!std::is_const_v<Self>){
            arr.checklist[i] = true;
        }
        #endif
        return arr.data[i];
    }

    constexpr void check(this const auto& arr){
        #ifdef CHECK
        auto missing_entry = [](size_t index){ assert(index == size_t(-1) && "EnumArray missing entry"); };
        for(size_t i{}; i < sizeof(checklist) / sizeof(checklist[0]); i++){
            if(!arr.checklist[i]){
                missing_entry(i);
            }
        }
        #endif
    }
};