#ifndef GAME_H_
    #define GAME_H_

    #include <CSFML/Graphics.h>

    #define WALK_ACCEL 900.0f
    #define RUN_ACCEL 1300.0f
    #define FRICTION 700.0f
    #define SKID_DECEL 1800.0f
    #define MAX_WALK_SPD 400.0f
    #define MAX_RUN_SPD 600.0f
    #define JUMP_FORCE -730.0f
    #define GRAVITY_UP 1000.0f
    #define GRAVITY_DOWN 2600.0f
    #define MAX_FALL_SPD 650.0f
    #define MAX_WALK_SPD_OTHER 150.0f
    #define STAR_BOUNCE_SPD -820.0f

    #define OVERWORLD_BG_COLOR sfColor_fromRGB(92, 148, 252)
    #define UNDERGROUND_BG_COLOR sfColor_fromRGB(0, 0, 0)

typedef enum {
    OVERWORLD,
    UNDERGROUND,
    CASTLE,
    UNDERWATER,
    MUSHROOM,
    SNOW
} biome_t;

typedef enum {
    TOP,
    BOTTOM,
    LEFT,
    RIGHT
} collision_type_t;

typedef enum {
    SMALL,
    BIG,
    FIRE,
    INVINCIBLE
} mraio_powerup_t;

typedef enum {
    ALIVE,
    DEAD
} state_t;

typedef struct {
    sfSprite *sprite;
    sfTexture *texture;
    sfIntRect rect;
    sfFloatRect bounds;
    sfRectangleShape *hitbox;
    sfVector2f size;
    sfVector2f pos;
    sfVector2f vel;
    int frame;
    sfClock *animation;
    sfClock *movement;
    mraio_powerup_t powerup;
    state_t state;
    sfVector2f saved_pos;
    bool is_grounded;
    bool powerup_animate;
    bool pipe_animate;
    bool moving;
    int direction;
    sfVector2f tp_pos;
} mraio_t;

typedef struct {
    sfRenderWindow *render_window;
    sfVideoMode video_mode;
    sfVector2u size;
    sfView *view;
    float max_view_x;
    sfFloatRect generation;
    bool cursor;
    bool fix_camera;
    sfVector2f camera_pos;
} window_t;

typedef enum {
    COIN_COLLECT,
    GROW_MUSHROOM,
    FIRE_FLOWER,
    STAR,
    LIFE_MUSHROOM,
    OBJECT_COUNT
} object_type_t;

typedef enum {
    HIDDEN,
    APPEARING,
    ACTIVE,
    COLLECTED
} object_state_t;

typedef struct {
    sfSprite *sprite;
    sfIntRect rect;
    sfFloatRect bounds;
    sfVector2f pos;
    object_type_t type;
    sfVector2f direction;
    sfVector2f vel;
    object_state_t state;
    int frame;
    int base;
    sfClock *animation;
    sfClock *movement;
    bool move;
    bool animate;
    bool is_grounded;
} object_t;

typedef enum {
    CRACKED_BLOCK,
    BRICK_1,
    BRICK_2,
    SOLID_BLOCK_1,
    CASTLE_TOP_EMPTY,
    CASTLE_TOP_FULL,
    CASTLE_DOOR_TOP,
    BULLET_HEAD,
    SOLID_BLOCK_2,
    TREE_TRUNK,
    BRIDGE,
    CASTLE_DOOR_LEFT,
    CASTLE_BRICK,
    CASTLE_DOOR_RIGHT,
    CASTLE_DOOR_BOTTOM,
    BULLET_MIDDLE,
    SOLID_BLOCK_3,
    ROPE_TOP_LEFT,
    ROPE_TOP,
    ROPE_TOP_RIGHT,
    THING_3_TOP,
    THING_4_TOP,
    BULLET_BOTTOM,
    DISASSEMBLED_BRICK,
    SMALL_TREE_TRUNK,
    FENCE,
    ROPE_SIDE,
    THING_3_BOTTOM,
    THING_4_BOTTOM,
    TREE_LEAVES_1_LEFT,
    TREE_LEAVES_1_MIDDLE,
    TREE_LEAVES_1_RIGHT,
    TREE_LEAVES_2_LEFT,
    TREE_LEAVES_2_MIDDLE,
    TREE_LEAVES_2_RIGHT,
    SMALL_TREE_TOP,
    PIPE_HEAD_LEFT,
    PIPE_HEAD_RIGHT,
    BUSH_LEFT,
    BUSH_MIDDLE,
    BUSH_RIGHT,
    SMALL_BUSH,
    LITTLE_TREE,
    SMALL_TREE_BOTTOM,
    PIPE_SIDE_LEFT,
    PIPE_SIDE_RIGHT,
    BRIDGE_FENCE,
    LINE_THING,
    BIG_BUSH_TOP,
    PIPE_HEAD_RIGHT_GROUND,
    PIPE_SIDE_RIGHT_GROUND,
    PIPE_JOIN_1,
    FLAGPOLE_TOP,
    BIG_BUSH_UP_LEFT,
    BIG_BUSH_LEFT,
    BIG_BUSH_MIDDLE,
    BIG_BUSH_RIGHT,
    BIG_BUSH_UP_RIGHT,
    PIPE_HEAD_LEFT_GROUND,
    PIPE_SIDE_LEFT_GROUND,
    PIPE_JOIN_2,
    FLAGPOLE,
    CLOUD_TOP_LEFT,
    CLOUD_TOP_MIDDLE,
    CLOUD_TOP_RIGHT,
    WATER_SURFACE,
    SMALL_CLOUD,
    CLOUD_BOTTOM_LEFT,
    CLOUD_BOTTOM_MIDDLE,
    CLOUD_BOTTOM_RIGHT,
    WATER,
    WATER_BRIDGE,
    SURPRISE_BLOCK,
    SURPRISE_BLOCK_SOLID,
    COIN,
    AXE,
    FLAG,
    TILE_COUNT
} tile_type_t;

typedef struct {
    sfSprite *sprite;
    sfIntRect rect;
    sfFloatRect bounds;
    sfVector2f pos;
    sfVector2f base_pos;
    tile_type_t type;
    bool collision;
    bool interaction;
    bool deadly;
    bool invisible;
    bool bottom_animate;
    bool in_frame;
    int frame;
    biome_t biome_change;
    sfVector2f tp_pos;
    sfVector2f camera_pos;
    sfSprite *particles[4];
    sfClock *animation;
    sfClock *movement;
    object_t contains;
} tile_t;

typedef enum {
    GOOMBA,
    BUZZY_BEETLE,
    SQUID,
    BULLET_BILL,
    HAMMER,
    GREEN_KOOPA_GROUND,
    GREEN_KOOPA_FLY,
    GREEN_PIRANHA,
    LAKITU,
    GREEN_CHEEP_CHEEP,
    HAMMER_BRO,
    KING_KOOPA,
    RED_KOOPA_GROUND,
    RED_KOOPA_FLY,
    RED_PIRANHA,
    SPINY_BALL,
    SPINY,
    RED_CHEEP_CHEEP,
    FIREBALL,
    KOOPA_SHELL,
    ENEMY_COUNT
} enemy_type_t;

typedef struct {
    sfSprite *sprite;
    sfIntRect rect;
    sfFloatRect bounds;
    sfVector2f pos;
    enemy_type_t type;
    sfVector2f direction;
    sfVector2f vel;
    state_t state;
    sfClock *animation;
    sfClock *movement;
    int frame;
    int max_frames;
    int death_frame;
    bool is_grounded;
    bool has_gravity;
    bool invisible;
    bool in_frame;
    bool moving;
} enemy_t;

typedef struct {
    bool display_mraio;
    bool display_hitboxes;
    bool display_tiles;
    bool display_enemies;
    bool display_objects;
} debug_t;

typedef struct {
    window_t window;
    mraio_t mraio;
    sfTexture *tileset;
    tile_t *tiles;
    int tile_count;
    sfClock *global_tiles_anim;
    int global_tiles_frame;
    sfTexture *enemy_tileset;
    enemy_t *enemies;
    int enemy_count;
    sfClock *global_enemies_anim;
    int global_enemies_frame;
    sfTexture *object_tileset;
    object_t *objects;
    int object_count;
    int flag_tile_x;
    biome_t biome;
    biome_t biome_change;
    unsigned int world;
    unsigned int level;
    debug_t debug;
    sfClock *timer;
} game_t;

#endif /* GAME_H_ */