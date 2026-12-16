#include "../include/game.h"
#include "../include/my.h"
#include <stdio.h>

void horizontal_collision_enemy(game_t *game, enemy_t *enemy)
{
    for (int i = 0; i < game->tile_count; i++) {
        if (!rects_overlap(enemy->bounds, game->tiles[i].bounds)
            || !game->tiles[i].collision)
            continue;
        if (enemy->vel.x > 0.0f) {
            enemy->bounds.position.x = game->tiles[i].bounds.position.x - enemy->bounds.size.x;
            enemy->direction.x = -1;
        } else if (enemy->vel.x < 0.0f) {
            enemy->bounds.position.x = game->tiles[i].bounds.position.x + game->tiles[i].bounds.size.x;
            enemy->direction.x = 1;
        }
    }
}

void vertical_collision_enemy(game_t *game, enemy_t *enemy)
{
    enemy->is_grounded = false;

    for (int i = 0; i < game->tile_count; i++) {
        if (!rects_overlap(enemy->bounds, game->tiles[i].bounds)
            || !game->tiles[i].collision)
            continue;
        if (enemy->vel.y > 0.0f) {
            enemy->bounds.position.y = game->tiles[i].bounds.position.y - enemy->bounds.size.y;
            enemy->vel.y = 0.0f;
            enemy->is_grounded = true;
        } else if (enemy->vel.y < 0.0f) {
            enemy->bounds.position.y = game->tiles[i].bounds.position.y + game->tiles[i].bounds.size.y;
            enemy->vel.y = 0.0f;
        }
    }
}

void move_enemy(game_t *game, enemy_t *enemy, float dt)
{
    enemy->vel.x = enemy->direction.x * MAX_WALK_SPD_OTHER;
    enemy->vel.y += GRAVITY_DOWN * dt;
    if (enemy->vel.y > MAX_FALL_SPD)
        enemy->vel.y = MAX_FALL_SPD;
    enemy->bounds.position.x += enemy->vel.x * dt;
    horizontal_collision_enemy(game, enemy);
    enemy->bounds.position.y += enemy->vel.y * dt;
    vertical_collision_enemy(game, enemy);
    enemy->pos = enemy->bounds.position;
}

void death_animation_enemy(enemy_t *enemy)
{
    sfTime anim_elapsed = sfClock_getElapsedTime(enemy->animation);

    if (sfTime_asSeconds(anim_elapsed) >= 0.75)
        enemy->invisible = true;
    enemy->rect.position.x = enemy->death_frame * enemy->rect.size.x;
    sfSprite_setTextureRect(enemy->sprite, enemy->rect);
}

void animate_enemy(enemy_t *enemy)
{
    sfTime elapsed = sfClock_getElapsedTime(enemy->animation);

    if (enemy->state == DEAD) {
        death_animation_enemy(enemy);
        return;
    }
    if (sfTime_asSeconds(elapsed) >= 0.12 && enemy->state == ALIVE) {
        sfClock_restart(enemy->animation);
        enemy->frame = (enemy->frame + 1) % enemy->max_frames;
        enemy->rect.position.x = enemy->frame * enemy->rect.size.x;
        sfSprite_setTextureRect(enemy->sprite, enemy->rect);
    }
}

void verify_enemy_in_frame(enemy_t *enemy, sfFloatRect *generation)
{
    if (sfFloatRect_intersects(&enemy->bounds, generation, NULL)) {
        enemy->in_frame = true;
        sfClock_restart(enemy->animation);
        sfClock_restart(enemy->movement);
    }
}

void enemies_handler(game_t *game)
{
    sfTime mov_elapsed;
    float dt;

    for (int i = 0; i < game->enemy_count; i++) {
        if (!game->enemies[i].in_frame)
            verify_enemy_in_frame(&game->enemies[i], &game->window.generation);
        if (game->enemies[i].invisible || !game->enemies[i].in_frame)
            continue;
        mov_elapsed = sfClock_getElapsedTime(game->enemies[i].movement);
        dt = sfTime_asSeconds(mov_elapsed);
        if (dt >= 0.01f && game->enemies[i].state == ALIVE) {
            move_enemy(game, &game->enemies[i], dt);
            sfSprite_setPosition(game->enemies[i].sprite, game->enemies[i].pos);
            sfClock_restart(game->enemies[i].movement);
        }
        animate_enemy(&game->enemies[i]);
        if (game->debug.display_enemies && !game->enemies[i].invisible)
            sfRenderWindow_drawSprite(game->window.render_window,
                game->enemies[i].sprite, NULL);
    }
}
