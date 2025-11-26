#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3
#define PLAYER1 'X'
#define PLAYER2 'O'
#define EMPTY ' '

char board[SIZE][SIZE];
int currentPlayer;

void init_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void print_board() {
    printf("\nCurrent board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printf("---+---+---\n");
    }
}

void make_move() {
    int row, col;

    while (1) {
        printf("\n Player %d (%c), enter your move (row and column: 1-3): ", currentPlayer, (currentPlayer == 1) ? PLAYER1 : PLAYER2);
        scanf("%d %d", &row, &col);

        if (row < 1 || row > 3 || col < 1 || col > 3) {
            printf("\n Invalid move. Please enter numbers between 1 and 3.\n");
        } else if (board[row-1][col-1] != EMPTY) {
            printf("\n Invalid move. Square is already occupied.\n");
        } else {
            board[row-1][col-1] = (currentPlayer == 1) ? PLAYER1 : PLAYER2;
            break;
        }
    }
}

int check_win() {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) ||
            (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY)) {
            return 1;
        }
    }
    // Check diagonals
    if ((board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY) ||
        (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY)) {
        return 1;
    }
    return 0;
}

int is_board_full() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY)
                return 0; // There are still empty spots
    return 1; // No empty spots
}

void play_with_computer() {
    init_board();
    printf("\nWelcome to Tic-Tac-Toe! You are 'X' and the computer is 'O'.\n");

    while (1) {
        print_board();
        make_move(); // Human player

        if (check_win()) {
            print_board();
            printf("\nPlayer 1 (X) wins!\n");
            break;
        }
        if (is_board_full()) {
            print_board();
            printf("\nIt's a draw!\n");
            break;
        }

        // Computer move
        currentPlayer = 2;
        while (1) {
            int row = rand() % SIZE;
            int col = rand() % SIZE;
            if (board[row][col] == EMPTY) {
                board[row][col] = PLAYER2;
                printf("\nComputer (O) chose: %d %d\n", row + 1, col + 1);
                break;
            }
        }

        if (check_win()) {
            print_board();
            printf("\n Computer (O) wins!\n");
            break;
        }
        if (is_board_full()) {
            print_board();
            printf("\n It's a draw!\n");
            break;
        }

        currentPlayer = 1; // Switch back to human player
    }
}

void play_with_friend() {
    init_board();
    printf("\nWelcome to Tic-Tac-Toe! Player 1 is 'X' and Player 2 is 'O'.\n");

    while (1) {
        print_board();
        make_move(); // Current player's move

        if (check_win()) {
            print_board();
            printf("\n Player %d wins!\n", currentPlayer);
            break;
        }
        if (is_board_full()) {
            print_board();
            printf("\n It's a draw!\n");
            break;
        }

        currentPlayer = (currentPlayer == 1) ? 2 : 1; // Switch players
    }
}

int main() {
    srand(time(0));
    int choice;
    while(1)
    {
    printf("\n 1.Play with Computer ");
    printf("\n 2.play with Friend");
    printf("\n 3.Exit.............\n");
    printf("\n Enter choice : ");
    scanf("%d",&choice);
    switch(choice)
    {
        case 1:
            choice==1;
            currentPlayer = 1; // Start with player 1
            play_with_computer();
            break;
        case 2:
            choice==2;
            currentPlayer = 1; // Start with player 1
            play_with_friend();
            break;
        case 3:
            exit(0);
        default:
            printf("\n Invalid choice. Exiting.\n");
    }

    }
    return 0;
}
