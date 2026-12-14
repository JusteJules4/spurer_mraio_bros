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
    mraio->rect.position.x = 6 * mraio->size.x;
    sfSprite_setTextureRect(mraio->sprite, mraio->rect);
    sfSprite_setPosition(mraio->sprite, mraio->pos);
}

void animate_character(mraio_t *mraio)
{
    sfTime elapsed = sfClock_getElapsedTime(mraio->animation);
    bool run = sfKeyboard_isKeyPressed(sfKeyLShift);
    float time = run ? 0.1 : 0.15;
    int max_frames;

    if (mraio->state == DEAD) {
        death_animation(mraio);
        return;
    }
    if (mraio->powerup == SMALL)
        max_frames = 3;
    if (sfTime_asSeconds(elapsed) >= time && mraio->state == ALIVE) {
        sfClock_restart(mraio->animation);
        if (mraio->vel.y != 0)
            mraio->frame = 5;
        else if (mraio->vel.x != 0)
            mraio->frame = (mraio->frame + 1) % max_frames + 1;
        else
            mraio->frame = 0;
        mraio->rect.position.x = mraio->frame * mraio->size.x;
        sfSprite_setTextureRect(mraio->sprite, mraio->rect);
    }
}
