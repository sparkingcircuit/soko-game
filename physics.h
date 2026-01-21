#define MOVEBUFFERLENGTH 256

char movebuffer[(MAXBOXES * 2) + 2][MOVEBUFFERLENGTH];
int movebufferindex = 0;
int movesmade = 0;

/* Returns ID of any boxes at a location.
 * If there are not any, returns -1 */
int isboxat(int x, int y)
{
	for(int i = 0; i != numofboxes; i ++)
	{
		if(boxes[i].x == x && boxes[i].y == y)
		{
			return(i);
		}
	}
	return(-1);
}

void clearmovebuffer(void)
{
	for(int i = 0; i != MAXBOXES + 2; i ++)
	{
		for(int j = 0; j != MOVEBUFFERLENGTH; j ++)
		{
			movebuffer[i][j] = 0;
		}
	}
	movebufferindex = 0;
	movesmade = 0;
}

void shiftmovebuffer(void)
{
	for(int i = 0; i != MOVEBUFFERLENGTH; i ++)
	{
		for(int j = 0; j != MAXBOXES + 2; j ++)
		{
			movebuffer[j][i] = movebuffer[j][i + 1];
		}
	}
}

void savemovetomovebuffer(void)
{
	if(movebufferindex == MOVEBUFFERLENGTH - 1)
	{
		shiftmovebuffer();
		movebufferindex --;
	}
	for(int i = 0; i != numofboxes; i ++)
	{
		movebuffer[ i * 2     ][movebufferindex] = boxes[i].x;
		movebuffer[(i * 2) + 1][movebufferindex] = boxes[i].y;
	}
	movebuffer[MAXBOXES + 1][movebufferindex] = charpos.x;
	movebuffer[MAXBOXES][movebufferindex] = charpos.y;
	movebufferindex ++;
}

void initlevel(void)
{
	charpos.x = startingcharacterx;
	charpos.y = startingcharactery;
	for(int i = 0; i != numofboxes; i ++)
	{
		boxes[i].x = currentstage(6 + (i * 2));
		boxes[i].y = currentstage(7 + (i * 2));
	}
	clearmovebuffer();
	savemovetomovebuffer();
}

void nextlevel()
{
	if(level == MAXLEVEL)
	{
		return;
	}
	level ++;
	initlevel();
}

void prevlevel()
{
	if(level == 0)
	{
		return;
	}
	level --;
	initlevel();
}

void physics(void)
{
	bool playermaymoveleft = 0, playermaymovedown = 0;
	bool playermaymoveup = 0, playermaymoveright = 0;

	/* Meta-game */
	if(restartlevel)
	{
		initlevel();
		restartlevel = 0;
	}
	if(undomove)
	{
		if(movebufferindex == 1)
		{
			undomove = 0;
			return;
		}
		movesmade --;
		movebufferindex --;
		for(int i = 0; i != numofboxes; i ++)
		{
			boxes[i].x = movebuffer[i * 2    ][movebufferindex - 1];
			boxes[i].y = movebuffer[i * 2 + 1][movebufferindex - 1]; 
		}
		charpos.x = movebuffer[MAXBOXES + 1][movebufferindex - 1];
		charpos.y = movebuffer[MAXBOXES    ][movebufferindex - 1];
		undomove = 0;
	}

	/* Check which directions the player may move */
	if(tileat(charpos.x - 1, charpos.y) != WL)
	{
		playermaymoveleft = 1;
	}
	if(tileat(charpos.x, charpos.y + 1) != WL)
	{
		playermaymovedown = 1;
	}
	if(tileat(charpos.x, charpos.y - 1) != WL)
	{
		playermaymoveup = 1;
	}
	if(tileat(charpos.x + 1, charpos.y) != WL)
	{
		playermaymoveright = 1;
	}

	if(isboxat(charpos.x - 1, charpos.y) != -1 &&
	   playermaymoveleft && left)
	{
		if((isboxat(charpos.x - 2, charpos.y) == -1) &&
		   (tileat(charpos.x - 2, charpos.y) != WL))
		{
			boxes[isboxat(charpos.x - 1, charpos.y)].x --;
		}
		else
		{
			playermaymoveleft = 0;
		}
	}
	if(isboxat(charpos.x, charpos.y + 1) != -1 &&
	   playermaymovedown && down)
	{
		if((isboxat(charpos.x, charpos.y + 2) == -1) &&
		   (tileat(charpos.x, charpos.y + 2) != WL))
		{
			boxes[isboxat(charpos.x, charpos.y + 1)].y ++;
		}
		else
		{
			playermaymovedown = 0;
		}
	}
	if(isboxat(charpos.x, charpos.y - 1) != -1 &&
	   playermaymoveup && up)
	{
		if((isboxat(charpos.x, charpos.y - 2) == -1) &&
		   (tileat(charpos.x, charpos.y -2) != WL))
		{
			boxes[isboxat(charpos.x, charpos.y - 1)].y --;
		}
		else
		{
			playermaymoveup = 0;
		}
	}
	if(isboxat(charpos.x + 1, charpos.y) != -1 &&
	   playermaymoveright && right)
	{
		if((isboxat(charpos.x + 2, charpos.y) == -1) &&
		   (tileat(charpos.x + 2, charpos.y) != WL))
		{
			boxes[isboxat(charpos.x + 1, charpos.y)].x ++;
		}
		else
		{
			playermaymoveright = 0;
		}
	}

	/* Moves the player if allowed */
	if(playermaymoveleft && left)
	{
		charpos.x --;
		movemade = 1;
	}
	if(playermaymovedown && down)
	{
		charpos.y ++;
		movemade = 1;
	}
	if(playermaymoveup && up)
	{
		charpos.y -= up;
		movemade = 1;
	}
	if(playermaymoveright && right)
	{
		charpos.x += right;
		movemade = 1;
	}

	/* Save move to buffer if one was made */
	if(movemade)
	{
		movesmade ++;
		savemovetomovebuffer();
	}

	left = 0;
	down = 0;
	up = 0;
	right = 0;
	select = 0;
	movemade = 0;
}

void checkforwin(void)
{
	int boxoncorrectlocation = 0;
	for(int i = 0; i != numofboxes; i++)
	{
		if(tileat(boxes[i].x, boxes[i].y) == GL)
		{
			boxoncorrectlocation ++;
		}
	}
	if(boxoncorrectlocation == numofboxes)
	{
		if(level == MAXLEVEL)
		{
			printf("\n============\n\
				  = You Win! =\n\
				  ============\n\n");
			gamerunning = 0;
			return;
		}
		level ++;
		initlevel();
	}
}
