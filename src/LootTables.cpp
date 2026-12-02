#include "LootTables.hpp"

#include <random>

#include "Global.hpp"

LootTableResults roll_loot_table(const LootTable& ltb){
    LootTableResults results;

    for(auto& pool : ltb){
        std::uniform_int_distribution<> pool_dist(0, pool.weights_total - 1);

        for(int32_t roll{}; roll < pool.rolls; roll++){
            int32_t weights_so_far{}, rolled_weight = pool_dist(global.rng);

            for(auto& entry : pool.entries){
                weights_so_far += entry.weight;

                if(weights_so_far > rolled_weight){
                    std::uniform_int_distribution<> item_dist(entry.min, entry.max);
                    if(entry.item_id == ItemId::Air){
                        break;
                    }
                    results.add(ItemStack{entry.item_id, item_dist(global.rng)});
                    break;
                }
            }
        }
    }

    return results;
}