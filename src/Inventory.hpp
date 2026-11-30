#pragma once

#include <cassert>
#include <array>

#include "Constants.hpp"
#include "ItemId.hpp"

struct ItemStack{
    ItemId item_id{};
    int32_t count{};
};

struct Inventory{
    std::array<std::array<ItemStack, INVENTORY_ITEM_COUNT_ON_X_AXIS>, INVENTORY_ITEM_COUNT_ON_Y_AXIS> items;
};

bool stack_valid_item_count(ItemStack stack);
bool stack_valid(ItemStack stack);
// Decreases a stack and returns a count of leftover items that could not be removed from it
int32_t stack_remove_clamped(ItemStack& stack, int32_t count = 1);
// Attempts to decrease a stack, returns if it could
bool stack_remove_exact(ItemStack& stack, int32_t count = 1);
// Increases a stack and returns a count of leftover items that could not be added to it
int32_t stack_add_clamped(ItemStack& stack, int32_t count);
// Attempts to increase a stack, returns if it could
bool stack_add_exact(ItemStack& stack, int32_t count);
// If the stacks hold the same items moves as much as possible from stack2 to stack1, returns true if the other stack became empty
bool stack_merge(ItemStack& stack1, ItemStack& stack2);
// If the stacks hold the same items moves a specified amount from stack2 to stack1, returns if the whole amount was moved
bool stack_move_some(ItemStack& stack1, ItemStack& stack2, int32_t count);

Inventory make_new_inventory();
void inventory_pickup(Inventory& inv, ItemStack& stack);