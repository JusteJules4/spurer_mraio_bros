#include "../include/game.h"
#include "../include/my.h"

void surprise_animation(tile_t *tile)
{
    sfTime elapsed = sfClock_getElapsedTime(tile->animation);
    float time = tile->frame == 0 ? 0.5 : 0.2;

    if (sfTime_asSeconds(elapsed) >= time) {
        sfClock_restart(tile->animation);
        tile->frame = (tile->frame + 1) % 4;
        if (tile->frame == 3)
            tile->rect.position.x = tile->rect.size.x;
        else
            tile->rect.position.x = tile->frame * tile->rect.size.x;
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

void tiles_animations(tile_t *tile)
{
    if (!tile->interaction || !tile->collision)
        return;
    if (tile->type == SURPRISE_BLOCK)
        surprise_animation(tile);
    if (tile->bottom_animate)
        break_surprise_movement(tile);
}