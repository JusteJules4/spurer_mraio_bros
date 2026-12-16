#include "../include/game.h"
#include "../include/my.h"

int init_window(window_t *window)
{
    window->size = (sfVector2u){1280, 720};
    window->video_mode = (sfVideoMode){window->size, 32};
    window->render_window = sfRenderWindow_create(window->video_mode,
        "Spurer Mraio Bros", sfDefaultStyle, sfWindowed, NULL);
    if (window->render_window == NULL)
        return (84);
    sfRenderWindow_setFramerateLimit(window->render_window, 60);
    sfRenderWindow_setMouseCursorVisible(window->render_window, false);
    window->view = sfView_create();
    sfView_setSize(window->view, (sfVector2f){1280, 720});
    window->view_pos = (sfVector2f){window->size.x / 2, window->size.y / 2 + 165};
    sfView_setCenter(window->view, window->view_pos);
    window->max_view_x = sfView_getCenter(window->view).x;
    sfRenderWindow_setView(window->render_window, window->view);
    window->generation = (sfFloatRect){sfView_getCenter(window->view), {1500, 900}};
    window->gen = sfRectangleShape_create();
    sfRectangleShape_setPosition(window->gen, window->generation.position);
    sfRectangleShape_setSize(window->gen, window->generation.size);
    sfRectangleShape_setFillColor(window->gen, sfTransparent);
    sfRectangleShape_setOutlineColor(window->gen, sfBlack);
    sfRectangleShape_setOutlineThickness(window->gen, 2);
    // sfView_zoom(window->view, 1.5);
    return (0);
}

void init_background(background_t *background)
{
    background->texture =
        sfTexture_createFromFile("assets/sprites/background2.png", NULL);
    background->sprite = sfSprite_create(background->texture);
    sfSprite_setScale(background->sprite, (sfVector2f){3.7, 3.7});
}

void create_hitbox(sfFloatRect *bounds, sfRectangleShape **hitbox)
{
    *hitbox = sfRectangleShape_create();
    sfRectangleShape_setPosition(*hitbox, bounds->position);
    sfRectangleShape_setSize(*hitbox, bounds->size);
    sfRectangleShape_setFillColor(*hitbox, sfTransparent);
    sfRectangleShape_setOutlineColor(*hitbox, sfBlack);
    sfRectangleShape_setOutlineThickness(*hitbox, 2);
}

void init_mraio(mraio_t *mraio)
{
    mraio->texture =
        sfTexture_createFromFile("assets/sprites/mraio.png", NULL);
    mraio->sprite = sfSprite_create(mraio->texture);
    mraio->size = (sfVector2f){16, 16};
    sfSprite_setScale(mraio->sprite, (sfVector2f){3.7, 3.7});
    mraio->pos = (sfVector2f){8 * 3.7 + 8 * 16 * 3.7, 13 * 16 * 3.7};
    sfSprite_setPosition(mraio->sprite, mraio->pos);
    sfSprite_setOrigin(mraio->sprite,
        (sfVector2f){mraio->size.x / 2, mraio->size.y});
    mraio->vel = (sfVector2f){0, 0};
    mraio->rect = (sfIntRect){{0, 0}, {16, 16}};
    sfSprite_setTextureRect(mraio->sprite, mraio->rect);
    mraio->bounds = sfSprite_getGlobalBounds(mraio->sprite);
    create_hitbox(&mraio->bounds, &mraio->hitbox);
    mraio->animation = sfClock_create();
    mraio->movement = sfClock_create();
    mraio->powerup = SMALL;
    mraio->state = ALIVE;
    mraio->frame = 0;
    mraio->direction = 1;
    mraio->is_grounded = true;
    mraio->powerup_animate = false;
}

int init_game(game_t *game)
{
    if (init_window(&game->window) == 84)
        return (84);
    init_background(&game->background);
    init_mraio(&game->mraio);
    game->tileset = sfTexture_createFromFile("assets/sprites/tileset.png", NULL);
    game->enemy_tileset = sfTexture_createFromFile("assets/sprites/enemies.png", NULL);
    game->object_tileset = sfTexture_createFromFile("assets/sprites/objects.png", NULL);
    game->biome = OVERWORLD;
    game->world = 1;
    game->level = 1;
    game->debug.display_mraio = true;
    game->debug.display_hitboxes = false;
    game->debug.display_background = false;
    game->debug.display_tiles = true;
    game->debug.display_enemies = true;
    game->debug.display_objects = true;
    return (0);
}

int init(game_t *game)
{
    count_tiles(game);
    count_enemies(game);
    if (init_game(game) == 84)
        return (84);
    tiles_parsing(game);
    enemies_parsing(game);
    return (0);
}