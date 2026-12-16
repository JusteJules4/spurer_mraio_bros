#include "../include/game.h"
#include "../include/my.h"

bool rects_overlap(sfFloatRect a, sfFloatRect b)
{
    return (a.position.x < b.position.x + b.size.x &&
            a.position.x + a.size.x > b.position.x &&
            a.position.y < b.position.y + b.size.y &&
            a.position.y + a.size.y > b.position.y);
}

void block_interaction(game_t *game, tile_t *tile)
{
    if (tile->type == SURPRISE_BLOCK) {
        tile->invisible = false;
        tile->bottom_animate = true;
        tile->base_pos = tile->pos;
        tile->contains.state = APPEARING;
        tile->type = SURPRISE_BLOCK_SOLID;
    }
    if (tile->type == BRICK_1) {
        tile->bottom_animate = true;
        tile->base_pos = tile->pos;
        if (game->mraio.powerup != SMALL) {
            tile->interaction = false;
            tile->collision = false;
            tile->invisible = true;
            tile->contains.state = APPEARING;
            tile->type = SURPRISE_BLOCK_SOLID;
        }
    }
    sfClock_restart(tile->animation);
    sfClock_restart(tile->movement);
    tile->rect.position = get_position_in_tileset(tile->type, game->biome);
    sfSprite_setTextureRect(tile->sprite, tile->rect);
}
