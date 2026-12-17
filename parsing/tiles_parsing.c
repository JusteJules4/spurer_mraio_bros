#include "../include/game.h"
#include "../include/my.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>

void allocate_tiles(game_t *game)
{
    if (game->tile_count == 0) {
        fprintf(stderr, "No tiles to display.\n");
        exit(84);
    }
    game->tiles = malloc(sizeof(tile_t) * game->tile_count);
    if (!game->tiles) {
        fprintf(stderr, "Malloc error.\n");
        exit(84);
    }
}

static int verify_line(char *line)
{
    char *el = NULL;
    int id;

    if (!line)
        return (0);
    el = strtok(line, " \n");
    if (!el)
        return (0);
    if (atoi(el) < 0 || atoi(el) >= TILE_COUNT)
        return (0);
    id = atoi(el);
    for (int i = 1; i < 9; i++) {
        el = strtok(NULL, " \n");
        if (!el && i < 8)
            return (0);
        if ((i == 2 || i == 3) && atoi(el) < -1)
            return (0);
        if ((i >= 4 && i <= 7) && (atoi(el) != 0 && atoi(el) != 1))
            return (0);
        if (id == SURPRISE_BLOCK && i == 8 && el && atoi(el) >= OBJECT_COUNT)
            return (0);
    }
    return (1);
}

void count_tiles(game_t *game)
{
    FILE *fp = fopen("level_generator/world_1/level_1/tiles.txt", "r");
    char *line = NULL;
    ssize_t bytes = 1;
    size_t n = 0;

    game->tile_count = 0;
    if (!fp) {
        fprintf(stderr, "Problem while opening file.\n");
        exit(84);
    }
    while (bytes > 0) {
        bytes = getline(&line, &n, fp);
        if (bytes < 0)
            break;
        if (line[0] == '#' || line[0] == '\n')
            continue;
        if (!verify_line(line)) {
            fprintf(stderr, "A line in the file is incorrect.\n");
            exit(84);
        }
        game->tile_count++;
    }
    free(line);
    fclose(fp);
    allocate_tiles(game);
    printf("Tile count: %d\n", game->tile_count);
}

void get_contained_object(game_t *game, tile_t *tile,
    object_t *object, char *object_id)
{
    object->type = atoi(object_id);
    object->sprite = sfSprite_create(game->object_tileset);
    get_data_object(tile, object, game->biome);
    object->animation = sfClock_create();
    object->movement = sfClock_create();
    sfSprite_setScale(object->sprite, (sfVector2f){3.7, 3.7});
    sfSprite_setPosition(object->sprite, object->pos);
    object->bounds = sfSprite_getGlobalBounds(object->sprite);
    object->bounds.size = tile->bounds.size;
    sfSprite_setTextureRect(object->sprite, object->rect);
}

void add_tile(game_t *game, tile_t *tile, char *line)
{
    char *next_el;

    tile->sprite = sfSprite_create(game->tileset);
    tile->type = atoi(strtok(line, " \n"));
    tile->rect = (sfIntRect){get_position_in_tileset(tile->type, game->biome), {16, 16}};
    sfSprite_setTextureRect(tile->sprite, tile->rect);
    strtok(NULL, " \n");
    tile->pos.x = atoi(strtok(NULL, " \n")) * 3.7f * 16.0f;
    tile->pos.y = atoi(strtok(NULL, " \n")) * 3.7f * 16.0f;
    tile->collision = atoi(strtok(NULL, " \n"));
    tile->interaction = atoi(strtok(NULL, " \n"));
    tile->deadly = atoi(strtok(NULL, " \n"));
    tile->invisible = atoi(strtok(NULL, " \n"));
    tile->bottom_animate = false;
    tile->in_frame = false;
    next_el = strtok(NULL, " \n");
    sfSprite_setScale(tile->sprite, (sfVector2f){3.7, 3.7});
    if (tile->type == FLAG) {
        sfSprite_setTexture(tile->sprite, game->object_tileset, false);
        game->flag_tile_x = tile->pos.x / (16.0f * 3.7f);
        tile->pos.x -= 8.0f * 3.7f;
        tile->pos.y += 1.0f * 3.7f;
    }
    if ((tile->type == PIPE_HEAD_LEFT || tile->type == PIPE_HEAD_RIGHT
        || tile->type == PIPE_HEAD_LEFT_GROUND || tile->type == PIPE_HEAD_RIGHT_GROUND)
        && tile->interaction) {
        tile->tp_pos.x = atoi(next_el);
        tile->tp_pos.y = atoi(strtok(NULL, " \n"));
        tile->biome_change = atoi(strtok(NULL, " \n"));
        tile->camera_pos.x = atoi(strtok(NULL, " \n"));
        tile->camera_pos.y = atoi(strtok(NULL, " \n"));
    }
    sfSprite_setPosition(tile->sprite, tile->pos);
    tile->bounds = sfSprite_getGlobalBounds(tile->sprite);
    if ((tile->type == SURPRISE_BLOCK || tile->type == BRICK_1) && next_el)
        get_contained_object(game, tile, &tile->contains, next_el);
    else
        tile->contains.type = OBJECT_COUNT;
    tile->frame = 0;
    tile->animation = sfClock_create();
    tile->movement = sfClock_create();
}

void tiles_parsing(game_t *game)
{
    FILE *fp = fopen("level_generator/world_1/level_1/tiles.txt", "r");
    char *line = NULL;
    ssize_t bytes = 1;
    size_t n = 0;
    int i = 0;

    if (!fp) {
        fprintf(stderr, "Problem while opening file.\n");
        exit(84);
    }
    while (bytes > 0 && i < game->tile_count) {
        bytes = getline(&line, &n, fp);
        if (bytes < 0)
            break;
        if (line[0] == '#' || line[0] == '\n')
            continue;
        add_tile(game, &game->tiles[i], line);
        i++;
    }
    free(line);
    fclose(fp);
}
