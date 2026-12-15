#include "Inventory.hpp"

#include <cassert>
#include <algorithm>

#include "Global.hpp"
#include "ItemId.hpp"
#include "TileId.hpp"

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

    inv.items[0] = {ItemId::Water, 1000};
    // inv.items[0] = {ItemId::Dirt, 1000};
    // inv.items[1] = {ItemId::WoodenPlatform, 1000};
    // inv.items[2] = {ItemId::IronSpike, 1000};
    // inv.items[3] = {ItemId::FlowerCheckpoint, 1000};
    // inv.items[4] = {ItemId::SeedDirt, 1000};
    // inv.items[5] = {ItemId::SeedWoodenPlatform, 1000}; 
    // inv.items[6] = {ItemId::SeedIronSpike, 1000};
    // inv.items[7] = {ItemId::SeedFlowerCheckpoint, 1000};
    // inv.items[8] = {ItemId::BlackBlock, 1000};
    // inv.items[9] = {ItemId::SeedBlackBlock, 1000};
    // inv.items[10] = {ItemId::DarkBlueBlock, 1000};
    // inv.items[11] = {ItemId::SeedDarkBlueBlock, 1000};
    // inv.items[12] = {ItemId::DarkGreenBlock, 1000};
    // inv.items[13] = {ItemId::SeedDarkGreenBlock, 1000};
    // inv.items[14] = {ItemId::TurquoiseBlock, 1000};
    // inv.items[15] = {ItemId::SeedTurquoiseBlock, 1000};
    // inv.items[16] = {ItemId::DarkRedBlock, 1000};
    // inv.items[17] = {ItemId::SeedDarkRedBlock, 1000};
    // inv.items[18] = {ItemId::PurpleBlock, 1000};
    // inv.items[19] = {ItemId::SeedPurpleBlock, 1000};
    // inv.items[20] = {ItemId::OrangeBlock, 1000};
    // inv.items[21] = {ItemId::SeedOrangeBlock, 1000};
    // inv.items[22] = {ItemId::GrayBlock, 1000};
    // inv.items[23] = {ItemId::SeedGrayBlock, 1000};
    // inv.items[24] = {ItemId::LilacBlock, 1000};
    // inv.items[25] = {ItemId::SeedLilacBlock, 1000};
    // inv.items[26] = {ItemId::BlueBlock, 1000};
    // inv.items[27] = {ItemId::SeedBlueBlock, 1000};
    // inv.items[28] = {ItemId::GreenBlock, 1000};
    // inv.items[29] = {ItemId::SeedGreenBlock, 1000};
    // inv.items[30] = {ItemId::CyanBlock, 1000};
    // inv.items[31] = {ItemId::SeedCyanBlock, 1000};
    // inv.items[32] = {ItemId::RedBlock, 1000};
    // inv.items[33] = {ItemId::SeedRedBlock, 1000};
    // inv.items[34] = {ItemId::PinkBlock, 1000};
    // inv.items[35] = {ItemId::SeedPinkBlock, 1000};
    // inv.items[36] = {ItemId::YellowBlock, 1000};
    // inv.items[37] = {ItemId::SeedYellowBlock, 1000};
    // inv.items[38] = {ItemId::WhiteBlock, 1000};
    // inv.items[39] = {ItemId::SeedWhiteBlock, 1000};
    // inv.items[40] = {ItemId::Foliage, 1000};
    // inv.items[41] = {ItemId::SeedFoliage, 1000};
    // inv.items[42] = {ItemId::Log, 1000};
    // inv.items[43] = {ItemId::SeedLog, 1000};
    // inv.items[44] = {ItemId::Grass, 1000};
    // inv.items[45] = {ItemId::SeedGrass, 1000};
    // inv.items[46] = {ItemId::Stone, 1000};
    // inv.items[47] = {ItemId::SeedStone, 1000};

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