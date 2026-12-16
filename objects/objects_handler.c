#include "../include/game.h"
#include "../include/my.h"
#include <stdio.h>

void object_animations(object_t *object)
{
    sfTime elapsed = sfClock_getElapsedTime(object->animation);

    if (sfTime_asSeconds(elapsed) >= 0.075) {
        sfClock_restart(object->animation);
        object->frame = (object->frame + 1) % 4;
        object->rect.position.x = object->base + object->frame * object->rect.size.x;
        sfSprite_setTextureRect(object->sprite, object->rect);
    }
}

void horizontal_collision_object(game_t *game, object_t *object)
{
    for (int i = 0; i < game->tile_count; i++) {
        if (!rects_overlap(object->bounds, game->tiles[i].bounds)
            || !game->tiles[i].collision)
            continue;
        if (object->vel.x > 0.0f) {
            object->bounds.position.x = game->tiles[i].bounds.position.x - object->bounds.size.x;
            object->direction.x = -1;
        } else if (object->vel.x < 0.0f) {
            object->bounds.position.x = game->tiles[i].bounds.position.x + game->tiles[i].bounds.size.x;
            object->direction.x = 1;
        }
    }
}

void vertical_collision_object(game_t *game, object_t *object)
{
    object->is_grounded = false;

    for (size_t i = 0; i < game->tile_count; i++) {
        if (!rects_overlap(object->bounds, game->tiles[i].bounds)
            || !game->tiles[i].collision)
            continue;
        if (object->vel.y > 0.0f) {
            object->bounds.position.y = game->tiles[i].bounds.position.y
                - object->bounds.size.y;
            if (object->type == STAR) {
                object->vel.y = STAR_BOUNCE_SPD;
                object->is_grounded = false;
            } else {
                object->vel.y = 0.0f;
                object->is_grounded = true;
            }
        } else if (object->vel.y < 0.0f) {
            object->bounds.position.y = game->tiles[i].bounds.position.y
                + game->tiles[i].bounds.size.y;
            object->vel.y = 0.0f;
        }
    }
}

void object_movement(game_t *game, object_t *object, float dt)
{
    object->vel.x = object->direction.x * MAX_WALK_SPD_OTHER * 1.5f;
    object->vel.y += GRAVITY_DOWN * dt;
    if (object->vel.y > MAX_FALL_SPD)
        object->vel.y = MAX_FALL_SPD;
    object->bounds.position.x += object->vel.x * dt;
    horizontal_collision_object(game, object);
    object->bounds.position.y += object->vel.y * dt;
    vertical_collision_object(game, object);
    if (object->bounds.position.x < 0) {
        object->bounds.position.x = 0;
        object->direction.x *= -1;
    }
    object->pos = object->bounds.position;
}

void object_appear(object_t *object)
{
    sfTime elapsed = sfClock_getElapsedTime(object->movement);

    if (sfTime_asSeconds(elapsed) >= 0.05) {
        sfClock_restart(object->movement);
        object->pos.y -= 7;
        sfSprite_setPosition(object->sprite, object->pos);
    }
}

void objects_handler(game_t *game)
{
    object_t *object;
    sfTime elapsed;
    float dt;

    for (int i = 0; i < game->tile_count; i++) {
        object = &game->tiles[i].contains;
        if (object->type == OBJECT_COUNT)
            continue;
        if (object->animate && (object->state == ACTIVE || object->state == APPEARING))
            object_animations(object);
        if (object->pos.y <= game->tiles[i].pos.y
            - game->tiles[i].bounds.size.y && object->state == APPEARING) {
            if (object->type == COIN_COLLECT)
                object->state = COLLECTED;
            else
                object->state = ACTIVE;
            object->bounds.position = object->pos;
            object->vel.y = 0.0f;
            sfClock_restart(object->movement);
        }
        if (object->state == APPEARING)
            object_appear(object);
        elapsed = sfClock_getElapsedTime(object->movement);
        dt = sfTime_asSeconds(elapsed);
        if (object->state == ACTIVE && dt >= 0.01) {
            object_movement(game, object, dt);
            sfSprite_setPosition(object->sprite, object->pos);
            sfClock_restart(object->movement);
        }
    }
}