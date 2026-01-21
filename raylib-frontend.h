#include <raylib.h>
#include <string.h>

#define TILESIZE 64
#define HEADERLENGTH currentstage(0)

Texture2D void_texture;
Texture2D floor_texture;
Texture2D wall_texture;
Texture2D goal_texture;
Texture2D box_texture;
Texture2D character_left, character_down, character_up, character_right;

vector priorpos;
enum direction {dleft = 0, ddown = 1, dup = 2, dright = 3};
enum direction playerdirection;
bool keywaslastinput = 1;
int lastmousey, currentmousey;

void fe_init(int x, int y, char* title)
{
	InitWindow(x, y, title);
	
	SetWindowState(FLAG_WINDOW_RESIZABLE);
	SetTargetFPS(20);
	SetExitKey(KEY_NULL);
	
	void_texture	= LoadTexture("./textures/64x64/void.png");
	floor_texture	= LoadTexture("./textures/64x64/floor.png");
	wall_texture	= LoadTexture("./textures/64x64/wall.png");
	goal_texture	= LoadTexture("./textures/64x64/goal.png");
	box_texture	= LoadTexture("./textures/64x64/crate.png");
	character_left	= LoadTexture("./textures/64x64/character-left.png");
	character_up	= LoadTexture("./textures/64x64/character-up.png");
	character_down	= LoadTexture("./textures/64x64/character-down.png");
	character_right	= LoadTexture("./textures/64x64/character-right.png");
}

void fe_deinit(void)
{
	UnloadTexture(void_texture);
	UnloadTexture(floor_texture);
	UnloadTexture(wall_texture);
	UnloadTexture(goal_texture);
	UnloadTexture(box_texture);
	UnloadTexture(character_left);
	UnloadTexture(character_down);
	UnloadTexture(character_up);
	UnloadTexture(character_right);

	CloseWindow();
}

Color itemcolor(int itemnumber)
{
	if(itemnumber == menupos)
	{
		return(YELLOW);
	}
	else
	{
		return(RAYWHITE);
	}
}

bool itemselected(int itemnumber)
{
	return(select && menupos == itemnumber);
}

void menunavigation(int numofmenuitems)
{
	if(keywaslastinput)
	{
		if(menupos < 0)
		{
			menupos = 0;
		}
		if(menupos > numofmenuitems)
		{
			menupos = numofmenuitems;
		}

		if(down && menupos < numofmenuitems)
		{
			menupos ++;
		}
		else if(down)
		{
			menupos = 0;
		}
		if(up && menupos > 0)
		{
			menupos --;
		}
		else if(up)
		{
			menupos = numofmenuitems;
		}
	}
	else
	{
		menupos = (currentmousey / TILESIZE) - 3;
		if(menupos >= 0 && menupos <= numofmenuitems)
		{
			SetMouseCursor(4);
		}
		else
		{
			SetMouseCursor(1);
		}
	}
	
	left = 0; down = 0; up = 0; right = 0;
	restartlevel = 0;
	undomove = 0;
}

void menuheader(char* headertext)
{
	DrawText(headertext, TILESIZE, TILESIZE, TILESIZE, RAYWHITE);
}

void menuitem(char* itemtext, int itemnumber)
{
	DrawText(itemtext,
		 TILESIZE * 2, TILESIZE * (itemnumber + 3), TILESIZE / 2,
		 itemcolor(itemnumber));
}

void mainmenu(void)
{
	menunavigation(3);
	
	if(itemselected(0))
	{
		mainmenuactive = 0;
		select = 0;
	}
	if(itemselected(1))
	{
		levelselect = 1;
		menupos = 0;
		select = 0;
	}
	if(itemselected(2))
	{
		settings = 1;
		menupos = 0;
		select = 0;
	}
	if(itemselected(3))
	{
		gamerunning = 0;
		select = 0;
	}
	
	BeginDrawing();
	
	ClearBackground(BLACK);
	
	menuheader(WINTITLE);
	
	menuitem("Play Game?", 0);
	menuitem("Stage Select?", 1);
	menuitem("Settings?", 2);
	menuitem("Quit ?", 3);

	DrawText("PLEASE NOTE:\n\
		 Controls outside of the menus are\n\
		 the Arrow Keys, WASD Keys,\n\
		 or, the VI Keybindings",
		 TILESIZE * 14, TILESIZE * 4, TILESIZE / 2, GRAY);

	EndDrawing();
}

void pausemenu(void)
{
	menunavigation(5);
	
	/* Continue button */
	if(itemselected(0))
	{
		paused = 0;
		select = 0;
	}
	/* Restart level button */
	if(itemselected(1))
	{
		paused = 0;
		initlevel();
		select = 0;
	}
	/* Next Level button */
	if(itemselected(2))
	{
		paused = 0;
		nextlevel();
		select = 0;
	}
	/* Previous Level button */
	if(itemselected(3))
	{
		paused = 0;
		prevlevel();
		select = 0;
	}
	/* Settings button */
	if(itemselected(4))
	{
		settings = 1;
		menupos = 0;
		select = 0;
	}
	/* Quit button */
	if(itemselected(5))
	{
		gamerunning = 0;
		select = 0;
	}
	
	/* Draw Menu */
	BeginDrawing();
	
	ClearBackground(BLACK);
	menuheader("Paused");
	menuitem("Continue?", 0);
	menuitem("Restart Stage?", 1);
	menuitem("Next Stage?", 2);
	menuitem("Previous Stage?", 3);
	menuitem("Settings?", 4);
	menuitem("Quit ?", 5);
	
	EndDrawing();
}

void settingsmenu(void)
{
	menunavigation(1);
	
	if(itemselected(0))
	{
		select = 0;
		settings = 0;
	}
	if(itemselected(1))
	{
		/* ToggleBorderlessWindowed(); */
		ToggleFullscreen();
		select = 0;
	}
	
	BeginDrawing();
	
	ClearBackground(BLACK);
	menuheader("Settings");
	menuitem("Return?", 0);
	menuitem("Fullscreen?", 1);
	
	EndDrawing();
}

void levelselectmenu(void)
{
	menunavigation(MAXLEVEL + 1);
	
	if(itemselected(0))
	{
		select = 0;
		levelselect = 0;
	}
	/* Handles all level buttons */
	for(int i = 0; i <= MAXLEVEL; i ++)
	{
		if(itemselected(i + 1))
		{
			level = i;
			initlevel();
			levelselect = 0;
			mainmenuactive = 0;
		}
	}
	
	BeginDrawing();
	
	ClearBackground(BLACK);
	menuheader("Stage Select");
	menuitem("Return?", 0);
	/* Presents all levels as menu options */
	for(int i = 0; i <= MAXLEVEL; i ++)
	{
		char levelmenutext[22];
		snprintf(levelmenutext, 22, "Stage - %i", i + 1);
		menuitem(levelmenutext, i + 1);
	}
	
	EndDrawing();
}

void checkinput(void)
{
	gamerunning = !WindowShouldClose();

	/* Keyboard */	
	if(IsKeyPressed(KEY_ESCAPE))
	{
		if(mainmenuactive)
		{
			return;
		}
		menupos = 0;
		keywaslastinput = 1;
		paused = !paused;
		settings = 0;
	}
	if(IsKeyPressed(KEY_LEFT) ||
	   IsKeyPressed(KEY_A) ||
	   IsKeyPressed(KEY_H))
	{
		left = 1;
		keywaslastinput = 1;
	}
	if(IsKeyPressed(KEY_DOWN) ||
	   IsKeyPressed(KEY_S) ||
	   IsKeyPressed(KEY_J))
	{
		down = 1;
		keywaslastinput = 1;
	}
	if(IsKeyPressed(KEY_UP) ||
	   IsKeyPressed(KEY_W) ||
	   IsKeyPressed(KEY_K))
	{
		up = 1;
		keywaslastinput = 1;
	}
	if(IsKeyPressed(KEY_RIGHT) ||
	   IsKeyPressed(KEY_D) ||
	   IsKeyPressed(KEY_L))
	{
		right = 1;
		keywaslastinput = 1;
	}
	if(IsKeyPressed(KEY_ENTER))
	{
		select = 1;
		keywaslastinput = 1;
	}
	if(IsKeyPressed(KEY_R))
	{
		restartlevel = 1;
		keywaslastinput = 1;
	}
	if(IsKeyPressed(KEY_U))
	{
		undomove = 1;
		keywaslastinput = 1;
	}
	if(IsKeyPressed(KEY_N))
	{
		if(paused)
		{
			return;
		}
		nextlevel();
		keywaslastinput = 1;
	}

	/* Mouse */
	lastmousey = currentmousey;
	currentmousey = GetMouseY();
	if(lastmousey != currentmousey)
	{
		keywaslastinput = 0;
	}
	if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
	{
		select = 1;
		keywaslastinput = 0;
	}
	if(!mainmenuactive && !paused && !settings && !levelselect)
	{
		SetMouseCursor(1);
	}
}

void drawtile(int x, int y, Color value)
{
	DrawRectangle(x * TILESIZE, y * TILESIZE,
		      TILESIZE, TILESIZE,
		      value);
}

void drawvoidtile(int x, int y)
{
	DrawTexture(void_texture, x * TILESIZE, y * TILESIZE, WHITE);
}

void drawfloortile(int x, int y)
{
	DrawTexture(floor_texture, x * TILESIZE, y * TILESIZE, WHITE);
}

void drawwalltile(int x, int y)
{
	DrawTexture(wall_texture, x * TILESIZE, y * TILESIZE, WHITE);
}

void drawgoaltile(int x, int y)
{
	DrawTexture(goal_texture, x * TILESIZE, y * TILESIZE, WHITE);
}

void drawerrortile(int x, int y)
{
	drawtile(x, y, MAGENTA);
}

void drawcharacter(int x, int y)
{
	switch(playerdirection)
	{
		case dleft:
			DrawTexture(character_left,
				    x * TILESIZE, y * TILESIZE, WHITE);
			break;
		case ddown:
			DrawTexture(character_down,
				    x * TILESIZE, y * TILESIZE, WHITE);
			break;
		case dup:
			DrawTexture(character_up,
				    x * TILESIZE, y * TILESIZE, WHITE);
			break;
		case dright:
			DrawTexture(character_right,
				    x * TILESIZE, y * TILESIZE, WHITE);
			break;
		default:
			break;
	}
}

void drawbox(int x, int y)
{
	DrawTexture(box_texture, x * TILESIZE, y * TILESIZE, WHITE);
}

void draw(void)
{
	int i = 0;
	
	BeginDrawing();

	/* Fill screen with void */
	for(int x = 0; x <= GetScreenWidth(); x += TILESIZE)
	{
		for(int y = 0; y <= GetScreenHeight(); y += TILESIZE)
		{
			DrawTexture(void_texture, x, y, WHITE);
		}
	}
	
	/* Draw map */
	for(int y = 0; y != stageheight; y ++)
	{
		for(int x = 0; x != stagewidth; x ++)
		{
			switch(currentstage(HEADERLENGTH + i))
			{
				case NA:
					drawvoidtile(x, y);
					break;
				case FL:
					drawfloortile(x, y);
					break;
				case WL:
					drawwalltile(x, y);
					break;
				case GL:
					drawgoaltile(x, y);
					break;
				default:
					drawerrortile(x, y);
					break;
			}
			i ++;
		}
	}

	/* Determine character direction */
	if(priorpos.x > charpos.x)
	{
		playerdirection = dleft;
	}
	else if(priorpos.y < charpos.y)
	{
		playerdirection = ddown;
	}
	else if(priorpos.y > charpos.y)
	{
		playerdirection = dup;
	}
	else if(priorpos.x < charpos.x)
	{
		playerdirection = dright;
	}
	
	/* Draw entities */
	drawcharacter(charpos.x, charpos.y);

	priorpos.x = charpos.x;
	priorpos.y = charpos.y;
	for(int j = 0; j != numofboxes; j ++)
	{
		drawbox(boxes[j].x, boxes[j].y);
	}

	/* Draw Text-fields */
	char numbertext[5];
	char stagetext[32] = "Stage - ";
	snprintf(numbertext, 5, "%02i", level + 1);
	strcat(stagetext, numbertext);
	DrawText(stagetext,
		 stagewidth * TILESIZE + TILESIZE, TILESIZE, TILESIZE / 2,
		 RAYWHITE);
	strcpy(stagetext, "Moves Made - ");
	snprintf(numbertext, 5, "%03i", movesmade);
	strcat(stagetext, numbertext);
	DrawText(stagetext,
		 stagewidth * TILESIZE + TILESIZE, TILESIZE * 2, TILESIZE / 2,
		 RAYWHITE);


	EndDrawing();
}

