#include <stdio.h>
#include "../include/game.h"
#include "../include/my.h"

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
    float mult = enemy->type == KOOPA_SHELL ? 3 : 1;

    if (!enemy->moving || !game->mraio.moving)
        return;
    enemy->vel.x = enemy->direction.x * MAX_WALK_SPD_OTHER * mult;
    enemy->vel.y += GRAVITY_DOWN * dt;
    if (enemy->vel.y > MAX_FALL_SPD)
        enemy->vel.y = MAX_FALL_SPD;
    enemy->bounds.position.x += enemy->vel.x * dt;
    horizontal_collision_enemy(game, enemy);
    enemy->bounds.position.y += enemy->vel.y * dt;
    vertical_collision_enemy(game, enemy);
    if (enemy->bounds.position.x < 0) {
        enemy->bounds.position.x = 0;
        enemy->direction.x *= -1;
    }
    enemy->pos = enemy->bounds.position;
}

void death_animation_enemy(biome_t biome, enemy_t *enemy)
{
    sfTime anim_elapsed = sfClock_getElapsedTime(enemy->animation);
    int biome_skip = biome;

    if (biome == MUSHROOM || biome == SNOW)
        biome_skip = 0;
    if (enemy->type <= HAMMER)
        biome_skip *= 48;
    else if (enemy->type <= KING_KOOPA)
        biome_skip *= 128;
    else
        biome_skip *= 0;
    if (sfTime_asSeconds(anim_elapsed) >= 0.75)
        enemy->invisible = true;
    enemy->rect.position.x = biome_skip + enemy->death_frame * enemy->rect.size.x;
    sfSprite_setTextureRect(enemy->sprite, enemy->rect);
}

void animate_enemy(biome_t biome, enemy_t *enemy, sfClock *global_anim, int frame)
{
    sfTime elapsed = sfClock_getElapsedTime(global_anim);
    int biome_skip = biome;

    if (enemy->type == KOOPA_SHELL)
        return;
    if (enemy->state == DEAD) {
        death_animation_enemy(biome, enemy);
        return;
    }
    if (biome == MUSHROOM || biome == SNOW)
        biome_skip = 0;
    if (enemy->type <= HAMMER)
        biome_skip *= 48;
    else if (enemy->type <= KING_KOOPA)
        biome_skip *= 128;
    else
        biome_skip *= 0;
    if (sfTime_asSeconds(elapsed) >= 0.12 && enemy->state == ALIVE) {
        enemy->rect.position.x = biome_skip + (frame % enemy->max_frames) * enemy->rect.size.x;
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
        animate_enemy(game->biome, &game->enemies[i], game->global_enemies_anim, game->global_enemies_frame);
        if (game->debug.display_enemies && !game->enemies[i].invisible)
            sfRenderWindow_drawSprite(game->window.render_window,
                game->enemies[i].sprite, NULL);
    }
    if (sfTime_asSeconds(sfClock_getElapsedTime(game->global_enemies_anim)) >= 0.12) {
        sfClock_restart(game->global_enemies_anim);
        game->global_enemies_frame += 1;
    }
}
