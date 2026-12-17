#include "../include/game.h"
#include "../include/my.h"

void death_animation(mraio_t *mraio)
{
    sfTime anim_elapsed = sfClock_getElapsedTime(mraio->animation);
    sfTime mov_elapsed = sfClock_getElapsedTime(mraio->movement);

    if (sfTime_asSeconds(anim_elapsed) >= 1.0 && mraio->pos.y < 1200)
        if (sfTime_asSeconds(mov_elapsed) > 0.01) {
            mraio->pos.y += 6;
            sfClock_restart(mraio->movement);
        }
    mraio->rect.position = (sfVector2i){6 * mraio->size.x, 0};
    mraio->rect.size = (sfVector2i){16, 16};
    sfSprite_setTextureRect(mraio->sprite, mraio->rect);
    sfSprite_setPosition(mraio->sprite, mraio->pos);
}

void pipe_animation(game_t *game, mraio_t *mraio)
{
    sfTime elapsed = sfClock_getElapsedTime(mraio->movement);

    if (sfTime_asSeconds(elapsed) >= 0.05) {
        sfClock_restart(mraio->movement);
        mraio->bounds.position.y += 7;
        mraio->pos = mraio->bounds.position;
        sfSprite_setPosition(mraio->sprite, mraio->pos);
        if (mraio->pos.y > mraio->saved_pos.y) {
            mraio->vel = (sfVector2f){0.0f, 0.0f};
            mraio->bounds.position.x = mraio->tp_pos.x * 16.0f * 3.7f;
            mraio->bounds.position.y = mraio->tp_pos.y * 16.0f * 3.7f;
            mraio->pos = mraio->bounds.position;
            mraio->pipe_animate = false;
            mraio->moving = true;
            game->biome = game->biome_change;
            sfView_setCenter(game->window.view, (sfVector2f){
                game->window.camera_pos.x * 16.0f * 3.7f,
                game->window.camera_pos.y * 16.0f * 3.7f});
            sfRenderWindow_setView(game->window.render_window, game->window.view);
            game->window.fix_camera = true;
            return;
        }
    }
}

void powerup_animation(mraio_t *mraio)
{
    sfTime elapsed = sfClock_getElapsedTime(mraio->animation);
    int animation_frames[10] = {0, 1, 0, 1, 0, 1, 2, 0, 1, 2};

    mraio->rect.position.y = 48;
    mraio->rect.size = (sfVector2i){16, 32};
    if (sfTime_asSeconds(elapsed) >= 0.075) {
        sfClock_restart(mraio->animation);
        mraio->frame += 1;
        if (mraio->frame == 10 || mraio->frame == -1) {
            mraio->powerup_animate = false;
            mraio->moving = true;
            mraio->rect.position.y = 16;
            sfClock_restart(mraio->movement);
            return;
        }
        mraio->rect.position.x = animation_frames[mraio->frame] * mraio->rect.size.x;
    }
    sfSprite_setTextureRect(mraio->sprite, mraio->rect);
}

void animate_character(mraio_t *mraio)
{
    sfTime elapsed = sfClock_getElapsedTime(mraio->animation);
    bool run = sfKeyboard_isKeyPressed(sfKeyLShift);
    float time = run ? 0.1 : 0.15;

    if (mraio->state == DEAD && mraio->moving) {
        death_animation(mraio);
        return;
    }
    if (sfTime_asSeconds(elapsed) >= time && mraio->state == ALIVE) {
        sfClock_restart(mraio->animation);
        if (mraio->vel.y != 0)
            mraio->frame = 5;
        else if (mraio->vel.x != 0)
            mraio->frame = (mraio->frame + 1) % 3 + 1;
        else
            mraio->frame = 0;
        if (!mraio->moving)
            mraio->frame = 0;
        mraio->rect.position.x = mraio->frame * mraio->size.x;
        sfSprite_setTextureRect(mraio->sprite, mraio->rect);
    }
}
