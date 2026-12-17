#include "../include/game.h"

void get_data_enemy(enemy_t *enemy, biome_t biome)
{
    int offset = biome;

    if (biome == MUSHROOM || biome == SNOW)
        offset = 0;
    if (enemy->type == GOOMBA) {
        enemy->rect = (sfIntRect){{offset * 48, 0}, {16, 16}};
        enemy->max_frames = 2;
        enemy->death_frame = 2;
        enemy->has_gravity = true;
    }
    if (enemy->type == GREEN_KOOPA_GROUND) {
        enemy->rect = (sfIntRect){{offset * 128, 72}, {16, 24}};
        enemy->max_frames = 2;
        enemy->death_frame = 4;
        enemy->has_gravity = true;
    }
    if (enemy->type == RED_KOOPA_GROUND) {
        enemy->rect = (sfIntRect){{0, 244}, {16, 24}};
        enemy->max_frames = 2;
        enemy->death_frame = 4;
        enemy->has_gravity = true;
    }
}