#include <stdio.h>
#include "../include/game.h"

void save_pos(game_t *game)
{
    sfVector2i pos;
    sfVector2f view_pos = sfView_getCenter(game->window.view);
    
    pos = sfMouse_getPositionRenderWindow(game->window.render_window);
    printf("Mraio: [%.f ; %.f], tile: [%.f ; %.f]\n", game->mraio.pos.x,
        game->mraio.pos.y, game->mraio.pos.x / (16.0f * 3.7f),
        game->mraio.pos.y / (16.0f * 3.7f));
    printf("Mouse: [%d ; %d]\n", pos.x, pos.y);
    printf("View: [%.f ; %.f]\n", view_pos.x, view_pos.y);
}