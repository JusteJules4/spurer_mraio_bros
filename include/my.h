#ifndef MY_H_
    #define MY_H_

void save_pos(game_t *game);
void count_tiles(game_t *game);
sfVector2i get_position_in_tileset(tile_type_t type, biome_t biome);
void level_parsing(game_t *game);
int init_game(game_t *game);
void view_handler(game_t *game);
void character_handler(game_t *game);
void close_game(game_t *game);

#endif /* MY_H_ */