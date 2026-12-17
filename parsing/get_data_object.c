#include "../include/game.h"

void get_data_object(tile_t *tile, object_t *object, biome_t biome)
{
    int offset = biome * 48;

    if (biome == MUSHROOM || biome == SNOW)
        offset = 0;
    object->pos = tile->pos;
    if (object->type == COIN_COLLECT) {
        object->rect = (sfIntRect){{264, offset + 8}, {8, 16}};
        object->pos.x += (4.0f * 3.7f);
        object->base = 264;
        object->animate = true;
        object->move = false;
        object->state = APPEARING;
    }
    if (object->type == GROW_MUSHROOM) {
        object->rect = (sfIntRect){{0, offset}, {16, 16}};
        object->base = 0;
        object->animate = false;
        object->move = true;
        object->direction = (sfVector2f){1, 0};
    }
    if (object->type == FIRE_FLOWER) {
        object->rect = (sfIntRect){{16, offset}, {16, 16}};
        object->base = 16;
        object->animate = true;
        object->move = false;
        object->direction = (sfVector2f){0, 0};
    }
    if (object->type == STAR) {
        object->rect = (sfIntRect){{80, offset}, {16, 16}};
        object->base = 80;
        object->animate = true;
        object->move = true;
        object->direction = (sfVector2f){1, 1};
    }
    if (object->type == LIFE_MUSHROOM) {
        object->rect = (sfIntRect){{0, offset + 16}, {16, 16}};
        object->base = 0;
        object->animate = false;
        object->move = true;
        object->direction = (sfVector2f){1, 0};
    }
    object->is_grounded = false;
    object->vel = (sfVector2f){0, 0};
    object->state = HIDDEN;
    object->frame = 0;
}