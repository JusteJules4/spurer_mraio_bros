#include "../include/game.h"

void get_data_object(tile_t *tile, object_t *object, biome_t biome)
{
    if (object->type == COIN_COLLECT) {
        object->rect = (sfIntRect){{264, biome * 48 + 8}, {8, 16}};
        object->only_animate = true;
        object->is_moving = false;
        object->state = APPEARING;
    }
    if (object->type == GROW_MUSHROOM) {
        object->rect = (sfIntRect){{0, biome * 48}, {16, 16}};
        object->only_animate = false;
        object->is_moving = true;
        object->direction = (sfVector2f){1, 0};
    }
    if (object->type == FIRE_FLOWER) {
        object->rect = (sfIntRect){{16, biome * 48}, {16, 16}};
        object->only_animate = false;
        object->is_moving = false;
        object->direction = (sfVector2f){0, 0};
    }
    if (object->type == STAR) {
        object->rect = (sfIntRect){{80, biome * 48}, {16, 16}};
        object->only_animate = false;
        object->is_moving = true;
        object->direction = (sfVector2f){1, 1};
    }
    if (object->type == LIFE_MUSHROOM) {
        object->rect = (sfIntRect){{0, biome * 48 + 16}, {16, 16}};
        object->only_animate = false;
        object->is_moving = true;
        object->direction = (sfVector2f){1, 0};
    }
    object->is_grounded = false;
    object->vel = (sfVector2f){0, 0};
    object->state = APPEARING;
    object->pos = tile->pos;
    object->bounds = sfSprite_getGlobalBounds(object->sprite);
    object->frame = 0;
}