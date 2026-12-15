#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <stdio.h>
#include <string.h>
#include "../include/colors.h"
#include "../include/game.h"
#include "../include/my.h"

void key_pressed_handler(game_t *game, sfEvent *event)
{
    if (event->key.code == sfKeyC) {
        game->window.cursor = !game->window.cursor;
        sfRenderWindow_setMouseCursorVisible(
            game->window.render_window, game->window.cursor);
    }
    if (event->key.code == sfKeyM)
        game->debug.display_mraio = !game->debug.display_mraio;
    if (event->key.code == sfKeyH)
        game->debug.display_hitboxes = !game->debug.display_hitboxes;
    if (event->key.code == sfKeyT)
        game->debug.display_tiles = !game->debug.display_tiles;
    if (event->key.code == sfKeyE)
        game->debug.display_enemies = !game->debug.display_enemies;
    if (event->key.code == sfKeyB)
        game->debug.display_background = !game->debug.display_background;
    if (event->key.code == sfKeyO)
        game->debug.display_objects = !game->debug.display_objects;
    if (event->key.code == sfKeyY) {
        game->mraio.powerup = (game->mraio.powerup + 1) % 2;
        game->mraio.frame = 0;
        game->mraio.powerup_animate = true;
    }
    if (event->key.code == sfKeyEscape)
        close_game(game);
}

static void events_handler(game_t *game)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(game->window.render_window, &event)) {
        if (event.type == sfEvtKeyPressed)
            key_pressed_handler(game, &event);
        if (event.type == sfEvtMouseButtonPressed)
            save_pos(game);
        if (event.type == sfEvtClosed)
            close_game(game);
    }
}

int usage(int ac, char *arg)
{
    FILE *stream = stdout;

    if (ac > 2 || strcmp(arg, "-h") != 0)
        stream = stderr;
    fprintf(stream, BHRED "\nSpurer Mraio Bros." RESET 
        " - " ITAL "Just a copy of Nintendo's classic game\n\n" RESET);
    fprintf(stream, UNDL "User interactions:\n" RESET);
    fprintf(stream, "     " YELB "[C]" RESET "\ttoggle cursor\n");
    fprintf(stream, "   " BLUB "[Q]" RESET " " BLUB "[D]" RESET "\tmove Mraio\n");
    fprintf(stream, "   " MAGB "[LSHIFT]" RESET "\tsprint\n");
    fprintf(stream, "   " GRNB "[SPACE]" RESET "\tjump\n\n");
    if (stream == stderr)
        return (84);
    else
        return (0);
}

void game_handler(game_t *game)
{
    if (game->debug.display_background)
        sfRenderWindow_drawSprite(game->window.render_window,
            game->background.sprite, NULL);
    if (game->debug.display_tiles)
        for (int i = 0; i < game->tile_count; i++) {
            if (!game->tiles[i].invisible)
                sfRenderWindow_drawSprite(game->window.render_window,
                    game->tiles[i].sprite, NULL);
            if (game->debug.display_objects && game->tiles[i].contains.type != OBJECT_COUNT)
                sfRenderWindow_drawSprite(game->window.render_window,
                    game->tiles[i].contains.sprite, NULL);
        }
    if (game->debug.display_enemies)
        for (int i = 0; i < game->enemy_count; i++)
            if (!game->enemies[i].invisible)
                sfRenderWindow_drawSprite(game->window.render_window,
                    game->enemies[i].sprite, NULL);
    tiles_animations(game);
    enemies_handler(game);
    character_handler(game);
}

int main(int ac, char **av)
{
    game_t game = {0};

    if (ac > 1)
        return (usage(ac, av[1]));
    srand(time(NULL));
    if (init(&game) == 84)
        return (84);
    while (sfRenderWindow_isOpen(game.window.render_window)) {
        sfRenderWindow_clear(game.window.render_window, sfColor_fromRGB(92, 148, 252));
        game_handler(&game);
        view_handler(&game);
	    sfRenderWindow_display(game.window.render_window);
        if (game.mraio.pos.y > 1200) {
            close_game(&game);
            break;
        }
        events_handler(&game);
    }
    sfRenderWindow_destroy(game.window.render_window);
    return (0);
}