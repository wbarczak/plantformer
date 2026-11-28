#include "Loottables.hpp"
#include "Global.hpp"

ItemStack roll_loottable(const LootTable& ltb){
    std::uniform_int_distribution<> dist(0, ltb.weights_total - 1);
    int32_t weights_done{}, number = dist(global.rng);
    for(auto& chance : ltb.chances){
        weights_done += chance.weight;
        if(weights_done < number){
            std::uniform_int_distribution<> dist2(chance.min, chance.max);
            return ItemStack{chance.item, dist2(global.rng)};
        }
    }

    return {};
}