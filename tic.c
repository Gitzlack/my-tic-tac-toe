#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

char board[3][3];
char currentPlayer = 'X';

void initializeBoard() {
    int num = 1;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = '0' + num;
            num++;
        }
    }
}

void displayBoard() {
    printf("\n");
    printf(" %c | %c | %c \n", board[0][0], board[0][1], board[0][2]);
    printf("---|---|---\n");
    printf(" %c | %c | %c \n", board[1][0], board[1][1], board[1][2]);
    printf("---|---|---\n");
    printf(" %c | %c | %c \n", board[2][0], board[2][1], board[2][2]);
    printf("\n");
}

int checkWin() {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return 1;
    }
    
    // Check columns
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return 1;
    }
    
    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return 1;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return 1;
    
    return 0;
}

int checkDraw() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return 0;
        }
    }
    return 1;
}

void makeMove() {
    int choice;
    int row, col;
    
    printf("Player %c, enter your move (1-9): ", currentPlayer);
    scanf("%d", &choice);
    
    if (choice < 1 || choice > 9) {
        printf("Invalid input! Choose between 1-9.\n");
        return;
    }
    
    row = (choice - 1) / 3;
    col = (choice - 1) % 3;
    
    if (board[row][col] == 'X' || board[row][col] == 'O') {
        printf("That spot is already taken!\n");
        return;
    }
    
    board[row][col] = currentPlayer;
    
    if (currentPlayer == 'X')
        currentPlayer = 'O';
    else
        currentPlayer = 'X';
}

int main() {
    system("color 0A");
    
    printf("================================\n");
    printf("   TIC TAC TOE GAME\n");
    printf("================================\n");
    printf("\nPlayer 1: X  |  Player 2: O\n");
    printf("\nPress ENTER to start...");
    getchar();
    
    initializeBoard();
    
    while (1) {
        system("cls");
        displayBoard();
        makeMove();
        
        if (checkWin()) {
            system("cls");
            displayBoard();
            if (currentPlayer == 'X')
                printf("Player O WINS!\n");
            else
                printf("Player X WINS!\n");
            break;
        }
        
        if (checkDraw()) {
            system("cls");
            displayBoard();
            printf("It's a DRAW!\n");
            break;
        }
    }
    
    printf("\nThanks for playing!\n");
    getch();
    return 0;
}