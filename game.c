#include "game.h"

Cells cell[F][W][L];
Player player[3];
Stairs stair[MAX_STAIRS];
Poles pole[MAX_POLES];
Walls wall[MAX_WALLS];
Flag flag;
Bawana bawana[12];
int walls_count = 0;
int stairs_count = 0;
int poles_count = 0;
int round_count = 0;

void get_seed(const char *filename)
{
        FILE *seed_fp = fopen(filename, "r");
	if (seed_fp == NULL)
		printf("Error opening file Seed.txt\n");
	
	int seed;
        fscanf(seed_fp, "%d", &seed);
	srand(seed);
        fclose(seed_fp);
}

void maze()
{
	int i,j,k;

	for (i=0;i<3;i++)
	{
		for (j=0;j<10;j++)
		{
			for (k=0;k<25;k++)
			{
				int c = rand() % 100; // This will give me only 0-99
						     
				if (c < 25)
					cell[i][j][k].values = 0;
				else if (c > 24 && c < 60)
					cell[i][j][k].values = (rand() % 4) + 1;
				else if (c > 59 && c < 85 )
					cell[i][j][k].values = -((rand() % 2) + 1);
				else if (c > 84 && c < 95)
					cell[i][j][k].values = -((rand() % 3) + 3);
				else
					cell[i][j][k].values = 12 + (rand() % 2);
			}
		}
	}
}

void bawana_implement ()
{
	int n = 0;
	for (int i = 7;i < 10;i++)
	{
		for (int j = 21;j < 25;j++)
		{
			bawana[n].f = 0;
			bawana[n].w = i;
			bawana[n].l = j;
			n++;
		}
	}

	int effects[12] = {1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 5, 5};
	for (int i = 11;i > 0; i--)
	{
		int x = rand() % (i + 1);
		bawana[i].effect = effects[x];
	}
}


void walls_implement(const char *filename)
{
	FILE *wall_fp = fopen(filename, "r");
	if (wall_fp == NULL)
		printf("Error opening file Wall.txt\n");

	int f, w1, w2, l1, l2;

	while ((fscanf(wall_fp, "[%d, %d, %d, %d, %d]", &f, &w1, &l1, &w2, &l2)) == 5)
	{

		if (w1 == w2)
		{
			int small_l = (l1 > l2) ? l2 : l1;
			int large_l = (l1 > l2) ? l1 : l2;

			for (int i = small_l; i <= large_l;i++)
			{
				wall[walls_count].f = f;
				wall[walls_count].w = w1;
				wall[walls_count].l = i;
				walls_count++;
			}
		}
		else if (l1 == l2)
		{
                        int small_w = (w1 > w2) ? w2 : w1;
                        int large_w = (w1 > w2) ? w1 : w2;

                        for (int i = small_w; i <= large_w;i++)
                        {
                                wall[walls_count].f = f;
				wall[walls_count].w = i;
				wall[walls_count].l = l1;
				walls_count++;
                        }
		}
	}
	fclose(wall_fp);
	
	for (int i =20;i < 25;i++)
	{
		wall[walls_count].f = 0;
		wall[walls_count].w = 6;
		wall[walls_count].l = i;
		walls_count++;
	}
	for (int i = 7; i < 10;i++)
	{
		wall[walls_count].f = 0;
		wall[walls_count].w = i;
		wall[walls_count].l = 20;
		walls_count++;
	}
}

void stairs_implement(const char *filename)
{
	FILE *stair_fp = fopen(filename, "r");
	if (stair_fp == NULL)
		printf("Error opening file Stair.txt\n");

	while ((fscanf(stair_fp, "[%d, %d, %d, %d, %d, %d]", &stair[stairs_count].f1, &stair[stairs_count].w1, &stair[stairs_count].l1, &stair[stairs_count].f2, &stair[stairs_count].w2, &stair[stairs_count].l2)) == 6)

	{
		stairs_count++;
	}
	fclose(stair_fp);
}

void stair_direction()
{	
	if (round_count % 5 == 0)
	{
		for (int i = 0;i < stairs_count;i++)
		{
			stair[i].bidirectional = 0;
			stair[i].one_way_up = 0;
			stair[i].one_way_down = 0;
		}

		int stair_dir = (rand() % 3) + 1;
		switch (stair_dir)
		{
			case 1:
			{
				for (int i = 0;i < stairs_count;i++)
				{
					stair[i].bidirectional = 1;
				}
				break;
			}
			case 2:
			{
				for (int i = 0;i < stairs_count;i++)
				{
					stair[i].one_way_up = 1;
				}
				break;
			}
			case 3:
			{
				for (int i = 0;i < stairs_count;i++)
				{
					stair[i].one_way_down = 1;
				}
				break;
			}
		}
	}
}

void poles_implement (const char *filename)
{
	FILE *pole_fp = fopen(filename, "r");
	if (pole_fp == NULL)
		printf("Error opening file Pole.txt\n");

	while ((fscanf(pole_fp, "[%d, %d, %d, %d]", &pole[poles_count].sf, &pole[poles_count].ef, &pole[poles_count].w, &pole[poles_count].l)) == 4)
	{			
		poles_count++;
	}
	fclose(pole_fp);
}

void flag_implement (const char *filename)
{
	FILE *flag_fp = fopen(filename, "r");
	if (flag_fp == NULL)
		printf("Error opening File.txt\n");

	fscanf(flag_fp, "[%d, %d, %d]", &flag.f, &flag.w, &flag.l);
	fclose(flag_fp);
}

int movement_dice()
{
	return (rand() % 6) + 1;
}

char direction_dice(char direction)
{
	int x = (rand() % 6 + 1);

	switch (x)
	{
		case 2: direction = 'N'; break;
		case 3: direction = 'E'; break;	
		case 4: direction = 'S'; break;
		case 5: direction = 'W'; break;
		default: direction = direction; break;
	}
	return direction;
}

int wall_blocks(Player *p, int steps)
{
	int next_f, next_w, next_l;
        switch (p->direction)
        {
                case 'N':
			for (int i = 0;i < steps;i++)
			{
	                        next_f = p->f;
	                        next_w = p->w - 1;
        	                next_l = p->l;
				for (int j = 0;j < walls_count;j++)
				{
					if (next_f == wall[j].f && next_w == wall[j].w && next_l == wall[j].l)
						return 1;
				}
			}
                        break;

                case 'E':
                        for (int i = 0;i < steps;i++)
                        {
                                next_f = p->f;
                                next_w = p->w;
                                next_l = p->l + 1;
                                for (int j = 0;j < walls_count;j++)
                                {
                                        if (next_f == wall[j].f && next_w == wall[j].w && next_l == wall[j].l)
                                                return 1;
                                }
                        }
                        break;

                case 'W':
                        for (int i = 0;i < steps;i++)
                        {
                                next_f = p->f;
                                next_w = p->w;
                                next_l = p->l - 1;
                                for (int j = 0;j < walls_count;j++)
                                {
                                        if (next_f == wall[j].f && next_w == wall[j].w && next_l == wall[j].l)
                                                return 1;
                                }
                        }
                        break;

                case 'S':
                        for (int i = 0;i < steps;i++)
                        {
                                next_f = p->f;
                                next_w = p->w + 1;
                                next_l = p->l;
                                for (int j = 0;j < walls_count;j++)
                                {
                                        if (next_f == wall[j].f && next_w == wall[j].w && next_l == wall[j].l)
                                                return 1;
                                }
                        }
			break;
	}
	return 0;
}

int invalid(Player *p, int steps)
{
	int next_f, next_w, next_l;
        switch (p->direction)
     	{
		case 'N': 
			if ((p->w - steps) < 0)
				return 1;
			next_f = p->f;
			next_w = p->w - steps;
			next_l = p->l;
			break;
		
		case 'E':
			if ((p->l + steps) > 24)
				return 1;
			next_f = p->f;
			next_w = p->w;
			next_l = p->l + steps;
			break;

		case 'W':
			if ((p->l - steps) < 0)
				return 1;
                        next_f = p->f;
                        next_w = p->w;
                        next_l = p->l - steps;
                        break;

		case 'S':
			if ((p->w + steps) > 9)
                        	return 1;
			next_f = p->f;
                        next_w = p->w + steps;
                        next_l = p->l;
                        break;
	}

	for (int i=6;i<10;i++)
	{
		for(int j=8;j<17;j++)
		{
			if (next_f == 0 && next_w == i && next_l == j)
				return 1;
		}
	}

	for (int i=0;i<6;i++)
        {
                for(int j=8;j<17;j++)
                {
                        if (next_f == 1 && next_w == i && next_l == j)
                                return 1;
                }
        }
	
	for (int i=0;i<10;i++)
        {
                for(int j=0;j<8;j++)
                {
                        if (next_f == 2 && next_w == i && next_l == j)
                                return 1;
                }
        }
	
	for (int i=0;i<10;i++)
        {
                for(int j=17;j<25;j++)
                {
                        if (next_f == 2 && next_w == i && next_l == j)
                                return 1;
                }
        }
	return 0;
}

void stair_case(Player *p, int remaining_steps)
{
	for (int i = 0; i < stairs_count; i++)
	{
		if (stair[i].bidirectional)
		{
			if (stair[i].f1 == p->f && stair[i].w1 == p->w && stair[i].l1 == p->l)
                	{
				for (int j = 0;j < remaining_steps;j++)
				{
					if (invalid(p, remaining_steps) || wall_blocks(p, remaining_steps))
					{
						printf("%c lands on [%d, %d, %d] which is a stair cell. But cannot take the stair because cannot continue remaining path. So remaining at [%d, %d, %d]\n", p->name, p->f, p->w, p->l, p->f, p->w, p->l);
						return;
					}
				}
                		printf("%c lands on [%d, %d, %d] which is a stair cell. %c takes the stairs and now placed at [%d, %d, %d] in floor %d.\n", p->name, p->f, p->w, p->l, p->name, stair[i].f2, stair[i].w2, stair[i].l2, stair[i].f2);
                        	p->f = stair[i].f2;
                        	p->w = stair[i].w2;
                        	p->l = stair[i].l2;
                 	}
			else if (stair[i].f2 == p->f && stair[i].w2 == p->w && stair[i].l2 == p->l)
                 	{
                                for (int j = 0;j < remaining_steps;j++)
                                {
                                        if (invalid(p, remaining_steps) || wall_blocks(p, remaining_steps))
                                        {
						printf("%c lands on [%d, %d, %d] which is a stair cell. But cannot take the stair because cannot continue remaining path. So remaining at [%d, %d, %d]\n", p->name, p->f, p->w, p->l, p->f, p->w, p->l);
                                                return;
                                        }
                                }
                 		printf("%c lands on [%d, %d, %d] which is a stair cell. %c takes the stairs and now placed at [%d, %d, %d] in floor %d.\n", p->name, p->f, p->w, p->l, p->name, stair[i].f1, stair[i].w1, stair[i].l1, stair[i].f1);
                        	p->f = stair[i].f1;
                        	p->w = stair[i].w1;
                        	p->l = stair[i].l1;
                 	}
		}
		else if (stair[i].one_way_up)
		{
 	       		if (stair[i].f1 == p->f && stair[i].w1 == p->w && stair[i].l1 == p->l)
               		{
                                for (int j = 0;j < remaining_steps;j++)
                                {
                                        if (invalid(p, remaining_steps) || wall_blocks(p, remaining_steps))
                                        {
						printf("%c lands on [%d, %d, %d] which is a stair cell. But cannot take the stair because cannot continue remaining path. So remaining at [%d, %d, %d]\n", p->name, p->f, p->w, p->l, p->f, p->w, p->l);
                                                return;
                                        }
                                }
        	       		printf("%c lands on [%d, %d, %d] which is a stair cell. %c takes the stairs and now placed at [%d, %d, %d] in floor %d.\n", p->name, p->f, p->w, p->l, p->name, stair[i].f2, stair[i].w2, stair[i].l2, stair[i].f2);
                       		p->f = stair[i].f2;
                       		p->w = stair[i].w2;
                       		p->l = stair[i].l2;
               		}
	       		else if (stair[i].f2 == p->f && stair[i].w2 == p->w && stair[i].l2 == p->l)
	       		{
                		return;
			}	
		}
		else if (stair[i].one_way_down)
		{
			if (stair[i].f1 == p->f && stair[i].w1 == p->w && stair[i].l1 == p->l)
			{
				return;
			}
			else if (stair[i].f2 == p->f && stair[i].w2 == p->w && stair[i].l2 == p->l)
			{
                                for (int j = 0;j < remaining_steps;j++)
                                {
                                        if (invalid(p, remaining_steps) || wall_blocks(p, remaining_steps))
                                        {
						printf("%c lands on [%d, %d, %d] which is a stair cell. But cannot take the stair because cannot continue remaining path. So remaining at [%d, %d, %d]\n", p->name, p->f, p->w, p->l, p->f, p->w, p->l);
                                                return;
                                        }
                                }
				printf("%c lands on [%d, %d, %d] which is a stair cell. %c takes the stairs and now placed at [%d, %d, %d] in floor %d.\n", p->name, p->f, p->w, p->l, p->name, stair[i].f1, stair[i].w1, stair[i].l1, stair[i].f1);
                        	p->f = stair[i].f1;
                        	p->w = stair[i].w1;
                        	p->l = stair[i].l1;
			}
		}
	}
}

void pole_blocks(Player *p)
{
	for (int i = 0;i < poles_count;i++)
	{
		if (pole[i].sf == p->f && pole[i].w == p->w && pole[i].l == p->l)
		{
			p->f = pole[i].ef;
			printf("%c lands on [%d, %d, %d] which is a pole cell. %c slides down and now placed at [%d, %d, %d] in floor %d.\n", p->name, pole[i].sf, p->w, p->l, p->name, pole[i].ef, p->w, p->l, pole[i].ef);
		}
	}
	return;
}

void enter_bawana (Player *p)
{
	int x = rand() % 12;

	p->f = bawana[x].f;
	p->w = bawana[x].w;
	p->l = bawana[x].l;

	switch (bawana[x].effect)
	{
		case 1:
			{ // food poison
				printf("%c is place on a Food Poisoning cell and effects take place.\n", p->name);
				p->food_poison = 3;
				printf("%c eats from Bawana and have a bad case of food poisoning. Will need three rounds to recover.\n", p->name);
			}
			break;

		case 2: // disoriented
			{
				printf("%c eats from Bawana and is disoriented and is placed at the entrance of Bawana with 50 movement points.\n", p->name);
				p->disoriented = 4;
				p->points = 50;
                                p->f = 0;
                                p->w = 9;
                                p->l = 19;
                                p->direction = 'N';
			}
			break;

		case 3: // triggered
			{
				printf("%c eats from Bawana and is triggered due to bad quality of food. %c is placed at the entrance of Bawana with 50 movement points.\n", p->name, p->name);
				p->triggered = 1;
				p->points = 50;
				p->f = 0;
				p->w = 9;
				p->l = 19;
				p->direction = 'N';
			}
			break;

		case 4: // happy
			{
				printf("%c eats from Bawana and is happy. %c is placed at the entrance of Bawana with 200 movement points.\n", p->name, p->name);
                                p->points = 200;
                                p->f = 0;
                                p->w = 9;
                                p->l = 19;
                                p->direction = 'N';		
			}
			break;

		case 5: // other
			{
				p->points = (rand() % 91) + 10;
				p->f = 0;
				p->w = 9;
				p->l = 19;
				printf("%c eats from Bawana and earns %d movement points and is placed at the [%d, %d, %d].\n", p->name, p->points, p->f, p->w, p->l);
			}
			break;
	}
}

void points_adjust(Player *p)
{
	if (cell[p->f][p->w][p->l].values >= 0 && cell[p->f][p->w][p->l].values < 10)
	{
		p->points = p->points - cell[p->f][p->w][p->l].values;
	}
	else if (cell[p->f][p->w][p->l].values < 0)
	{
		p->points = p->points - cell[p->f][p->w][p->l].values;
	}
	else
	{
		p->points = p->points * (cell[p->f][p->w][p->l].values - 10);
	}
}

void food_poison_move(Player *p)
{
	printf("%c is still food poisoned and misses the turn.\n", p->name);
        p->food_poison--;
        if (p->food_poison == 0)
        {
        	printf("%c is now fit to proceed from the food poisoning episode and now again placed on bawana and the effects take place.\n", p->name);
                enter_bawana(p);
        }
}

void triggered_move(Player *p)
{
	int steps = movement_dice();
        int triggered_steps = (2 * steps);
        if (!wall_blocks(p, triggered_steps) && !invalid(p, triggered_steps) && !(p->w - triggered_steps < 0))
        {
        	for (int step = 0;step < triggered_steps;step++)
                {
                	p->w = p->w - 1;
                        stair_case(p, (triggered_steps - (step + 1)));
                }
	
	printf("%c is triggered and rolls %d on the movement dice and move in the North and moves %d cells and is placed at the [%d, %d, %d].\n", p->name, steps, triggered_steps, p->f, p->w, p->l);
        p->triggered = 0;
        }
        else
        	printf("Can't process this step because of blocked by a wall or goes out of the boundary\n");
}

void disoriented_move(Player *p)
{
	p->direction = direction_dice(p->direction);
        int steps = movement_dice();
        move_player(p, steps);
        p->disoriented--;
        if (p->disoriented == 0)
        	printf("%c has recovered from disorientation.\n", p->name);
}

void move_player(Player *p, int steps)
{
	int moved_steps = 1; // this is only for stairs
	switch (p->direction)
	{
		case 'N':
			{
			if (!invalid(p, steps))
			{
				if (wall_blocks(p, steps))
				{
					printf("%c rolls and %d on the movement dice and cannot move in the North. Player remains at [%d, %d, %d]\n", p->name, steps, p->f, p->w, p->l);
					p->points = p->points - 2;
					goto label;
				}

				printf("%c rolls and %d on the movement dice and moves North by %d cells and will land at [%d, %d, %d]\n", p->name, steps, steps, p->f, (p->w - steps), p->l);
				for (int i = 0; i < steps; i++)
				{
					p->w = p->w - 1;
					moved_steps++;
					stair_case(p, (steps - moved_steps));
					pole_blocks(p);
					points_adjust(p);
				}
			}
			else
			{
				p->points = p->points - 2;
				printf("%c rolls and %d on the movement dice and cannot move in the North. Player remains at [%d, %d, %d]\n", p->name, steps, p->f, p->w, p->l);
				break;
			}
			}
			break;
		case 'E':
			{
                        if (!invalid(p, steps))
			{
                                if (wall_blocks(p, steps))
                                {
                                        printf("%c rolls and %d on the movement dice and cannot move in the East. Player remains at [%d, %d, %d]\n", p->name, steps, p->f, p->w, p->l);
                                        p->points = p->points - 2;
                                        goto label;
                                }

				printf("%c rolls and %d on the movement dice and moves East by %d cells and will land at [%d, %d, %d]\n", p->name, steps, steps, p->f, p->w, (p->l + steps));
				for(int i = 0; i < steps; i++)
				{
					p->l = p->l + 1;
					moved_steps++;
					stair_case(p, (steps - moved_steps));
                                        pole_blocks(p);
					points_adjust(p);
				}
			}
			else
			{
				p->points = p->points - 2;
				printf("%c rolls and %d on the movement dice and cannot move in the East. Player remains at [%d, %d, %d]\n", p->name, steps, p->f, p->w, p->l);
				break;
			}
			}
			break;
		case 'S':
			{
                        if (!invalid(p, steps))
			{
                                if (wall_blocks(p, steps))
                                {
                                        printf("%c rolls and %d on the movement dice and cannot move in the South. Player remains at [%d, %d, %d]\n", p->name, steps, p->f, p->w, p->l);
                                        p->points = p->points - 2;
                                        goto label;
                                }

				printf("%c rolls and %d on the movement dice and moves South by %d cells and will land at [%d, %d, %d]\n", p->name, steps, steps, p->f, (p->w + steps), p->l);
				for (int i = 0; i < steps; i++)
				{
		 			p->w = p->w + 1;
					moved_steps++;
					stair_case(p, (steps - moved_steps));
					pole_blocks(p);
 					points_adjust(p);
				}
			}
			else
			{
				p->points = p->points - 2;
				printf("%c rolls and %d on the movement dice and cannot move in the South. Player remains at [%d, %d, %d]\n", p->name, steps, p->f, p->w, p->l);
				break;
			}
			}
			break;
		case 'W':
			{
                        if (!invalid(p, steps))
			{
                                if (wall_blocks(p, steps))
                                {
                                        printf("%c rolls and %d on the movement dice and cannot move in the West. Player remains at [%d, %d, %d]\n", p->name, steps, p->f, p->w, p->l);
                                        p->points = p->points - 2;
                                        goto label;
                                }

				printf("%c rolls and %d on the movement dice and moves West by %d cells and will land at [%d, %d, %d]\n", p->name, steps, steps, p->f, p->w, (p->l - steps));
				for (int i = 0; i < steps; i++)
				{
		 			p->l = p->l - 1;
					moved_steps++;
					stair_case(p, (steps - moved_steps));
					pole_blocks(p);
					points_adjust(p);
				}			
			}
			else
			{
				p->points = p->points - 2;
				printf("%c rolls and %d on the movement dice and cannot move in the West. Player remains at [%d, %d, %d]\n", p->name, steps, p->f, p->w, p->l);
				break;
			}
			}
			break;
	}
label:
	printf("Player %c's current position = [%d, %d, %d]\n", p->name, p->f, p->w, p->l);
	switch (p->direction)
	{
		case 'N': 
			{
				printf("Player %c's current direction = North\n", p->name);
				break;
			}
		case 'E':
                        {
                                printf("Player %c's current direction = East\n", p->name);
                                break;
                        }
                case 'W':
                        {
                                printf("Player %c's current direction = West\n", p->name);
                                break;
                        }
                case 'S':
                        {
                                printf("Player %c's current direction = South\n", p->name);
                                break;
                        }
	}
	
	if (p->points > 250)
		p->points = 250;

	printf("Player %c's points = %d\n", p->name, p->points);
	if (p->points <= 0)
	{
		printf("%c movement points are depleted and requires replenishment. Transporting to Bawana.\n", p->name);
		enter_bawana(p);
	}
}

int play_game()
{
        get_seed("seed.txt");
        maze();
        walls_implement("walls.txt");
        stairs_implement("stairs.txt");
        poles_implement("poles.txt");
        flag_implement("flag.txt");
        bawana_implement();

	Player player[3] = {
                {'A', 0, 6, 12, 100, 'N', 0, 0, 0, 6, 12, 0, 5, 12, 0, 0, 0},
                {'B', 0, 9, 8, 100, 'W', 0, 0, 0, 9, 8, 0, 9, 7, 0, 0, 0},
                {'C', 0, 9, 16, 100, 'E', 0, 0, 0, 9, 16, 0, 9, 17, 0, 0, 0}
        };

        int Game_Over = 0;
        int steps;
        int i = 0;
        int roll;

        while (!Game_Over)
        {
                printf("Player %c's Turn:\n", player[i].name);

                if (player[i].active)
                {
                        if (player[i].food_poison)
                                food_poison_move(&player[i]);

                        else if (player[i].triggered)
                                        triggered_move(&player[i]);

                        else if (player[i].disoriented)
                                        disoriented_move(&player[i]);

                        else if (((player[i].rounds + 1) % 4) == 0)
                                {
                                        player[i].direction = direction_dice(player[i].direction);
                                        steps = movement_dice();
					move_player(&player[i], steps);
                                }
                        else
                        {
                                steps = movement_dice();
				move_player(&player[i], steps);
                        }
                      
                        player[i].rounds++;

                        for (int j = 0; j < 3;j++)
                        {
                                if (i != j && player[j].active && player[i].f == player[j].f && player[i].w == player[j].w && player[i].l == player[j].l)
                                {
                                        printf("Player %c captures player %c\n", player[i].name, player[j].name);
                                        player[j].f = player[j].init_f;
                                        player[j].w = player[j].init_w;
                                        player[j].l = player[j].init_l;
                                        player[j].active = 0;
                                        printf("Player %c moves back to starting are\n", player[j].name);
                                }

                        }
                }

                else
                {
                        roll = movement_dice();
                        if (roll == 6)
                        {
                                player[i].active = 1;
                                printf("%c is at the starting area and rolls 6 on the movement dice and is placed on [%d, %d, %d] of the maze.\n", player[i].name, player[i].start_f, player[i].start_w, player[i].start_l);
                                player[i].f = player[i].start_f;
                                player[i].w = player[i].start_w;
                                player[i].l = player[i].start_l;
                                printf("Position = [%d, %d, %d]\n", player[i].f, player[i].w, player[i].l);
                        }
                        else
                                printf("%c is at the starting area and rolls %d on the movement dice cannot enter the maze.\n", player[i].name, roll);
                }

                if (player[i].f == flag.f && player[i].w == flag.w && player[i].l == flag.l)
                        {
                                printf("Player %c has caught the Flag. Game Over...!\n", player[i].name);
                                Game_Over = 1;
                                return Game_Over;
                        }
                round_count++;
                if (round_count % 5 == 0)
                        stair_direction();

                i = (i + 1) % 3;
	}		
}
