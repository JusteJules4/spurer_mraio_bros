#include <CSFML/Window/Keyboard.h>
#include "../include/game.h"
#include "../include/my.h"

void horizontal_collision(game_t *game)
{
    object_t *object;

    for (size_t i = 0; i < game->tile_count; i++) {
        if (game->tiles[i].contains.type != OBJECT_COUNT
            && rects_overlap(game->mraio.bounds, game->tiles[i].contains.bounds)
            && game->tiles[i].contains.state == ACTIVE) {
            object = &game->tiles[i].contains;
            if (object->type == GROW_MUSHROOM && game->mraio.powerup == SMALL) {
                game->mraio.powerup = BIG;
                game->mraio.frame = 0;
                game->mraio.powerup_animate = true;
                game->mraio.vel = (sfVector2f){0.0f, 0.0f};
                game->mraio.size = (sfVector2f){16.0f, 32.0f};
                sfSprite_setOrigin(game->mraio.sprite,
                    (sfVector2f){game->mraio.size.x / 2, game->mraio.size.y});
                game->mraio.rect.position.x = 0;
                game->mraio.bounds.size = (sfVector2f){16.0f * 3.7f, 32.0f * 3.7f};
                game->mraio.bounds.position.y -= (16.0f * 3.7f);
                sfSprite_setOrigin(game->mraio.sprite,
                    (sfVector2f){game->mraio.size.x / 2, game->mraio.size.y});
            }
            object->state = COLLECTED;
        }
        if (!rects_overlap(game->mraio.bounds, game->tiles[i].bounds))
            continue;
        if (game->mraio.vel.x > 0.0f && game->tiles[i].collision) {
            game->mraio.bounds.position.x = game->tiles[i].bounds.position.x - game->mraio.bounds.size.x;
        } else if (game->mraio.vel.x < 0.0f && game->tiles[i].collision) {
            game->mraio.bounds.position.x = game->tiles[i].bounds.position.x + game->tiles[i].bounds.size.x;
        }
        if (game->tiles[i].type == COIN) {
            game->tiles[i].interaction = false;
            game->tiles[i].invisible = true;
        }
        if (game->tiles[i].collision)
            game->mraio.vel.x = 0.0f;
    }
    for (int i = 0; i < game->enemy_count; i++) {
        if (!rects_overlap(game->mraio.bounds, game->enemies[i].bounds)
            || game->enemies[i].state == DEAD)
            continue;
        if (game->mraio.vel.x > 0.0f)
            game->mraio.state = DEAD;
        else if (game->mraio.vel.x < 0.0f)
            game->mraio.state = DEAD;
    }
}

void vertical_collision(game_t *game)
{
    for (size_t i = 0; i < game->tile_count; i++) {
        if (!rects_overlap(game->mraio.bounds, game->tiles[i].bounds))
            continue;
            if (game->mraio.vel.y > 0.0f && game->tiles[i].collision) {
                game->mraio.bounds.position.y = game->tiles[i].bounds.position.y - game->mraio.bounds.size.y;
                game->mraio.is_grounded = true;
        } else if (game->mraio.vel.y < 0.0f) {
            block_interaction(game, &game->tiles[i]);
            if (game->tiles[i].collision)
                game->mraio.bounds.position.y = game->tiles[i].bounds.position.y + game->tiles[i].bounds.size.y;
        }
        if (game->tiles[i].type == COIN) {
            game->tiles[i].interaction = false;
            game->tiles[i].invisible = true;
        }
        if (game->tiles[i].collision)
            game->mraio.vel.y = 0.0f;
    }
    for (int i = 0; i < game->enemy_count; i++) {
        if (!rects_overlap(game->mraio.bounds, game->enemies[i].bounds)
            || game->enemies[i].state == DEAD)
            continue;
        if (game->mraio.vel.y > 0.0f) {
            game->mraio.bounds.position.y = game->enemies[i].bounds.position.y - game->mraio.bounds.size.y;
            game->enemies[i].state = DEAD;
            game->mraio.vel.y = JUMP_FORCE;
        } else if (game->mraio.vel.y < 0.0f)
            game->mraio.state = DEAD;
    }
}

void move_character(game_t *game, mraio_t *mraio, float dt)
{
    bool left = sfKeyboard_isKeyPressed(sfKeyLeft);
    bool right = sfKeyboard_isKeyPressed(sfKeyRight);
    bool run = sfKeyboard_isKeyPressed(sfKeyLShift);
    bool jump = sfKeyboard_isKeyPressed(sfKeySpace);
    float max_spd = run ? MAX_RUN_SPD : MAX_WALK_SPD;
    float accel = run ? RUN_ACCEL : WALK_ACCEL;

    if (right && !left) {
        if (mraio->vel.x < 0)
            mraio->vel.x += SKID_DECEL * dt;
        else
            mraio->vel.x += accel * dt;
        if (mraio->vel.x > max_spd) mraio->vel.x = max_spd;
    } else if (left && !right) {
        if (mraio->vel.x > 0)
            mraio->vel.x -= SKID_DECEL * dt;
        else
            mraio->vel.x -= accel * dt;
        if (mraio->vel.x < -max_spd) mraio->vel.x = -max_spd;
    } else {
        if (mraio->vel.x > 0) {
            mraio->vel.x -= FRICTION * dt;
            if (mraio->vel.x < 0) mraio->vel.x = 0;
        } else if (mraio->vel.x < 0) {
            mraio->vel.x += FRICTION * dt;
            if (mraio->vel.x > 0) mraio->vel.x = 0;
        }
    }
    if (jump && mraio->is_grounded && mraio->vel.y == 0) {
        mraio->vel.y = JUMP_FORCE;
        mraio->is_grounded = false;
    }
    if (mraio->vel.y < 0 && jump)
        mraio->vel.y += GRAVITY_UP * dt;
    else
        mraio->vel.y += GRAVITY_DOWN * dt;
    if (mraio->vel.y > MAX_FALL_SPD)
        mraio->vel.y = MAX_FALL_SPD;
    mraio->bounds.position.x += mraio->vel.x * dt;
    horizontal_collision(game);
    mraio->bounds.position.y += mraio->vel.y * dt;
    vertical_collision(game);
    mraio->pos = mraio->bounds.position;
}

void change_direction(mraio_t *mraio)
{
    if (mraio->vel.x < 0.0f && mraio->direction == 1)
        mraio->direction = -1;
    if (mraio->vel.x > 0.0f && mraio->direction == -1)
        mraio->direction = 1;
    sfSprite_setScale(mraio->sprite, (sfVector2f){3.7 * mraio->direction, 3.7});
}
