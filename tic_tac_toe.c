#include <stdio.h>
#include <stdint.h>

#define MAX 9

void input(char *, char);

void display(char *board)
{
	int i;

	for (i = 0; i < MAX; i++) {
		printf (" %c ", board[i]);
		if (((i + 1) % 3) == 0) {
			if (i < 8) {
				printf("\n---|---|---\n");
			}
		} else { 
			 printf("|");
		}
	}
	printf("\n\n");
}

int checkwin(char *board)
{
	int win[8][3] = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8},
			{0, 3, 6}, {1, 4, 7}, {2, 5, 8},
			{0, 4, 8}, {2, 4, 6}};

	for (int i = 0; i < (MAX - 1); i++) {
		if ((board[win[i][0]] == board[win[i][1]]) && (board[win[i][1]] == (board[win[i][2]])))
		       return 1;
	}
	return 0;
}	

void reset(char *board)
{
	for (int i = 0; i < MAX; i++)
		board[i] = i+'1';
	display(board);
}

int check1(char *board, char ch,int p)
{
        if ((board[p-1] == 'X' ) || (board[p-1] == 'O')) {
                (ch == 'X') ? printf ("Occupied, Choose different position player 1\n") : printf ("Occupied, Choose different position player 2\n");
                display(board);
                input(board, ch);
                return 0;
        }
        return 1;
}

void input(char *board, char ch)
{
        int p;

        scanf("%d", &p);

        if (p < 1 || p > 9) {
                printf ("Enter a vail number in b/w 1 to 9\n");
                input(board, ch);
        } else if (check1(board, ch, p) == 1) {
                board[p-1] = ch;
        }
}

int main()
{
        char position[MAX] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
        char *board = position;
        int move = 0;

        display(board);

        while (1) {
                printf ("Chance to player1\n");

                input(board, 'X');
                display(board);
                move++;

                if (checkwin(board)) {
                        printf("\n\nPLAYER 1 WIN\n\nSTART GAME AGAIN\n\n");
                        reset(board);
                        continue;
                }

                if (move == MAX) {
                        printf("\n\nMATCH DRAW\n\nSTART GAME AGAIN\n\n");
                        reset(board);
                        continue;
                }

                printf ("Chance to player 2\n");

                input(board,'O');
                display(board);
                move++;

                if (checkwin(board)) {
                        printf ("\n\nPLAYER  2 WIN\n\nSTART GAME AGAIN\n\n");
                        reset(board);
                        continue;
                }
        }
}

