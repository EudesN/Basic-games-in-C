#include <stdio.h>

void printBoard(char board[3][3]);
int winVerification(char board[3][3]);

int main(){
    char board[3][3];
    int player = 1, win = 0, moves = 0;
    int row, column;

    // board initializing
    for(int i = 0; i < 3;i++){
        for(int j = 0; j < 3;j++){
            board[i][j] = ' ';
        }
    }

    do{
        printBoard(board);
        
        do{
            printf("Player %d:\nEnter the row and column you wish to play: ", player);
            scanf("%d %d", &row, &column);
        } while(row < 0 || row > 2 || column < 0 || column > 2 || board[row][column] != ' ');

        if(player == 1){
            board[row][column] = 'O';
            player++;
        } else{
            board[row][column] = 'X';
            player = 1;
        }
        moves++;

        win = winVerification(board);

            if(win == 1){
        printBoard(board);
    }

    } while (win == 0 && moves < 9);
    return 0;
}

void printBoard(char board[3][3]){
    printf("\n\n\t 0    1     2   \n\n");
    for(int i = 0; i < 3;i++){
        for(int j = 0; j < 3;j++){
            if(j == 0){
                printf("\t");
            }
            printf(" %c ", board[i][j]);
            if(j < 2){
                printf(" | ");
            }
            if(j == 2){
                printf("  %d", i);
            }
        }
        if(i < 2){
            printf("\n\t---------------");  
        }
        printf("\n");
    }
    printf("\n\n");
}

int winVerification(char board[3][3]){
    int win = 0;

    // verificação para linhas
    if(board[0][0] == 'O' && board[0][1] == 'O' && board[0][2] == 'O' || 
    board[1][0] == 'O' && board[1][1] == 'O' && board[1][2] == 'O' ||
    board[2][0] == 'O' && board[2][1] == 'O' && board[2][2] == 'O'){
        printf("\n Player 1 wins! Congratulations!\n");
        win = 1;
    }

        if(board[0][0] == 'X' && board[0][1] == 'X' && board[0][2] == 'X' || 
    board[1][0] == 'X' && board[1][1] == 'X' && board[1][2] == 'X' ||
    board[2][0] == 'X' && board[2][1] == 'X' && board[2][2] == 'X'){
        printf("\n Player 2 wins! Congratulations!\n");
        win = 1;
    }

    //verficação para colunas
    if(board[0][0] == 'O' && board[1][0] == 'O' && board[2][0] == 'O' || 
    board[0][1] == 'O' && board[1][1] == 'O' && board[2][1] == 'O' ||
    board[0][2] == 'O' && board[1][2] == 'O' && board[2][2] == 'O' ){
        printf("\n Player 1 wins! Congratulations!\n");
        win = 1;
    }

    if(board[0][0] == 'X' && board[1][0] == 'X' && board[2][0] == 'X' || 
    board[0][1] == 'X' && board[1][1] == 'X' && board[0][1] == 'X' ||
    board[0][2] == 'X' && board[1][2] == 'X' && board[2][2] == 'X' ){
        printf("\n Player 2 wins! Congratulations!\n");
        win = 1;
    }

    //verificação na diagonal principal
    if(board[0][0] == 'O' && board[1][1] == 'O' && board[2][2] == 'O'){
        printf("\n Player 1 wins! Congratulations!\n");
        win = 1;
    }
    if(board[0][0] == 'X' && board[1][1] == 'X' && board[2][2] == 'X'){
        printf("\n Player 2 wins! Congratulations!\n");
        win = 1;
    }

    // veficação na diagonal secundaria
    if(board[0][2] == 'O' && board[1][1] == 'O' && board[2][0] == 'O'){
        printf("\n Player 1 wins! Congratulations!\n");
        win = 1;
    }

    if(board[0][2] == 'X' && board[1][1] == 'X' && board[2][0] == 'X'){
        printf("\n Player 2 wins! Congratulations!\n");
        win = 1;
    }

    return win;
}