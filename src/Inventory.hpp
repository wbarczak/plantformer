#pragma once

#include <cassert>
#include <array>

#include "Constants.hpp"
#include "ItemId.hpp"

struct ItemStack{
    ItemId item_id{};
    int32_t count{};

    bool valid(this const ItemStack& stack);
    bool empty(this const ItemStack& stack);
    int32_t free(this const ItemStack& stack);
    void add(this ItemStack& stack, int32_t count);
    void remove(this ItemStack& stack, int32_t count);
    bool can_merge(this const ItemStack& stack, const ItemStack& other);
    void merge_some(this ItemStack& stack, ItemStack& other, int32_t count);
    void merge(this ItemStack& stack, ItemStack& other);
};

struct Inventory{
    static constexpr size_t size = PLAYER_INVENTORY_X * PLAYER_INVENTORY_Y;
    ItemStack items[size];

    Inventory static make();

    auto& operator[](this auto& inv, size_t index){
        assert(index < inv.size);
        
        return inv.items[index];
    }

    auto& at(this auto& inv, size_t x, size_t y){
        const size_t i = y * PLAYER_INVENTORY_X + x;
        return inv[i];
    }

    auto* begin(this Inventory& inv){
        return inv.items;
    }

    auto* end(this Inventory& inv){
        return inv.items + inv.size;
    }

    int32_t space(this Inventory& inv, ItemId item_id);
    void add(this Inventory& inv, ItemStack& stack);
};