#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct{
    int isBomb;
    int isOpen;
    int neighbors;
} Cell;

Cell game[10][10];
int tam = 10;

void gameInitialization();
void sortBombs(int n);
void countBombs();
int neighborsBombs(int row, int column);
int isValidCoordinate(int row, int column);
void printGame();
void openCell(int row, int column);
int win();

void play(){
    int row, column;
    do{
        printGame();
        do{
            printf("Enter the row and column: ");
            scanf("%d%d", &row, &column);
            if(isValidCoordinate(row, column) == 0){
                printf("\nInvalid coordinate!");
            }
        } while(isValidCoordinate(row, column) == 0 || game[row][column].isOpen == 1);
        
        openCell(row, column);
    } while (win() != 0 && game[row][column].isBomb == 0);

    if(game[row][column].isBomb == 1){
        printf("\n\t You lost the game\n");
    } else{
        printf("\n\t Congratulations! You win!");
    }
}

int main(){
    int op;
    do{
        gameInitialization();
        sortBombs(10);
        countBombs();
        printf("\n\t\t\t     MINESWEEPER\n");
        play();

        printf("Enter 1 to play again: ");
        scanf("%d", &op);
    } while(op == 1);
    

    return 0;
}

void gameInitialization(){
    for(int i = 0;i < tam; i++){
        for(int j = 0; j < tam; j++){
            game[i][j].isBomb = 0;
            game[i][j].isOpen = 0;
            game[i][j].neighbors = 0;
        }
    }
}

void sortBombs(int n){
    int row, column;
    srand(time(NULL));
    for(int i = 0; i < n; i++){
        row = rand() % tam;
        column = rand() % tam;
        if(game[row][column].isBomb == 0){
            game[row][column].isBomb = 1;
        } else{
            i--;
        }
    }
}

// function that counts how many neighboring bombs exists
void countBombs(){
    for(int i = 0;i < tam; i++){
        for(int j = 0; j < tam; j++){
            game[i][j].neighbors = neighborsBombs(i, j);
        }
    }
}

// Function that returns the number of neighboring bombs given a coordinate
int neighborsBombs(int row, int column){
    int amount = 0;
    if(isValidCoordinate(row - 1, column) && game[row - 1][column].isBomb){
        amount++;
    }
    if(isValidCoordinate(row + 1, column) && game[row + 1][column].isBomb){
        amount++;
    }
    if(isValidCoordinate(row , column - 1) && game[row][column - 1].isBomb){
        amount++;
    }
    if(isValidCoordinate(row, column + 1) && game[row][column + 1].isBomb){
        amount++;
    }
    return amount;
}

// function that checks whether a coordinate pair is valid
int isValidCoordinate(int row, int column){
    if(row >= 0 && row < tam && column >= 0 && column < tam){
        return 1;
    } else{
        return 0;
    }
}

void printGame(){
    printf("\n\n\t  ");
    for(int i = 0; i <  tam; i++){
        printf("  %d ", i);
    }
    printf("\n\t  -----------------------------------------\n");
    for(int i = 0;i < tam; i++){
        printf("\t%d |", i);
        for(int j = 0; j < tam; j++){
            if(game[i][j].isOpen){
                if(game[i][j].isBomb){
                    printf(" * ");
                } else{
                    printf(" %d ", game[i][j].neighbors);
                }
            } else{
                printf("   ");
            }
            printf("|");
        }
        printf("\n\t  -----------------------------------------\n");
    }
}

void openCell(int row, int column){
    if(isValidCoordinate(row, column) == 1 && game[row][column].isOpen == 0){
        game[row][column].isOpen = 1;
        if(game[row][column].neighbors == 0){
            openCell(row - 1, column);
            openCell(row + 1, column);
            openCell(row, column - 1);
            openCell(row, column + 1);
        }
    }
}

int win(){
    int amount = 0;
    for(int i = 0;i < tam; i++){
        for(int j = 0; j < tam; j++){
            if(game[i][j].isOpen == 0 && game[i][j].isBomb == 0){
                amount++;
            }
        }
    }
    return amount;
}