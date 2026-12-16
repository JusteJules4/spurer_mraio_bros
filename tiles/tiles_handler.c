#include "../include/game.h"
#include "../include/my.h"
#include <stdio.h>

void verify_tile_in_frame(tile_t *tile, sfFloatRect *generation)
{
    if (sfFloatRect_intersects(&tile->bounds, generation, NULL)) {
        tile->in_frame = true;
        sfClock_restart(tile->animation);
        sfClock_restart(tile->movement);
    }
}

void tiles_handler(game_t *game)
{
    for (int i = 0; i < game->tile_count; i++) {
        if (!game->tiles[i].in_frame)
            verify_tile_in_frame(&game->tiles[i], &game->window.generation);
        if (!game->tiles[i].in_frame)
            continue;
        if (game->debug.display_objects && game->tiles[i].contains.type != OBJECT_COUNT
            && game->tiles[i].contains.state != COLLECTED && game->tiles[i].contains.state != HIDDEN)
            sfRenderWindow_drawSprite(game->window.render_window,
                game->tiles[i].contains.sprite, NULL);
        tiles_animations(&game->tiles[i]);
        if (game->debug.display_tiles && !game->tiles[i].invisible)
            sfRenderWindow_drawSprite(game->window.render_window,
                game->tiles[i].sprite, NULL);
    }
}