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
    return (stack.item_id == other.item_id && !stack.empty()) || (stack.empty() && !other.empty());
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

Inventory Inventory::make(){
    Inventory inv{.items = {}};

    inv.items[0] = {ItemId::Dirt, 1000};
    inv.items[1] = {ItemId::WoodenPlatform, 1000};
    inv.items[2] = {ItemId::IronSpike, 1000};
    inv.items[3] = {ItemId::FlowerCheckpoint, 1000};
    inv.items[4] = {ItemId::SeedDirt, 1000};
    inv.items[5] = {ItemId::SeedWoodenPlatform, 1000};
    inv.items[6] = {ItemId::SeedIronSpike, 1000};
    inv.items[7] = {ItemId::SeedFlowerCheckpoint, 1000};

    return inv;
}

int32_t Inventory::space(this Inventory& inv, ItemId item_id){
    int32_t count{};

    for(auto& stack : inv.items){
        if(stack.item_id == item_id){
            count += stack.free();
        }
        else if(stack.empty()){
            count += global.items[item_id].stack_size;
        }
    }

    return count;
}

void Inventory::add(this Inventory& inv, ItemStack& stack){
    assert(!stack.empty());

    ItemStack* empty = nullptr;

    for(auto& inv_stack : inv.items){
        if(!empty && inv_stack.empty()){
            empty = &inv_stack;
        }

        if(inv_stack.item_id != stack.item_id){
            continue;
        }

        inv_stack.merge(stack);

        if(stack.empty()){
            return;
        }
    }

    if(empty){
        empty->merge(stack);
    }
}