#include "Inventory.hpp"

#include <cassert>
#include <algorithm>

#include "Global.hpp"
#include "ItemId.hpp"

bool ItemStack::valid(this const ItemStack& stack){
    return (stack.count > 0 && stack.count <= global.items[stack.item_id].stack_size)
        || (stack.item_id == ItemId::Air && stack.count == 0);
}

bool ItemStack::empty(this const ItemStack& stack){
    return stack.item_id == ItemId::Air;
}

int32_t ItemStack::free(this const ItemStack& stack){
    return global.items[stack.item_id].stack_size - stack.count;
}

void ItemStack::add(this ItemStack& stack, int32_t count){
    assert(stack.free() >= count && !stack.empty());

    stack.count += count;
}

void ItemStack::remove(this ItemStack& stack, int32_t count){
    assert(stack.count >= count);

    stack.count -= count;

    if(!stack.count){
        stack = {};
    }
}

bool ItemStack::can_merge(this const ItemStack& stack, const ItemStack& other){
    return stack.item_id == other.item_id || (stack.empty() && !other.empty());
}

void ItemStack::merge_some(this ItemStack& stack, ItemStack& other, int32_t count){
    assert(other.count >= count && stack.free() >= count && stack.can_merge(other));

    stack.item_id = other.item_id;
    stack.add(count);
    other.remove(count);
}

void ItemStack::merge(this ItemStack& stack, ItemStack& other){
    const int32_t count = std::min(stack.free(), other.count);
    stack.merge_some(other, count);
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
            if(inv_stack.item_id != stack.item_id){
                continue;
            }
            inv_stack.merge(stack);

            if(stack.empty()){
                return;
            }
        }
    }

    for(auto& row : inv.items){
        for(auto& inv_stack : row){
            if(inv_stack.item_id == ItemId::Air){
                inv_stack.merge(stack);
                return;
            }
        }
    }
}