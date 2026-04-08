#ifndef GAME_H
#define GAME_H

#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define F 3
#define W 10
#define L 25

#define MAX_STAIRS 50
#define MAX_POLES 50
#define MAX_WALLS 50

typedef struct
{
	int values;
} Cells;

typedef struct 
{
	char name;
	int f;
	int w;
	int l;
	int points;
	char direction;
	int rounds;
	int active;
	int init_f;
	int init_w;
	int init_l;
	int start_f;
	int start_w;
	int start_l;
	int food_poison;
	int disoriented;
	int triggered;
} Player;

typedef struct
{
	int f1;
	int w1;
	int l1;
	int f2;
	int w2;
	int l2;
	int bidirectional;
	int one_way_up;
	int one_way_down; 
} Stairs;

typedef struct
{
	int sf;
        int w;
        int l;
        int ef;
} Poles;

typedef struct
{
	int f;
        int w;
        int l;
} Walls;

typedef struct
{
	int f;
	int w;
	int l;
	int effect;
} Bawana;

typedef struct
{
	int f;
	int w;
	int l;
} Flag;

extern Cells cell[F][W][L];
extern Stairs stair[MAX_STAIRS];
extern Poles pole[MAX_POLES];
extern Walls wall[MAX_WALLS];
extern Flag flag;
extern Bawana bawana[12];
extern int walls_count;
extern int stairs_count;
extern int poles_count;
extern int round_count;

void maze();
void get_seed(const char *filename);
void walls_implement(const char *filename);
void stairs_implement(const char *filename);
void poles_implement(const char *filename);
void flag_implement(const char *filename);
int movement_dice();
char direction_dice(char direction);
int invalid(Player *p, int steps);
void move_player(Player *p, int steps);
void stair_case(Player *p, int remaining_steps);
void pole_blocks(Player *p);
int wall_blocks(Player *p, int steps);
void bawana_implement();
void enter_bawana(Player *p);
void stair_direction();
void triggered_move(Player *p);
void food_poison_move(Player *p);
void disoriented_move(Player *p);
int play_game();
void points_adjust(Player *p);

#endif 

