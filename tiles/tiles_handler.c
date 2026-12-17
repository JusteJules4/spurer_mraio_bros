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
        if (game->tiles[i].type != SURPRISE_BLOCK) {
            game->tiles[i].rect.position = get_position_in_tileset(game->tiles[i].type, game->biome);
            sfSprite_setTextureRect(game->tiles[i].sprite, game->tiles[i].rect);
        }
        if (game->debug.display_objects && game->tiles[i].contains.type != OBJECT_COUNT
            && game->tiles[i].contains.state != COLLECTED && game->tiles[i].contains.state != HIDDEN)
            sfRenderWindow_drawSprite(game->window.render_window,
                game->tiles[i].contains.sprite, NULL);
        tiles_animations(game, &game->tiles[i], game->global_tiles_anim, game->global_tiles_frame);
        if (game->debug.display_tiles && !game->tiles[i].invisible)
            sfRenderWindow_drawSprite(game->window.render_window,
                game->tiles[i].sprite, NULL);
    }
    if (sfTime_asSeconds(sfClock_getElapsedTime(game->global_tiles_anim)) >= 0.2) {
        sfClock_restart(game->global_tiles_anim);
        game->global_tiles_frame += 1;
    }
}