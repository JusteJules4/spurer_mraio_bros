#include "../include/game.h"

sfVector2i overworld_tileset(tile_type_t type)
{
    if (type < TREE_LEAVES_1_LEFT) {
        if (type <= BULLET_HEAD)
            return (sfVector2i){(type % 8) * 16, 0};
        if (type <= BULLET_MIDDLE)
            return (sfVector2i){(type % 8) * 16, 16};
        if (type <= BULLET_BOTTOM) {
            if (type == BULLET_BOTTOM)
                return (sfVector2i){112, 32};
            return (sfVector2i){(type % 8) * 16, 32};
        }
        if (type <= THING_4_BOTTOM)
            return (sfVector2i){((1 + type) % 8) * 16, 48};
    }
    if (type < CLOUD_TOP_LEFT) {
        if (type <= PIPE_HEAD_RIGHT) {
            return (sfVector2i){((type - 29) % 9) * 16, 128};
        }
        if (type <= PIPE_SIDE_RIGHT) {
            if (type >= LITTLE_TREE)
                return (sfVector2i){((1 + (type - 29)) % 9) * 16, 144};
            return (sfVector2i){((type - 29) % 9) * 16, 144};
        }
        if (type <= FLAGPOLE_TOP) {
            if (type >= PIPE_HEAD_RIGHT_GROUND)
                return (sfVector2i){((3 + (type) - 29) % 9) * 16, 160};
            return (sfVector2i){((1 + (type - 29)) % 9) * 16, 160};
        }
        if (type <= FLAGPOLE)
            return (sfVector2i){((3 + (type - 29)) % 9) * 16, 176};
    }
    if (type < SURPRISE_BLOCK) {
        if (type <= SMALL_CLOUD)
            return (sfVector2i){((type - 62) % 5) * 16, 320};
        if (type <= WATER_BRIDGE)
            return (sfVector2i){((type - 62) % 5) * 16, 336};
    }
    if (type < TILE_COUNT) {
        if (type == SURPRISE_BLOCK)
            return (sfVector2i){0, 352};
        if (type <= SURPRISE_BLOCK_SOLID)
            return (sfVector2i){48, 352};
        if (type == COIN)
            return (sfVector2i){0, 368};
        if (type == AXE)
            return (sfVector2i){0, 384};
    }
}

sfVector2i underground_tileset(tile_type_t type)
{
    if (type < TREE_LEAVES_1_LEFT) {
        if (type <= BULLET_HEAD)
            return (sfVector2i){128 + (type % 8) * 16, 0};
        if (type <= BULLET_MIDDLE)
            return (sfVector2i){128 + (type % 8) * 16, 16};
        if (type <= BULLET_BOTTOM) {
            if (type == BULLET_BOTTOM)
                return (sfVector2i){240, 32};
            return (sfVector2i){128 + (type % 8) * 16, 32};
        }
        if (type <= THING_4_BOTTOM)
            return (sfVector2i){128 + ((1 + type) % 8) * 16, 48};
    }
    if (type < CLOUD_TOP_LEFT) {
        if (type <= PIPE_HEAD_RIGHT) {
            return (sfVector2i){144 + ((type - 29) % 9) * 16, 128};
        }
        if (type <= PIPE_SIDE_RIGHT) {
            if (type >= LITTLE_TREE)
                return (sfVector2i){144 + ((1 + (type - 29)) % 9) * 16, 144};
            return (sfVector2i){144 + ((type - 29) % 9) * 16, 144};
        }
        if (type <= FLAGPOLE_TOP) {
            if (type >= PIPE_HEAD_RIGHT_GROUND)
                return (sfVector2i){144 + ((3 + (type) - 29) % 9) * 16, 160};
            return (sfVector2i){144 + ((1 + (type - 29)) % 9) * 16, 160};
        }
        if (type <= FLAGPOLE)
            return (sfVector2i){144 + ((3 + (type - 29)) % 9) * 16, 176};
    }
    if (type < SURPRISE_BLOCK) {
        if (type <= SMALL_CLOUD)
            return (sfVector2i){80 + ((type - 62) % 5) * 16, 320};
        if (type <= WATER_BRIDGE)
            return (sfVector2i){80 + ((type - 62) % 5) * 16, 336};
    }
    if (type < TILE_COUNT) {
        if (type == SURPRISE_BLOCK)
            return (sfVector2i){64, 352};
        if (type <= SURPRISE_BLOCK_SOLID)
            return (sfVector2i){112, 352};
        if (type == COIN)
            return (sfVector2i){64, 368};
        if (type == AXE)
            return (sfVector2i){64, 384};
        if (type == FLAG)
            return (sfVector2i){304, 384};
    }
}

sfVector2i castle_tileset(tile_type_t type)
{
    if (type < TREE_LEAVES_1_LEFT) {
        if (type <= BULLET_HEAD)
            return (sfVector2i){(type % 8) * 16, 64};
        if (type <= BULLET_MIDDLE)
            return (sfVector2i){(type % 8) * 16, 80};
        if (type <= BULLET_BOTTOM) {
            if (type == BULLET_BOTTOM)
                return (sfVector2i){112, 96};
            return (sfVector2i){(type % 8) * 16, 96};
        }
        if (type <= THING_4_BOTTOM)
            return (sfVector2i){((1 + type) % 8) * 16, 112};
    }
    if (type < CLOUD_TOP_LEFT) {
        if (type <= PIPE_HEAD_RIGHT) {
            return (sfVector2i){((type - 29) % 9) * 16, 192};
        }
        if (type <= PIPE_SIDE_RIGHT) {
            if (type >= LITTLE_TREE)
                return (sfVector2i){((1 + (type - 29)) % 9) * 16, 208};
            return (sfVector2i){((type - 29) % 9) * 16, 208};
        }
        if (type <= FLAGPOLE_TOP) {
            if (type >= PIPE_HEAD_RIGHT_GROUND)
                return (sfVector2i){((3 + (type) - 29) % 9) * 16, 224};
            return (sfVector2i){((1 + (type - 29)) % 9) * 16, 224};
        }
        if (type <= FLAGPOLE)
            return (sfVector2i){((3 + (type - 29)) % 9) * 16, 240};
    }
    if (type < SURPRISE_BLOCK) {
        if (type <= SMALL_CLOUD)
            return (sfVector2i){(10 + (type - 62) % 5) * 16, 320};
        if (type <= WATER_BRIDGE)
            return (sfVector2i){(10 + (type - 62) % 5) * 16, 336};
    }
    if (type < TILE_COUNT) {
        if (type == SURPRISE_BLOCK)
            return (sfVector2i){128, 352};
        if (type <= SURPRISE_BLOCK_SOLID)
            return (sfVector2i){176, 352};
        if (type == COIN)
            return (sfVector2i){128, 368};
        if (type == AXE)
            return (sfVector2i){128, 384};
    }
}

sfVector2i underwater_tileset(tile_type_t type)
{
    if (type < TREE_LEAVES_1_LEFT) {
        if (type <= BULLET_HEAD)
            return (sfVector2i){128 + (type % 8) * 16, 64};
        if (type <= BULLET_MIDDLE)
            return (sfVector2i){128 + (type % 8) * 16, 80};
        if (type <= BULLET_BOTTOM) {
            if (type == BULLET_BOTTOM)
                return (sfVector2i){240, 96};
            return (sfVector2i){128 + (type % 8) * 16, 96};
        }
        if (type <= THING_4_BOTTOM)
            return (sfVector2i){128 + ((1 + type) % 8) * 16, 112};
    }
    if (type < CLOUD_TOP_LEFT) {
        if (type <= PIPE_HEAD_RIGHT) {
            return (sfVector2i){144 + ((type - 29) % 9) * 16, 192};
        }
        if (type <= PIPE_SIDE_RIGHT) {
            if (type >= LITTLE_TREE)
                return (sfVector2i){144 + ((1 + (type - 29)) % 9) * 16, 208};
            return (sfVector2i){144 + ((type - 29) % 9) * 16, 208};
        }
        if (type <= FLAGPOLE_TOP) {
            if (type >= PIPE_HEAD_RIGHT_GROUND)
                return (sfVector2i){144 + ((3 + (type) - 29) % 9) * 16, 224};
            return (sfVector2i){144 + ((1 + (type - 29)) % 9) * 16, 224};
        }
        if (type <= FLAGPOLE)
            return (sfVector2i){144 + ((3 + (type - 29)) % 9) * 16, 240};
    }
    if (type < SURPRISE_BLOCK) {
        if (type <= SMALL_CLOUD)
            return (sfVector2i){(15 + (type - 62) % 5) * 16, 320};
        if (type <= WATER_BRIDGE)
            return (sfVector2i){(15 + (type - 62) % 5) * 16, 336};
    }
    if (type < TILE_COUNT) {
        if (type == SURPRISE_BLOCK)
            return (sfVector2i){192, 352};
        if (type <= SURPRISE_BLOCK_SOLID)
            return (sfVector2i){240, 352};
        if (type == COIN)
            return (sfVector2i){192, 368};
        if (type == AXE)
            return (sfVector2i){192, 384};
    }
}

sfVector2i mushroom_snow_tileset(tile_type_t type, int offset)
{
    if (type <= PIPE_HEAD_RIGHT) {
        return (sfVector2i){offset + ((type - 29) % 9) * 16, 256};
    }
    if (type <= PIPE_SIDE_RIGHT) {
        if (type >= LITTLE_TREE)
            return (sfVector2i){offset + ((1 + (type - 29)) % 9) * 16, 272};
        return (sfVector2i){offset + ((type - 29) % 9) * 16, 272};
    }
    if (type <= FLAGPOLE_TOP) {
        if (type >= PIPE_HEAD_RIGHT_GROUND)
            return (sfVector2i){offset + ((3 + (type) - 29) % 9) * 16, 288};
        return (sfVector2i){offset + ((1 + (type - 29)) % 9) * 16, 288};
    }
    if (type <= FLAGPOLE)
        return (sfVector2i){offset + ((3 + (type - 29)) % 9) * 16, 304};
}

sfVector2i get_position_in_tileset(tile_type_t type, biome_t biome)
{
    if (type == FLAG) {
        if (biome == MUSHROOM || biome == SNOW)
            return (sfVector2i){192, 16};
        return (sfVector2i){192, (biome * 48) + 16};
    }
    if (biome == OVERWORLD)
        return overworld_tileset(type);
    if (biome == UNDERGROUND)
        return underground_tileset(type);
    if (biome == CASTLE)
        return castle_tileset(type);
    if (biome == UNDERWATER)
        return underwater_tileset(type);
    if ((biome == MUSHROOM || biome == SNOW)
        && type >= TREE_LEAVES_1_LEFT && type <= FLAGPOLE)
        return mushroom_snow_tileset(type, biome == SNOW ? 144 : 0);
    return overworld_tileset(type);
}
