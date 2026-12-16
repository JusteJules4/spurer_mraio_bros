#include "../include/game.h"

float block_view_x(game_t *game)
{
    if (game->mraio.pos.x <= game->window.max_view_x)
        return (game->window.max_view_x);
    if (game->mraio.pos.x + game->window.size.x / 2 <= game->window.size.x)
        return (game->window.size.x / 2);
    return (game->mraio.pos.x);
}

void view_handler(game_t *game)
{
    float new_pos = block_view_x(game);

    game->window.max_view_x = new_pos;
    sfView_setCenter(game->window.view, (sfVector2f){new_pos, game->window.size.y / 2 + 150});
    sfRenderWindow_setView(game->window.render_window, game->window.view);
    game->window.generation.position.x = new_pos - (game->window.generation.size.x / 2);
    game->window.generation.position.y = 0;
}
