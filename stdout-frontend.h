#include <termios.h>	/* Linux stuff to disable the need for newline */
#include <unistd.h>

#define HEADERLENGTH currentlevel(0)

vector priorpos;

void fe_init(int x, int y, char* title)
{
	/* Doing something with the inputs to avoid compiler warnings */
	x = x;
	y = y;
	title[0] = title[0];
}

void fe_deinit(void)
{
}

void checkinput(void)
{
	int input;
	struct termios oldattr, newattr;

	tcgetattr(STDIN_FILENO, &oldattr);
	newattr = oldattr;
	newattr.c_lflag &= ~ICANON;
	newattr.c_lflag &= ~ECHO;
	newattr.c_cc[VMIN] = 1;
	newattr.c_cc[VTIME] = 0;
	tcsetattr(STDIN_FILENO, TCSANOW, &newattr);
	input = getchar();
	tcsetattr(STDIN_FILENO, TCSANOW, &oldattr);

	if(input == 'a')
	{
		left = 1;
	}
	if(input == 's')
	{
		down = 1;
	}
	if(input == 'w')
	{
		up = 1;
	}
	if(input == 'd')
	{
		right = 1;
	}
	if(input == 'r')
	{
		restartlevel = 1;
	}
	if(input == 'u')
	{
		undomove = 1;
	}
	if(input=='n')
	{
		if(level == MAXLEVEL)
		{
			return;
		}
		level ++;
		initlevel();
	}
}

void draw(void)
{
	int i = 0;
	
	/* Show game info */
	printf("\n\n     Level - %02i\nMoves Made - %03i\n\n",
	       level + 1, movesmade);

	/* Draw map */
	for(int y = 0; y != levelheight; y ++)
	{
		for(int x = 0; x != levelwidth; x ++)
		{
			if(charpos.x == x && charpos.y == y)
			{
				printf("i");
				i ++;
				continue;
			}

			bool skip = 0;
			for(int j = 0; j != numofboxes; j ++)
			{
				if(boxes[j].x == x && boxes[j].y == y)
				{
					printf("X");
					skip = 1;
					i ++;
					break;
				}
			}
			if(skip)
			{
				continue;
			}

			switch(currentlevel(HEADERLENGTH + i))
			{
				case NA:
					printf(" ");	
					break;
				case FL:
					printf(" ");;
					break;
				case WL:
					printf("#");
					break;
				case GL:
					printf("+");
					break;
				default:
					printf("E");
					break;
			}
			i ++;
		}
		printf("\n");
	}
}

