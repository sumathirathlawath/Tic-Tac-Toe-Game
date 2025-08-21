#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void displayBoard(char board[3][3]);
int checkWin(char board[3][3], char player);
int checkDraw(char board[3][3]);
void clearScreen();

int main() {
    char board[3][3];
    char currentPlayer = 'X';
    int row, col, move, gameStatus;

    // Main game loop
    while (1) {
        // Initialize the board
        int k = 1;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                board[i][j] = (char)('0' + k);
                k++;
            }
        }

        gameStatus = 0; // 0 for ongoing, 1 for win, 2 for draw
        
        while (gameStatus == 0) {
            clearScreen();
            displayBoard(board);
            printf("\nPlayer %c's turn. Enter your move (1-9): ", currentPlayer);
            
            // Validate user input
            int validMove = 0;
            while (!validMove) {
                if (scanf("%d", &move) != 1 || move < 1 || move > 9) {
                    printf("Invalid input. Please enter a number between 1 and 9: ");
                    while (getchar() != '\n'); // Clear input buffer
                } else {
                    row = (move - 1) / 3;
                    col = (move - 1) % 3;
                    if (board[row][col] == 'X' || board[row][col] == 'O') {
                        printf("That cell is already taken. Please choose another: ");
                    } else {
                        validMove = 1;
                    }
                }
            }

            // Make the move
            board[row][col] = currentPlayer;

            // Check for a win
            if (checkWin(board, currentPlayer)) {
                clearScreen();
                displayBoard(board);
                printf("\n--- Congratulations, Player %c wins! ---\n", currentPlayer);
                gameStatus = 1;
            } else if (checkDraw(board)) { // Check for a draw
                clearScreen();
                displayBoard(board);
                printf("\n--- The game is a draw! ---\n");
                gameStatus = 2;
            }

            // Switch players
            if (gameStatus == 0) {
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        // Ask to play again
        char playAgain;
        printf("\nDo you want to play again? (y/n): ");
        scanf(" %c", &playAgain);
        if (tolower(playAgain) != 'y') {
            printf("Thanks for playing!\n");
            break;
        }
    }

    return 0;
}

// Function to clear the screen (platform-specific)
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Function to display the Tic-Tac-Toe board
void displayBoard(char board[3][3]) {
    printf("\n\t  Tic-Tac-Toe\n\n");
    printf("\tPlayer X vs Player O\n\n");
    
    for (int i = 0; i < 3; i++) {
        printf("\t   |   |   \n");
        printf("\t %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);
        if (i < 2) {
            printf("\t___|___|___\n");
        }
    }
    printf("\t   |   |   \n\n");
}

// Function to check for a winning condition
int checkWin(char board[3][3], char player) {
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return 1; // Win
        }
    }
    // Check diagonals
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return 1; // Win
    }
    return 0; // No win
}

// Function to check for a draw
int checkDraw(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O') {
                return 0; // Game is not a draw yet
            }
        }
    }
    return 1; // It's a draw
}
