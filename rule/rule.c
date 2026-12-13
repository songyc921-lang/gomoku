#define SIZE 9
#define WIN_COUNT 5

//本函数由李明杰编写
/*
 check_win: decides whether the move just played at (x, y) with `color`
 completes five (or more) stones in a row.
 Return value: 1 = current player wins, 0 = game goes on, -1 = bad input.
 */

/* Counts the consecutive `color` stones starting one step away from (x, y)
  along (dx, dy). The starting point itself is not counted. */
static int count_line(int board[SIZE][SIZE], int x, int y, int color, int dx, int dy)
{
	int count = 0;
	int r = x + dx;
	int c = y + dy;

	while (r >= 0 && r < SIZE && c >= 0 && c < SIZE && board[r][c] == color)
	{
		count++;
		r += dx;
		c += dy;
	}
	return count;
}

/* The stone itself plus both directions of one line. */
static int check_line(int board[SIZE][SIZE], int x, int y, int color, int dx, int dy)
{
	int total = 1 + count_line(board, x, y, color, dx, dy)
	              + count_line(board, x, y, color, -dx, -dy);

	return total >= WIN_COUNT;
}

int check_win(int board[SIZE][SIZE], int x, int y, int color)
{
	if (x < 0 || x >= SIZE || y < 0 || y >= SIZE)
		return -1;
	if (board[x][y] != color)
		return -1;

	if (check_line(board, x, y, color, 0, 1)      /* horizontal      */
	    || check_line(board, x, y, color, 1, 0)   /* vertical        */
	    || check_line(board, x, y, color, 1, 1)   /* main diagonal   */
	    || check_line(board, x, y, color, 1, -1)) /* anti diagonal   */
		return 1;

	return 0;
}
