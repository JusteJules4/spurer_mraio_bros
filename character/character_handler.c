#include <math.h>
#include "../include/game.h"
#include "../include/my.h"

void update_hitbox(sfFloatRect *bounds, sfRectangleShape **hitbox)
{
    sfRectangleShape_setPosition(*hitbox, bounds->position);
    sfRectangleShape_setSize(*hitbox, bounds->size);
}

void character_handler(game_t *game)
{
    sfTime elapsed = sfClock_getElapsedTime(game->mraio.movement);
    float dt = sfTime_asSeconds(elapsed);
    sfVector2f origin;
    sfVector2f scale;

    if (game->mraio.powerup == SMALL) {
        game->mraio.rect.size.y = 16;
        game->mraio.rect.position.y = 0;
        game->mraio.bounds.size.y = 16 * 3.7;
    }
    if (game->mraio.powerup == BIG) {
        game->mraio.rect.size.y = 32;
        game->mraio.rect.position.y = 16;
        game->mraio.bounds.size.y = 32 * 3.7;
    }
    sfSprite_setTextureRect(game->mraio.sprite, game->mraio.rect);
    if (game->mraio.powerup_animate)
        powerup_animation(&game->mraio);
    if (dt >= 0.01f && game->mraio.state == ALIVE) {
        move_character(game, &game->mraio, dt);
        sfClock_restart(game->mraio.movement);
    }
    origin = sfSprite_getOrigin(game->mraio.sprite);
    scale = sfSprite_getScale(game->mraio.sprite);
    sfSprite_setPosition(game->mraio.sprite, (sfVector2f){
        game->mraio.bounds.position.x + origin.x * fabsf(scale.x),
        game->mraio.bounds.position.y + origin.y * fabsf(scale.y)});
    update_hitbox(&game->mraio.bounds, &game->mraio.hitbox);
    animate_character(&game->mraio);
    change_direction(&game->mraio);
    if (game->debug.display_mraio)
        sfRenderWindow_drawSprite(game->window.render_window,
            game->mraio.sprite, NULL);
    if (game->debug.display_hitboxes)
        sfRenderWindow_drawRectangleShape(game->window.render_window,
            game->mraio.hitbox, NULL);
}
