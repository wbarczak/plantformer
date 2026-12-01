#include "LootTables.hpp"

#include <random>

#include "Global.hpp"

void static pool_calculate_total_weights(Pool& pool){
    pool.weights_total = {};
    for(auto& entry : pool.entries){
        pool.weights_total += entry.weight;
    }
}

LootTable static make_tile_loottable(ItemId tile, ItemId seed){
    LootTable ltb;

    Pool pool;
    pool.entries.add(Entry{tile});
    pool.entries.add(Entry{seed});

    pool_calculate_total_weights(pool);

    ltb.add(pool);

    return ltb;
}

LootTable static make_tree_loottable(ItemId tile, ItemId seed){
    LootTable ltb;

    Pool item_pool;
    item_pool.entries.add(Entry{.item_id = tile, .min = 2, .max = 5,});
    pool_calculate_total_weights(item_pool);

    Pool seed_pool;
    seed_pool.entries.add(Entry{seed});
    seed_pool.entries.add(Entry{ItemId::Air});
    pool_calculate_total_weights(seed_pool);

    ltb.add(item_pool);
    ltb.add(seed_pool);

    return ltb;
}

LootTables make_loot_tables(){
    LootTables ltb;

    ltb[TileId::Air] = {};
    ltb[TileId::Dirt] = make_tile_loottable(ItemId::Dirt, ItemId::SeedDirt);
    ltb[TileId::TreeDirt] = make_tree_loottable(ItemId::Dirt, ItemId::SeedDirt);
    ltb[TileId::Platform] = make_tile_loottable(ItemId::Platform, ItemId::SeedPlatform);
    ltb[TileId::TreePlatform] = make_tree_loottable(ItemId::Platform, ItemId::SeedPlatform);
    ltb[TileId::Spike] = make_tile_loottable(ItemId::Spike, ItemId::SeedSpike);
    ltb[TileId::TreeSpike] = make_tree_loottable(ItemId::Spike, ItemId::SeedSpike);
    ltb[TileId::Checkpoint] = make_tile_loottable(ItemId::Checkpoint, ItemId::SeedCheckpoint);
    ltb[TileId::TreeCheckpoint] = make_tree_loottable(ItemId::Checkpoint, ItemId::SeedCheckpoint);

    for(auto& loot : ltb.data){
        for(auto& pool : loot){
            pool_calculate_total_weights(pool);
        }
    }

    return ltb;
}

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
                    results.add(ItemStack{entry.item_id, item_dist(global.rng)});
                    break;
                }
            }
        }
    }

    return results;
}