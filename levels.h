#define NA	0	/* Void */
#define FL	1	/* Floor */
#define WL	2	/* Wall */
#define GL	3	/* Goal */

#define stageheaderlength currentstage(0)
#define stagewidth currentstage(1)
#define stageheight currentstage(2)
#define startingcharacterx currentstage(3)
#define startingcharactery currentstage(4)
#define numofboxes currentstage(5)

typedef char stage;

/* = stage format =
 * == Header ==
 * byte0 = headerlength byte1 = stagewidth
 * byte2 = stageheight  byte3 = characterx
 * byte4 = charactery   byte5 = numofboxes
 * bytes6+ Two bytes for every box (x, y)
 *
 * == Body ==
 * One byte per tile, from 0,0 (top-left), filling out the stages by row
*/

stage stage0[227] =
{
	18,	/* Header length */
	19, 11,	/* Width & height of map */
	11,  8,	/* Starting location of player */
	 6,	/* Number of boxes on map */
	 5, 2,	/* Box 0 */
	 7, 3,	/* Box 1 */
	 5, 4,	/* Box 2 */
	 7, 4,	/* Box 3 */
	 2, 7,	/* Box 4 */
	 5, 7,	/* Box 5 */
	NA, NA, NA, NA, WL, WL, WL, WL, WL, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,
	NA, NA, NA, NA, WL, FL, FL, FL, WL, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,
	NA, NA, NA, NA, WL, FL, FL, FL, WL, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,
	NA, NA, WL, WL, WL, FL, FL, FL, WL, WL, NA, NA, NA, NA, NA, NA, NA, NA, NA,
	NA, NA, WL, FL, FL, FL, FL, FL, FL, WL, NA, NA, NA, NA, NA, NA, NA, NA, NA,
	WL, WL, WL, FL, WL, FL, WL, WL, FL, WL, NA, NA, NA, WL, WL, WL, WL, WL, WL,
	WL, FL, FL, FL, WL, FL, WL, WL, FL, WL, WL, WL, WL, WL, FL, FL, GL, GL, WL,
	WL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, GL, GL, WL,
	WL, WL, WL, WL, WL, FL, WL, WL, WL, FL, WL, FL, WL, WL, FL, FL, GL, GL, WL,
	NA, NA, NA, NA, WL, FL, FL, FL, FL, FL, WL, WL, WL, WL, WL, WL, WL, WL, WL,
	NA, NA, NA, NA, WL, WL, WL, WL, WL, WL, WL, NA, NA, NA, NA, NA, NA, NA, NA
};

stage stage1[166] =
{
	26,	/* Header length */
	14, 10,	/* Width & height of map */
	 7,  4,	/* Starting location of player */
	10,	/* Number of boxes on map */
	 7,  2,	/* Box 0 */
	10,  2,	/* Box 1 */
	 6,  3,	/* Box 2 */
	10,  5,	/* Box 3 */
	 9,  6,	/* Box 4 */
	11,  6,	/* Box 5 */
	 4,  7,	/* Box 6 */
	 7,  7,	/* Box 7 */
	 9,  7,	/* Box 8 */
	11,  7,	/* Box 9 */
	WL, WL, WL, WL, WL, WL, WL, WL, WL, WL, WL, WL, NA, NA,
	WL, GL, GL, FL, FL, WL, FL, FL, FL, FL, FL, WL, WL, WL,
	WL, GL, GL, FL, FL, WL, FL, FL, FL, FL, FL, FL, FL, WL,
	WL, GL, GL, FL, FL, WL, FL, WL, WL, WL, WL, FL, FL, WL,
	WL, GL, GL, FL, FL, FL, FL, FL, FL, WL, WL, FL, FL, WL,
	WL, GL, GL, FL, FL, WL, FL, WL, FL, FL, FL, FL, WL, WL,
	WL, WL, WL, WL, WL, WL, FL, WL, WL, FL, FL, FL, FL, WL,
	NA, NA, WL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, WL,
	NA, NA, WL, FL, FL, FL, FL, WL, FL, FL, FL, FL, FL, WL,
	NA, NA, WL, WL, WL, WL, WL, WL, WL, WL, WL, WL, WL, WL
};

stage stage2[198] =
{
	28,	/* Length of header */
	17, 10,	/* Width & height of map */
	14,  1,	/* Starting location of player */
	11,	/* Number of boxes on map */
	10,  2,	/* Box 0  */
	12,  2,	/* Box 1  */
	10,  3,	/* Box 2  */
	13,  3,	/* Box 3  */
	10,  4,	/* Box 4  */
	12,  4,	/* Box 5  */
	10,  5,	/* Box 6  */
	13,  6,	/* Box 7  */
	10,  6,	/* Box 7  */
	 9,  7,	/* Box 8  */
	12,  7,	/* Box 10 */
	NA, NA, NA, NA, NA, NA, NA, NA, WL, WL, WL, WL, WL, WL, WL, WL, NA,
	NA, NA, NA, NA, NA, NA, NA, NA, WL, FL, FL, FL, FL, FL, FL, WL, NA,
	NA, NA, NA, NA, NA, NA, NA, NA, WL, FL, FL, WL, FL, FL, WL, WL, NA,
	NA, NA, NA, NA, NA, NA, NA, NA, WL, FL, FL, FL, FL, FL, WL, NA, NA,
	NA, NA, NA, NA, NA, NA, NA, NA, WL, WL, FL, FL, FL, FL, WL, NA, NA,
	WL, WL, WL, WL, WL, WL, WL, WL, WL, FL, FL, FL, WL, FL, WL, WL, WL,
	WL, GL, GL, GL, GL, FL, FL, WL, WL, FL, FL, FL, FL, FL, FL, FL, WL,
	WL, WL, GL, GL, GL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, WL,
	WL, GL, GL, GL, GL, FL, FL, WL, WL, WL, WL, WL, WL, WL, WL, WL, WL,
	WL, WL, WL, WL, WL, WL, WL, WL, NA, NA, NA, NA, NA, NA, NA, NA, NA
};

stage stage3[312] =
{
	46,	/* Length of header */
	19, 14,	/* Width & height of map */
	10, 11,	/* Starting Location of player */
	20,	/* Number of boxes on map */
	10,  3,
	 8,  3,
	 2,  4,
	 3,  4,
	 4,  4,
	 6,  4,
	 9,  4,
	 3,  5,
	 9,  5,
	 2,  6,
	 3,  6,
	 6,  6,
	 8,  6,
	10,  6,
	 3,  7,
	 6, 10,
	 3, 11,
	 4, 11,
	 6, 11,
	 7, 11,
	NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, WL, WL, WL, WL, WL, WL, WL, WL,
	NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, WL, FL, FL, GL, GL, GL, GL, WL,
	WL, WL, WL, WL, WL, WL, WL, WL, WL, WL, WL, WL, FL, FL, GL, GL, GL, GL, WL,
	WL, FL, FL, FL, FL, WL, FL, FL, FL, FL, FL, FL, FL, FL, GL, GL, GL, GL, WL,
	WL, FL, FL, FL, FL, WL, FL, FL, FL, FL, FL, WL, FL, FL, GL, GL, GL, GL, WL,
	WL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, WL, FL, FL, GL, GL, GL, GL, WL,
	WL, FL, FL, FL, FL, WL, FL, FL, FL, FL, FL, WL, WL, WL, WL, WL, WL, WL, WL,
	WL, FL, FL, FL, FL, WL, FL, FL, FL, FL, FL, WL, NA, NA, NA, NA, NA, NA, NA,
	WL, WL, FL, WL, WL, WL, WL, WL, WL, WL, WL, WL, NA, NA, NA, NA, NA, NA, NA,
	WL, FL, FL, FL, FL, WL, FL, FL, FL, FL, WL, WL, NA, NA, NA, NA, NA, NA, NA,
	WL, FL, FL, FL, FL, FL, FL, FL, FL, FL, WL, WL, NA, NA, NA, NA, NA, NA, NA,
	WL, FL, FL, FL, FL, WL, FL, FL, FL, FL, FL, WL, NA, NA, NA, NA, NA, NA, NA,
	WL, FL, FL, FL, FL, WL, FL, FL, FL, FL, WL, WL, NA, NA, NA, NA, NA, NA, NA,
	WL, WL, WL, WL, WL, WL, WL, WL, WL, WL, WL, NA, NA, NA, NA, NA, NA, NA, NA
};

stage stage4[251] =
{
	30,
	17, 13,
	14,  7,
	12,
	11, 2,
	14, 3,
	10, 5,
	13, 5,
	 9, 6,
	11, 6,
	12, 6,
	 9, 7,
	12, 7,
	11, 8,
	10, 9,
	12, 9,
	NA, NA, NA, NA, NA, NA, NA, NA, WL, WL, WL, WL, WL, NA, NA, NA, NA,
	NA, NA, NA, NA, NA, NA, NA, NA, WL, FL, FL, FL, WL, WL, WL, WL, WL,
	NA, NA, NA, NA, NA, NA, NA, NA, WL, FL, WL, FL, WL, WL, FL, FL, WL,
	NA, NA, NA, NA, NA, NA, NA, NA, WL, FL, FL, FL, FL, FL, FL, FL, WL,
	WL, WL, WL, WL, WL, WL, WL, WL, WL, FL, WL, WL, WL, FL, FL, FL, WL,
	WL, GL, GL, GL, GL, FL, FL, WL, WL, FL, FL, FL, FL, FL, WL, WL, WL,
	WL, GL, GL, GL, GL, FL, FL, FL, FL, FL, FL, FL, FL, FL, WL, WL, NA,
	WL, GL, GL, GL, GL, FL, FL, WL, WL, FL, FL, FL, FL, FL, FL, WL, NA,
	WL, WL, WL, WL, WL, WL, WL, WL, WL, FL, FL, FL, FL, FL, WL, WL, NA,
	NA, NA, NA, NA, NA, NA, NA, NA, WL, FL, FL, FL, FL, FL, FL, WL, NA,
	NA, NA, NA, NA, NA, NA, NA, NA, WL, WL, WL, FL, WL, WL, FL, WL, NA,
	NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, WL, FL, FL, FL, FL, WL, NA,
	NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, WL, WL, WL, WL, WL, WL, NA
};

stage stage5[] =
{
	26,
	12, 11,
	 9,  1,
	10,
	8, 3,
	9, 3,
	9, 4,
	9, 5,
	5, 6,
	8, 6,
	6, 7,
	9, 7,
	5, 8,
	8, 8,
	WL, WL, WL, WL, WL, WL, NA, NA, WL, WL, WL, NA,
	WL, GL, GL, FL, FL, WL, NA, WL, WL, FL, WL, WL,
	WL, GL, GL, FL, FL, WL, WL, WL, FL, FL, FL, WL,
	WL, GL, GL, FL, FL, FL, FL, FL, FL, FL, FL, WL,
	WL, GL, GL, FL, FL, WL, FL, WL, FL, FL, FL, WL,
	WL, GL, GL, WL, WL, WL, FL, WL, FL, FL, FL, WL,
	WL, WL, WL, WL, FL, FL, FL, WL, FL, FL, FL, WL,
	NA, NA, NA, WL, FL, FL, FL, WL, FL, FL, FL, WL,
	NA, NA, NA, WL, FL, FL, FL, FL, FL, FL, FL, WL,
	NA, NA, NA, WL, FL, FL, WL, WL, FL, FL, FL, WL,
	NA, NA, NA, WL, WL, WL, WL, WL, WL, WL, WL, WL
};

stage stage6[] = 
{
	28,
	13, 12,
	 5,  2,
	11,
	 9,  2,
	10,  2,
	 5,  3,
	 3,  4,
	 9,  5,
	 2,  6,
	 2,  7,
	 4,  7,
	 6,  7,
	 2,  9,
	 3,  9,
	 NA, NA, NA, NA, NA, NA, NA, WL, WL, WL, WL, WL, NA,
	 NA, WL, WL, WL, WL, WL, WL, WL, FL, FL, FL, WL, WL,
	 WL, WL, FL, WL, FL, FL, WL, WL, FL, FL, FL, FL, WL,
	 WL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, WL,
	 WL, FL, FL, FL, FL, FL, WL, WL, WL, FL, FL, FL, WL,
	 WL, WL, WL, FL, WL, WL, WL, WL, WL, FL, WL, WL, WL,
	 WL, FL, FL, FL, FL, WL, WL, WL, FL, GL, GL, WL, NA,
	 WL, FL, FL, FL, FL, FL, FL, FL, GL, GL, GL, WL, NA,
	 WL, FL, FL, FL, FL, WL, WL, WL, GL, GL, GL, WL, NA,
	 WL, FL, FL, FL, FL, WL, NA, WL, GL, GL, GL, WL, NA,
	 WL, FL, FL, WL, WL, WL, NA, WL, WL, WL, WL, WL, NA,
	 WL, WL, WL, WL, NA, NA, NA, NA, NA, NA, NA, NA, NA
};

stage stage7[298] =
{
	42,
	16, 16,
	 1,  6,
	18,
	 7,2,
	11,2,
	13,2,
	 4,3,
	 7,3,
	12,3,
	 5,4,
	 7,4,
	 4,5,
	 3,6,
	 5,6,
	 7,6,
	 5,7,
	 8,7,
	 4,8,
	 9,8,
	11,8,
	13,8,
	NA, NA, WL, WL, WL, WL, NA, NA, NA, NA, NA, NA, NA, NA, NA, NA,
	NA, NA, WL, FL, FL, WL, WL, WL, WL, WL, WL, WL, WL, WL, WL, WL,
	NA, NA, WL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, WL,
	NA, NA, WL, FL, FL, WL, FL, FL, FL, WL, FL, FL, FL, FL, FL, WL,
	NA, NA, WL, FL, FL, FL, FL, FL, FL, FL, WL, FL, FL, FL, FL, WL,
	WL, WL, WL, FL, FL, WL, FL, WL, FL, FL, WL, WL, WL, WL, FL, WL,
	WL, FL, WL, FL, FL, FL, FL, FL, FL, FL, WL, WL, FL, FL, FL, WL,
	WL, FL, FL, FL, FL, FL, FL, WL, FL, WL, FL, FL, FL, WL, FL, WL,
	WL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, WL,
	WL, WL, WL, WL, WL, FL, FL, WL, WL, WL, WL, WL, WL, WL, WL, WL,
	NA, NA, WL, FL, FL, FL, FL, FL, FL, WL, NA, NA, NA, NA, NA, NA,
	NA, NA, WL, FL, FL, FL, FL, FL, FL, WL, NA, NA, NA, NA, NA, NA,
	NA, NA, WL, GL, GL, GL, GL, GL, GL, WL, NA, NA, NA, NA, NA, NA,
	NA, NA, WL, GL, GL, GL, GL, GL, GL, WL, NA, NA, NA, NA, NA, NA,
	NA, NA, WL, GL, GL, GL, GL, GL, GL, WL, NA, NA, NA, NA, NA, NA,
	NA, NA, WL, WL, WL, WL, WL, WL, WL, WL, NA, NA, NA, NA, NA, NA
};

stage stage8[] =
{
	34,
	17, 14,
	 1, 10,
	14,
	 7,  7,
	 8,  7,
	 9,  7,
	 8,  8,
	10,  8,
	 6,  9,
	 8,  9,
	 3, 10,
	 6, 10,
	11, 10,
	14, 10,
	 7, 11,
	 8, 11,
	10, 11,
	NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, WL, WL, WL, WL, WL, WL, WL,
	NA, NA, NA, NA, NA, NA, NA, NA, NA, NA, WL, FL, FL, GL, GL, GL, WL,
	NA, NA, NA, NA, NA, NA, WL, WL, WL, WL, WL, FL, FL, GL, GL, GL, WL,
	NA, NA, NA, NA, NA, NA, WL, FL, FL, FL, FL, FL, FL, GL, FL, GL, WL,
	NA, NA, NA, NA, NA, NA, WL, FL, FL, WL, WL, FL, FL, GL, GL, GL, WL,
	NA, NA, NA, NA, NA, NA, WL, WL, FL, WL, WL, FL, FL, GL, GL, GL, WL,
	NA, NA, NA, NA, NA, WL, WL, WL, FL, WL, WL, WL, WL, WL, WL, WL, WL,
	NA, NA, NA, NA, NA, WL, FL, FL, FL, FL, FL, WL, WL, NA, NA, NA, NA,
	NA, WL, WL, WL, WL, WL, FL, FL, FL, FL, FL, FL, WL, WL, WL, WL, WL,
	WL, WL, FL, FL, FL, WL, FL, FL, FL, FL, FL, FL, WL, FL, FL, FL, WL,
	WL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, FL, WL,
	WL, WL, WL, WL, WL, WL, FL, FL, FL, FL, FL, FL, WL, WL, WL, WL, WL,
	NA, NA, NA, NA, NA, WL, FL, FL, FL, FL, FL, FL, WL, NA, NA, NA, NA,
	NA, NA, NA, NA, NA, WL, WL, WL, WL, WL, WL, WL, WL, NA, NA, NA, NA
};

stage currentstage(int position)
{
	switch(level)
	{
		case 0:
			return(stage0[position]);
		case 1:
			return(stage1[position]);
		case 2:
			return(stage2[position]);
		case 3:
			return(stage3[position]);
		case 4:
			return(stage4[position]);
		case 5:
			return(stage5[position]);
		case 6:
			return(stage6[position]);
		case 7:
			return(stage7[position]);
		case 8:
			return(stage8[position]);
		default:
			return(-1);
	}
}

stage tileat(int x, int y)
{
	if(x < 0 || y < 0 || x >= stagewidth || y > stageheight)
	{
		return(-1);
	}

	return(currentstage(x + (y * stagewidth) + stageheaderlength));
}

