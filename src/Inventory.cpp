#include "Inventory.hpp"

#include <cassert>

#include "Global.hpp"

bool stack_valid_item_count(ItemStack stack){
    return stack.count > 0 && stack.count <= global.items[stack.item_id].stack_size;
}

bool stack_valid(ItemStack stack){
    return stack_valid_item_count(stack) || stack.item_id == ItemId::Air;
}

int32_t stack_remove_clamped(ItemStack& stack, int32_t count){
    assert(stack.item_id != ItemId::Air);

    if(stack.count <= count){
        count -= stack.count;
        stack = {};
        return count;
    }

    stack.count -= count;

    return 0;
}

bool stack_remove_exact(ItemStack& stack, int32_t count){
    if(stack.count >= count){
        stack_remove_clamped(stack, count);
        return true;
    }
    return false;
}

int32_t stack_add_clamped(ItemStack& stack, int32_t count){
    assert(stack.item_id != ItemId::Air);

    const int32_t free = global.items[stack.item_id].stack_size - stack.count;
    if(free >= count){
        stack.count += count;
        return 0;
    }

    stack.count = global.items[stack.item_id].stack_size;
    return count - free;
}

// Attempts to increase a stack, returns if it could
bool stack_add_exact(ItemStack& stack, int32_t count){
    if(global.items[stack.item_id].stack_size - stack.count >= count){
        stack_add_clamped(stack, 1);
        return true;
    }
    return false;
}

bool stack_merge(ItemStack& stack1, ItemStack& stack2){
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

bool stack_move_some(ItemStack& stack1, ItemStack& stack2, int32_t count){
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

Inventory make_new_inventory(){
    Inventory inv;

    for(auto& row : inv.items){
        row.fill({});
    };

    inv.items[0][0] = {ItemId::Dirt, 10};
    inv.items[0][1] = {ItemId::Platform, 10};
    inv.items[0][2] = {ItemId::Spike, 10};
    inv.items[0][3] = {ItemId::Checkpoint, 10};

    return inv;
}

void inventory_pickup(Inventory& inv, ItemStack& stack){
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