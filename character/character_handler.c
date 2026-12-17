#include <math.h>
#include <stdio.h>
#include "../include/game.h"
#include "../include/my.h"

void update_hitbox(sfFloatRect *bounds, sfRectangleShape **hitbox)
{
    sfRectangleShape_setPosition(*hitbox, bounds->position);
    sfRectangleShape_setSize(*hitbox, bounds->size);
}

void collisions(game_t *game)
{
    for (int i = 0; i < game->tile_count; i++)
        object_collision(&game->mraio, &game->tiles[i].contains);
    enemies_collision(game);
}

void display_mraio(game_t *game)
{
    if (game->debug.display_mraio)
        sfRenderWindow_drawSprite(game->window.render_window,
            game->mraio.sprite, NULL);
    if (game->debug.display_hitboxes)
        sfRenderWindow_drawRectangleShape(game->window.render_window,
            game->mraio.hitbox, NULL);
}

void character_handler(game_t *game)
{
    sfTime elapsed;
    float dt;
    sfVector2f origin;
    sfVector2f scale;

    if (game->mraio.powerup_animate)
        powerup_animation(&game->mraio);
    if (game->mraio.pipe_animate)
        pipe_animation(game, &game->mraio);
    collisions(game);
    elapsed = sfClock_getElapsedTime(game->mraio.movement);
    dt = sfTime_asSeconds(elapsed);
    if (dt >= 0.01f && game->mraio.state == ALIVE && !game->mraio.powerup_animate
        && game->mraio.moving) {
        move_character(game, &game->mraio, dt);
        sfClock_restart(game->mraio.movement);
    }
    origin = sfSprite_getOrigin(game->mraio.sprite);
    scale = sfSprite_getScale(game->mraio.sprite);
    if (game->mraio.state == ALIVE)
        sfSprite_setPosition(game->mraio.sprite, (sfVector2f){
            game->mraio.bounds.position.x + origin.x * fabsf(scale.x),
            game->mraio.bounds.position.y + origin.y * fabsf(scale.y)});
    update_hitbox(&game->mraio.bounds, &game->mraio.hitbox);
    if (!game->mraio.powerup_animate) {
        animate_character(&game->mraio);
        change_direction(&game->mraio);
    }
    display_mraio(game);
}
