#include "../include/game.h"
#include "../include/my.h"

void surprise_animation(game_t *game, tile_t *tile, sfClock *global_anim, int frame)
{
    sfTime elapsed = sfClock_getElapsedTime(global_anim);
    int offset;

    if (game->biome < MUSHROOM)
        offset = game->biome * 64;
    if (game->biome == MUSHROOM || game->biome == SNOW)
        offset = 0;
    if (sfTime_asSeconds(elapsed) >= 0.2) {
        if ((frame % 5) == 3)
            tile->rect.position.x = offset + tile->rect.size.x;
        else if ((frame % 5) == 4)
            tile->rect.position.x = offset;
        else
            tile->rect.position.x = offset + (frame % 5) * tile->rect.size.x;
        sfSprite_setTextureRect(tile->sprite, tile->rect);
    }
}

void break_surprise_movement(tile_t *tile)
{
    sfTime mov_elapsed = sfClock_getElapsedTime(tile->movement);
    sfTime anim_elapsed = sfClock_getElapsedTime(tile->animation);
    float duration = 0.25;
    float height = 15;
    float progress = sfTime_asSeconds(mov_elapsed) / duration;

    if (sfTime_asSeconds(anim_elapsed) >= 0.01) {
        sfClock_restart(tile->animation);
        if (progress > 1)
            progress = 1;
        tile->pos.y = tile->base_pos.y - 4 * height * progress * (1 - progress);
        sfSprite_setPosition(tile->sprite, tile->pos);
    }
    if (sfTime_asSeconds(mov_elapsed) > duration) {
        if (tile->type == SURPRISE_BLOCK_SOLID)
            tile->interaction = false;
        if (tile->invisible)
            tile->collision = false;
    }
}

void break_brick_animation(tile_t *tile)
{

}

void tiles_animations(game_t *game, tile_t *tile, sfClock *global_anim, int frame)
{
    if (!tile->interaction || !tile->collision)
        return;
    if (tile->type == SURPRISE_BLOCK)
        surprise_animation(game, tile, global_anim, frame);
    if (tile->bottom_animate)
        break_surprise_movement(tile);
}