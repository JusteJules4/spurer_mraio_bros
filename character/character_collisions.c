#include "../include/game.h"
#include "../include/my.h"

void object_collision(mraio_t *mraio, object_t *object)
{
    if (object->type == OBJECT_COUNT
        || !rects_overlap(mraio->bounds, object->bounds)
        || object->state != ACTIVE)
        return;
    if (object->type == GROW_MUSHROOM && mraio->powerup == SMALL) {
        mraio->powerup = BIG;
        mraio->frame = 0;
        mraio->powerup_animate = true;
        mraio->moving = false;
        mraio->size = (sfVector2f){16.0f, 32.0f};
        sfSprite_setOrigin(mraio->sprite,
            (sfVector2f){mraio->size.x / 2, mraio->size.y});
        mraio->rect.position.x = 0;
        mraio->bounds.size = (sfVector2f){16.0f * 3.7f, 32.0f * 3.7f};
        mraio->bounds.position.y -= (16.0f * 3.7f);
        sfSprite_setOrigin(mraio->sprite,
            (sfVector2f){mraio->size.x / 2, mraio->size.y});
    }
    if (object->type == FIRE_FLOWER && mraio->powerup != FIRE) {
        mraio->frame = 0;
        mraio->powerup_animate = true;
        mraio->moving = false;
        mraio->vel = (sfVector2f){0.0f, 0.0f};
        mraio->size = (sfVector2f){16.0f, 32.0f};
        sfSprite_setOrigin(mraio->sprite,
            (sfVector2f){mraio->size.x / 2, mraio->size.y});
        mraio->rect.position.x = 0;
        mraio->bounds.size = (sfVector2f){16.0f * 3.7f, 32.0f * 3.7f};
        if (mraio->powerup == SMALL)
            mraio->bounds.position.y -= (16.0f * 3.7f);
        mraio->powerup = FIRE;
        sfSprite_setOrigin(mraio->sprite,
            (sfVector2f){mraio->size.x / 2, mraio->size.y});
    }
    if (object->type == STAR)
        mraio->powerup = INVINCIBLE;
    object->state = COLLECTED;
}

void enemies_collision(game_t *game)
{
    for (int i = 0; i < game->enemy_count; i++) {
        if (!rects_overlap(game->mraio.bounds, game->enemies[i].bounds)
            || game->enemies[i].state == DEAD)
            continue;
        if (game->mraio.vel.y > 0.0f || game->mraio.powerup == INVINCIBLE) {
            if (game->enemies[i].type == KOOPA_SHELL) {
                game->enemies[i].direction.x = ((game->mraio.pos.x -
                    game->enemies[i].pos.x) < 0) ? 1 : -1;
                game->enemies[i].moving = !game->enemies[i].moving;
            }
            else if (game->enemies[i].type == GREEN_KOOPA_GROUND || game->enemies[i].type == GREEN_KOOPA_FLY
                || game->enemies[i].type == RED_KOOPA_GROUND || game->enemies[i].type == RED_KOOPA_FLY) {
                game->enemies[i].type = KOOPA_SHELL;
                game->enemies[i].frame = game->enemies[i].death_frame;
                game->enemies[i].rect.position.x = game->enemies[i].frame * game->enemies[i].rect.size.x;
                if (game->biome < MUSHROOM)
                    game->enemies[i].rect.position.x += 128 * game->biome;
                sfSprite_setTextureRect(game->enemies[i].sprite, game->enemies[i].rect);
                game->enemies[i].moving = false;
            } else
                game->enemies[i].state = DEAD;
            if (game->mraio.powerup != INVINCIBLE) {
                game->mraio.bounds.position.y = game->enemies[i].bounds.position.y - game->mraio.bounds.size.y;
                game->mraio.vel.y = JUMP_FORCE;
            }
            sfClock_restart(game->enemies[i].animation);
        } else {
            if (game->mraio.powerup > SMALL) {
                game->mraio.powerup -= 1;
                continue;
            }
            game->mraio.state = DEAD;
            game->mraio.bounds.position.y += 16.0f * 3.7f;
            game->mraio.pos = game->mraio.bounds.position;
            sfSprite_setPosition(game->mraio.sprite, game->mraio.pos);
        }
    }
}

void horizontal_collision(game_t *game)
{
    for (int i = 0; i < game->tile_count; i++) {
        if (!rects_overlap(game->mraio.bounds, game->tiles[i].bounds))
            continue;
        if (game->mraio.vel.x > 0.0f && game->tiles[i].collision
                && !game->tiles[i].invisible) {
            game->mraio.bounds.position.x = game->tiles[i].bounds.position.x - game->mraio.bounds.size.x;
        } else if (game->mraio.vel.x < 0.0f && game->tiles[i].collision
                && !game->tiles[i].invisible) {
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
    for (int i = 0; i < game->tile_count; i++) {
        if (!rects_overlap(game->mraio.bounds, game->tiles[i].bounds))
            continue;
            if (game->mraio.vel.y > 0.0f && game->tiles[i].collision
                && !game->tiles[i].invisible) {
                game->mraio.bounds.position.y = game->tiles[i].bounds.position.y - game->mraio.bounds.size.y;
                game->mraio.is_grounded = true;
                if (game->tiles[i].interaction && sfKeyboard_isKeyPressed(sfKeyDown))
                    block_interaction(game, &game->tiles[i], TOP);
        } else if (game->mraio.vel.y < 0.0f) {
            block_interaction(game, &game->tiles[i], BOTTOM);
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
