#include "../include/game.h"

void destroy_mraio(mraio_t *mraio)
{
    sfSprite_destroy(mraio->sprite);
    sfTexture_destroy(mraio->texture);
    sfClock_destroy(mraio->movement);
    sfClock_destroy(mraio->animation);
    sfRectangleShape_destroy(mraio->hitbox);
}

void destroy_elements(game_t *game)
{
    for (int i = 0; i < game->tile_count; i++) {
        if (game->tiles[i].contains.type != OBJECT_COUNT)
            sfSprite_destroy(game->tiles[i].contains.sprite);
        sfSprite_destroy(game->tiles[i].sprite);
    }
    sfTexture_destroy(game->tileset);
    sfTexture_destroy(game->object_tileset);
    free(game->tiles);
    for (int i = 0; i < game->enemy_count; i++)
        sfSprite_destroy(game->enemies[i].sprite);
    sfTexture_destroy(game->enemy_tileset);
    free(game->enemies);
}

void close_game(game_t *game)
{
    destroy_mraio(&game->mraio);
    destroy_elements(game);
    sfView_destroy(game->window.view);
    sfRenderWindow_close(game->window.render_window);
}