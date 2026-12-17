#include "../include/game.h"
#include "../include/my.h"

bool rects_overlap(sfFloatRect a, sfFloatRect b)
{
    return (a.position.x < b.position.x + b.size.x &&
            a.position.x + a.size.x > b.position.x &&
            a.position.y < b.position.y + b.size.y &&
            a.position.y + a.size.y > b.position.y);
}

void block_interaction(game_t *game, tile_t *tile, collision_type_t type)
{
    if (tile->type != SURPRISE_BLOCK && tile->type != BRICK_1
        && tile->type != PIPE_HEAD_LEFT && tile->type != PIPE_HEAD_RIGHT)
        return;
    if (tile->type == SURPRISE_BLOCK && type == BOTTOM) {
        tile->invisible = false;
        tile->bottom_animate = true;
        tile->base_pos = tile->pos;
        tile->contains.state = APPEARING;
        tile->type = SURPRISE_BLOCK_SOLID;
        sfClock_restart(tile->animation);
        sfClock_restart(tile->movement);
        tile->rect.position = get_position_in_tileset(tile->type, game->biome);
        sfSprite_setTextureRect(tile->sprite, tile->rect);
    }
    if (tile->type == BRICK_1 && type == BOTTOM) {
        if (!tile->bottom_animate)
            tile->base_pos = tile->pos;
        tile->bottom_animate = true;
        if (game->mraio.powerup != SMALL) {
            tile->interaction = false;
            tile->collision = false;
            tile->invisible = true;
            tile->contains.state = APPEARING;
            tile->type = SURPRISE_BLOCK_SOLID;
            tile->rect.position = get_position_in_tileset(tile->type, game->biome);
            sfSprite_setTextureRect(tile->sprite, tile->rect);
        }
        sfClock_restart(tile->animation);
        sfClock_restart(tile->movement);
    }
    if ((tile->type == PIPE_HEAD_LEFT || tile->type == PIPE_HEAD_RIGHT) && type == TOP) {
        game->mraio.moving = false;
        game->mraio.bounds.position.x = tile->pos.x + (8.0f * 3.7f);
        if (tile->type == PIPE_HEAD_RIGHT)
            game->mraio.bounds.position.x -= 16.0f * 3.7f;
        game->mraio.pos = game->mraio.bounds.position;
        sfSprite_setPosition(game->mraio.sprite, game->mraio.pos);
        game->mraio.pipe_animate = true;
        game->mraio.saved_pos = tile->pos;
        game->mraio.tp_pos = tile->tp_pos;
        game->biome_change = tile->biome_change;
        game->window.camera_pos = tile->camera_pos;
    }
}
