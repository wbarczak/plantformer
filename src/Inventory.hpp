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
    std::array<std::array<ItemStack, INVENTORY_ITEM_COUNT_ON_X_AXIS>, INVENTORY_ITEM_COUNT_ON_Y_AXIS> items;
};

Inventory make_new_inventory();
void inventory_pickup(Inventory& inv, ItemStack& stack);