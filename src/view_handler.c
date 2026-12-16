#include "../include/game.h"

bool block_view_x(game_t *game, sfVector2f *new_pos)
{
    if (game->mraio.pos.x <= game->window.max_view_x) {
        new_pos->x = game->window.max_view_x;
        return (true);
    }
    if (game->mraio.pos.x + game->window.size.x / 2 <= game->window.size.x) {
        new_pos->x = game->window.size.x / 2;
        return (true);
    }
    return (false);
}

bool block_view_y(game_t *game, sfVector2f *new_pos)
{
    if (game->mraio.pos.y + game->window.size.y / 2 - 165 >= game->window.size.y) {
        new_pos->y = game->window.size.y / 2 + 165;
        return (true);
    }
    if (game->mraio.pos.y - game->window.size.y / 2 <= 0) {
        new_pos->y = game->window.size.y / 2;
        return (true);
    }
    return (false);
}

void update_generation(game_t *game)
{

}

void view_handler(game_t *game)
{
    sfVector2f new_pos;
    bool block_x = block_view_x(game, &new_pos);
    bool block_y = block_view_y(game, &new_pos);

    if (!block_x) {
        new_pos.x = game->mraio.pos.x;
        game->window.max_view_x = game->mraio.pos.x;
    }
    if (!block_y)
        new_pos.y = game->mraio.pos.y;
    sfView_setCenter(game->window.view, new_pos);
    game->window.view_pos = new_pos;
    sfRenderWindow_setView(game->window.render_window, game->window.view);
    game->window.generation.position = (sfVector2f){
        new_pos.x - (game->window.generation.size.x / 2),
        new_pos.y - (game->window.generation.size.y / 2)};
    sfRectangleShape_setPosition(game->window.gen, game->window.generation.position);
    sfRenderWindow_drawRectangleShape(game->window.render_window, game->window.gen, NULL);
}
