#include <CSFML/Window/Keyboard.h>
#include "../include/game.h"
#include "../include/my.h"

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
    if (game->mraio.bounds.position.x <= game->window.max_view_x - game->window.size.x / 2) {
        game->mraio.bounds.position.x = game->window.max_view_x - game->window.size.x / 2;
        mraio->vel.x = 0.0f;
    }
    if (game->mraio.bounds.position.x >= game->flag_tile_x * 16 * 3.7) {
        game->mraio.bounds.position.x = game->flag_tile_x * 16 * 3.7;
        mraio->vel.x = 0.0f;
    }
    mraio->pos = mraio->bounds.position;
}

void change_direction(mraio_t *mraio)
{
    if (!mraio->moving)
        return;
    if (sfKeyboard_isKeyPressed(sfKeyLeft) && mraio->direction == 1)
        mraio->direction = -1;
    if (sfKeyboard_isKeyPressed(sfKeyRight) && mraio->direction == -1)
        mraio->direction = 1;
    sfSprite_setScale(mraio->sprite, (sfVector2f){3.7 * mraio->direction, 3.7});
}
