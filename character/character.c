#include <math.h>
#include <CSFML/Window/Keyboard.h>
#include "../include/game.h"
#include "../include/my.h"

void animate_character(mraio_t *mraio)
{
    sfTime elapsed = sfClock_getElapsedTime(mraio->animation);
    bool run = sfKeyboard_isKeyPressed(sfKeyLShift);
    float time = run ? 0.1 : 0.15;
    int max_frames;

    if (mraio->powerup == SMALL)
        max_frames = 3;
    if (sfTime_asSeconds(elapsed) >= time) {
        sfClock_restart(mraio->animation);
        if (mraio->vel.x != 0)
            mraio->frame = (mraio->frame + 1) % max_frames + 1;
        else
            mraio->frame = 0;
        mraio->rect.position.x = mraio->frame * mraio->size.x;
        sfSprite_setTextureRect(mraio->sprite, mraio->rect);
    }
}

bool rects_overlap(sfFloatRect a, sfFloatRect b)
{
    return (a.position.x < b.position.x + b.size.x &&
            a.position.x + a.size.x > b.position.x &&
            a.position.y < b.position.y + b.size.y &&
            a.position.y + a.size.y > b.position.y);
}

void block_interaction(game_t *game, tile_t *tile)
{
    if (!tile->interaction)
        return;
    if (tile->type == SURPRISE_BLOCK) {
        tile->interaction = false;
        tile->type = SURPRISE_BLOCK_SOLID;
    }
    tile->rect.position = get_position_in_tileset(tile->type, game->biome);
    sfSprite_setTextureRect(tile->sprite, tile->rect);
}

void horizontal_collision(game_t *game)
{
    for (size_t i = 0; i < game->tile_count; i++) {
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

void update_hitbox(sfFloatRect *bounds, sfRectangleShape **hitbox)
{
    sfRectangleShape_setPosition(*hitbox, bounds->position);
    sfRectangleShape_setSize(*hitbox, bounds->size);
}

void change_direction(mraio_t *mraio)
{
    if (sfKeyboard_isKeyPressed(sfKeyLeft) && mraio->direction == 1)
        mraio->direction = -1;
    if (sfKeyboard_isKeyPressed(sfKeyRight) && mraio->direction == -1)
        mraio->direction = 1;
    sfSprite_setScale(mraio->sprite, (sfVector2f){3.7 * mraio->direction, 3.7});
}

void character_handler(game_t *game)
{
    sfTime elapsed = sfClock_getElapsedTime(game->mraio.movement);
    float dt = sfTime_asSeconds(elapsed);
    sfVector2f origin;
    sfVector2f scale;

    if (dt >= 0.01f) {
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
    if (game->mraio.vel.y != 0) {
        game->mraio.rect.position.x = 5 * game->mraio.size.x;
        sfSprite_setTextureRect(game->mraio.sprite, game->mraio.rect);
    }
    change_direction(&game->mraio);
    if (game->debug.display_mraio)
        sfRenderWindow_drawSprite(game->window.render_window,
            game->mraio.sprite, NULL);
    if (game->debug.display_hitboxes)
        sfRenderWindow_drawRectangleShape(game->window.render_window,
            game->mraio.hitbox, NULL);
}
