#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "config.h"

typedef struct vector {int x; int y;} vector;

bool gamerunning = 1;
bool mainmenuactive = 1, paused = 0, settings = 0, levelselect = 0;
char level = 0;

int menupos = 0;
bool select = 0;

vector boxes[MAXBOXES];
vector charpos;

bool left = 0, down = 0, up = 0, right = 0, restartlevel = 0, undomove = 0;
bool movemade = 0;

#include "levels.h"
#include "physics.h"
#include "raylib-frontend.h"

void initialize(void)
{
	fe_init(WINWIDTH, WINHEIGHT, WINTITLE);
}

void deinitialize(void)
{
	fe_deinit();
}

int main(void)
{
	initialize();
	initlevel();
	draw();
	while(gamerunning)
	{
		checkinput();
		
		if(levelselect)
		{
			levelselectmenu();
			continue;
		}
		if(settings)
		{
			settingsmenu();
			continue;
		}
		if(mainmenuactive)
		{
			mainmenu();
			continue;
		}
		if(paused)
		{
			pausemenu();
			continue;
		}
		
		physics();
		checkforwin();
		draw();
	}
	deinitialize();
	return(0);
}

