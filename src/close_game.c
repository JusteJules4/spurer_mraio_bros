#include "../include/game.h"

void destroy_mraio(mraio_t *mraio)
{
    sfSprite_destroy(mraio->sprite);
    sfTexture_destroy(mraio->texture);
    sfClock_destroy(mraio->movement);
    sfClock_destroy(mraio->animation);
    sfRectangleShape_destroy(mraio->hitbox);
}

void destroy_tiles(game_t *game)
{
    for (int i = 0; i < game->tile_count; i++)
        sfSprite_destroy(game->tiles[i].sprite);
    sfTexture_destroy(game->tileset);
    free(game->tiles);
}

void close_game(game_t *game)
{
    destroy_mraio(&game->mraio);
    destroy_tiles(game);
    sfSprite_destroy(game->background.sprite);
    sfTexture_destroy(game->background.texture);
    sfView_destroy(game->window.view);
    sfRenderWindow_close(game->window.render_window);
}