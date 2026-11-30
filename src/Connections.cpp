#include "Connections.hpp"

#include <cassert>

#include "ItemId.hpp"
#include "TileId.hpp"

bool static bundle_is_clear(Bundle bundle){
    return bundle.tile == TileId::Air && bundle.tree == TileId::Air && bundle.item == ItemId::Air && bundle.seed == ItemId::Air;
}

Connections make_connections(){
    Connections con;

    Bundle bundles[]{
        Bundle{}
    };

    for(auto& bundle : bundles){
        auto& tile = con.tile[bundle.tile];
        assert(bundle_is_clear(tile));
        tile = bundle;

        auto& tree = con.tree[bundle.tree];
        assert(bundle_is_clear(tree));
        tree = bundle;

        auto& item = con.item[bundle.item];
        assert(bundle_is_clear(item));
        item = bundle;

        auto& seed = con.seed[bundle.seed];
        assert(bundle_is_clear(seed));
        seed = bundle;
    }

    return con;
}