#ifndef MY_H_
    #define MY_H_

void save_pos(game_t *game);
void data_parsing(game_t *game);
void count_tiles(game_t *game);
void count_enemies(game_t *game);
sfVector2i get_position_in_tileset(tile_type_t type, biome_t biome);
void get_data_enemy(enemy_t *enemy, biome_t biome);
void get_data_object(tile_t *tile, object_t *object, biome_t biome);
void tiles_parsing(game_t *game);
void enemies_parsing(game_t *game);
int init(game_t *game);
void view_handler(game_t *game);
bool rects_overlap(sfFloatRect a, sfFloatRect b);
void tiles_animations(game_t *game, tile_t *tile, sfClock *global_anim, int frame);
void tiles_handler(game_t *game);
void enemies_handler(game_t *game);
void objects_handler(game_t *game);
void change_direction(mraio_t *mraio);
void block_interaction(game_t *game, tile_t *tile, collision_type_t type);
void object_collision(mraio_t *mraio, object_t *object);
void enemies_collision(game_t *game);
void horizontal_collision(game_t *game);
void vertical_collision(game_t *game);
void move_character(game_t *game, mraio_t *mraio, float dt);
void pipe_animation(game_t *game, mraio_t *mraio);
void powerup_animation(mraio_t *mraio);
void animate_character(mraio_t *mraio);
void character_handler(game_t *game);
void close_game(game_t *game);

#endif /* MY_H_ */