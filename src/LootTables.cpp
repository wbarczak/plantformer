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
    stack_vector_add(pool.entries, Entry{tile});
    stack_vector_add(pool.entries, Entry{seed});

    pool_calculate_total_weights(pool);

    stack_vector_add(ltb, pool);

    return ltb;
}

LootTable static make_tree_loottable(ItemId tile, ItemId seed){
    LootTable ltb;

    Pool item_pool;
    stack_vector_add(item_pool.entries, Entry{.item_id = tile, .min = 2, .max = 5,});
    pool_calculate_total_weights(item_pool);

    Pool seed_pool;
    stack_vector_add(seed_pool.entries, Entry{seed});
    stack_vector_add(seed_pool.entries, Entry{ItemId::Air});
    pool_calculate_total_weights(seed_pool);

    stack_vector_add(ltb, item_pool);
    stack_vector_add(ltb, seed_pool);

    return ltb;
}

LootTables make_loot_tables(){
    LootTables ltb;

    ltb[TileId::Air] = {};
    ltb[TileId::Dirt] = make_tile_loottable(ItemId::TileDirt, ItemId::SeedTileDirt);
    ltb[TileId::TreeDirt] = make_tree_loottable(ItemId::TileDirt, ItemId::SeedTileDirt);
    ltb[TileId::Platform] = make_tile_loottable(ItemId::TilePlatform, ItemId::SeedTilePlatform);
    ltb[TileId::TreePlatform] = make_tree_loottable(ItemId::TilePlatform, ItemId::SeedTilePlatform);
    ltb[TileId::Spike] = make_tile_loottable(ItemId::TileSpike, ItemId::SeedTileSpike);
    ltb[TileId::TreeSpike] = make_tree_loottable(ItemId::TileSpike, ItemId::SeedTileSpike);
    ltb[TileId::Checkpoint] = make_tile_loottable(ItemId::TileCheckpoint, ItemId::SeedTileCheckpoint);
    ltb[TileId::TreeCheckpoint] = make_tree_loottable(ItemId::TileCheckpoint, ItemId::SeedTileCheckpoint);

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
                    stack_vector_add(results, ItemStack{entry.item_id, item_dist(global.rng)});
                    break;
                }
            }
        }
    }

    return results;
}