#include "../include/game.h"
#include "../include/my.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>

void allocate_enemies(game_t *game)
{
    if (game->enemy_count == 0) {
        fprintf(stderr, "No enemies to display.\n");
        exit(84);
    }
    game->enemies = malloc(sizeof(enemy_t) * game->enemy_count);
    if (!game->enemies) {
        fprintf(stderr, "Malloc error.\n");
        exit(84);
    }
}

static int verify_line(char *line)
{
    char *el = NULL;
    int i = 0;

    if (!line)
        return (0);
    el = strtok(line, " \n");
    if (!el)
        return (0);
    if (atoi(el) < 0 || atoi(el) >= ENEMY_COUNT)
        return (0);
    i++;
    for (i; i < 5; i++) {
        el = strtok(NULL, " \n");
        if (!el)
            return (0);
        if ((i == 2 || i == 3) && atoi(el) < -1)
            return (0);
        if (i == 4)
            for (int j = 0; el[j] != '\0'; j++)
                if (el[j] != 'l' && el[j] != 'r' && el[j] != 'u' && el[j] != 'd')
                    return (0);
    }
    return (1);
}

void count_enemies(game_t *game)
{
    FILE *fp = fopen("level_generator/world_1/level_1/enemies.txt", "r");
    char *line = NULL;
    ssize_t bytes = 1;
    size_t n = 0;

    game->enemy_count = 0;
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
        game->enemy_count++;
    }
    free(line);
    fclose(fp);
    allocate_enemies(game);
    printf("Enemy count: %d\n", game->enemy_count);
}

sfVector2f get_direction(char *direction)
{
    sfVector2f direction_vector = (sfVector2f){0, 0};

    for (int i = 0; direction[i] != '\0'; i++) {
        if (direction[i] == 'l')
            direction_vector.x = -1;
        else if (direction[i] == 'r')
            direction_vector.x = 1;
        if (direction[i] == 'u')
            direction_vector.y = 1;
        else if (direction[i] == 'd')
            direction_vector.y = -1;
    }
    return (direction_vector);
}

void add_enemy(game_t *game, enemy_t *enemy, char *line)
{
    enemy->sprite = sfSprite_create(game->enemy_tileset);
    enemy->type = atoi(strtok(line, " \n"));
    get_data_enemy(enemy, game->biome);
    sfSprite_setTextureRect(enemy->sprite, enemy->rect);
    strtok(NULL, " \n");
    enemy->pos.x = strtof(strtok(NULL, " \n"), NULL) * 3.7f * 16.0f;
    enemy->pos.y = strtof(strtok(NULL, " \n"), NULL) * 3.7f * 16.0f;
    enemy->direction = get_direction(strtok(NULL, " \n"));
    sfSprite_setScale(enemy->sprite, (sfVector2f){3.7, 3.7});
    sfSprite_setPosition(enemy->sprite, enemy->pos);
    enemy->bounds = sfSprite_getGlobalBounds(enemy->sprite);
    enemy->animation = sfClock_create();
    enemy->movement = sfClock_create();
    enemy->frame = 0;
    enemy->max_frames = 2;
    enemy->is_grounded = true;
    enemy->has_gravity = true;
    enemy->invisible = false;
    enemy->in_frame = false;
    enemy->moving = true;
    enemy->vel = (sfVector2f){0, 0};
    enemy->state = ALIVE;
}

void enemies_parsing(game_t *game)
{
    FILE *fp = fopen("level_generator/world_1/level_1/enemies.txt", "r");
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
        add_enemy(game, &game->enemies[i], line);
        i++;
    }
    free(line);
    fclose(fp);
}
