#include "../include/game.h"
#include "../include/my.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>

static void verify_line(game_t *game, char *line)
{
    char *el = strtok(line, " \n");

    if (strcmp(el, "biome") == 0)
        game->biome = atoi(strtok(NULL, " \n"));
    else if (strcmp(el, "mraio") == 0) {
        game->mraio.pos.x = (atoi(strtok(NULL, " \n")) + 0.5) * 16.0f * 3.7f;
        game->mraio.pos.y = atoi(strtok(NULL, " \n")) * 16.0f * 3.7f;
    }
}

void data_parsing(game_t *game)
{
    FILE *fp = fopen("level_generator/world_1/level_1/data.txt", "r");
    char *line = NULL;
    ssize_t bytes = 1;
    size_t n = 0;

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
        verify_line(game, line);
    }
    free(line);
    fclose(fp);
}
