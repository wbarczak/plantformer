#pragma once

#include <cassert>
#include <array>
#include <utility>

#include "Constants.hpp"
#include "ItemId.hpp"
#include "Items.hpp"

struct ItemStack{
    ItemId item_id{};
    int32_t count{};
};

struct Inventory{
    std::array<std::array<ItemStack, INVENTORY_ITEM_COUNT_ON_X_AXIS>, INVENTORY_ITEM_COUNT_ON_Y_AXIS> items;
};

bool inline stack_valid_item_count(ItemStack stack){
    return stack.count > 0 && stack.count <= MAX_STACK_SIZE;
}

bool inline stack_valid(ItemStack stack){
    return stack_valid_item_count(stack) || stack.item_id == ItemId::Air;
}

// Decreases a stack and returns a count of leftover items that could not be removed from it
int32_t inline stack_remove_clamped(ItemStack& stack, int32_t count = 1){
    assert(stack.item_id != ItemId::Air);

    if(stack.count <= count){
        count -= stack.count;
        stack = {};
        return count;
    }

    stack.count -= count;

    return 0;
}

// Attempts to decrease a stack, returns if it could
bool inline stack_remove_exact(ItemStack& stack, int32_t count = 1){
    if(stack.count >= count){
        stack_remove_clamped(stack, count);
        return true;
    }
    return false;
}

// Increases a stack and returns a count of leftover items that could not be added to it
int32_t inline stack_add_clamped(ItemStack& stack, int32_t count){
    assert(stack.item_id != ItemId::Air);

    const int32_t free = MAX_STACK_SIZE - stack.count;
    if(free >= count){
        stack.count += count;
        return 0;
    }

    stack.count = MAX_STACK_SIZE;
    return count - free;
}

// Attempts to increase a stack, returns if it could
bool inline stack_add_exact(ItemStack& stack, int32_t count){
    if(MAX_STACK_SIZE - stack.count >= count){
        stack_add_clamped(stack, 1);
        return true;
    }
    return false;
}

// If the stacks hold the same items moves as much as possible from stack2 to stack1, returns true if the other stack became empty
bool inline stack_merge(ItemStack& stack1, ItemStack& stack2){
    if(stack1.item_id != stack2.item_id || stack1.item_id == ItemId::Air){
        return false;
    }
    stack2.count = stack_add_clamped(stack1, stack2.count);

    if(stack2.count == 0){
        stack2 = {};
        return true;
    }

    return false;
}

// If the stacks hold the same items moves a specified amount from stack2 to stack1, returns if the whole amount was moved
bool inline stack_move_some(ItemStack& stack1, ItemStack& stack2, int32_t count){
    bool can_move = ((stack1.item_id == stack2.item_id && stack1.item_id != ItemId::Air)
        || (stack1.item_id == ItemId::Air && stack2.item_id != ItemId::Air))
        && stack2.count >= count;
    if(!can_move){
        return false;
    }

    stack1.item_id = stack2.item_id;
    const int32_t leftover = stack_add_clamped(stack1, count);
    stack2.count -= count - leftover;

    if(stack2.count == 0){
        stack2 = {};
        return true;
    }

    return false;
}

Inventory inline make_new_inventory(){
    Inventory inv;

    for(auto& row : inv.items){
        row.fill({});
    };

    inv.items[0][0] = {ItemId::TileDirt, 10};
    inv.items[0][1] = {ItemId::TilePlatform, 10};
    inv.items[0][2] = {ItemId::TileSpike, 10};
    inv.items[0][3] = {ItemId::TileCheckpoint, 10};

    return inv;
}

void inline inventory_pickup(Inventory& inv, ItemStack& stack){
    if(stack.item_id == ItemId::Air){
        return;
    }
    
    for(auto& row : inv.items){
        for(auto& inv_stack : row){
            if(stack_merge(inv_stack, stack)){
                return;
            }
        }
    }

    for(auto& row : inv.items){
        for(auto& inv_stack : row){
            if(inv_stack.item_id == ItemId::Air){
                std::swap(inv_stack, stack);
                return;
            }
        }
    }
}