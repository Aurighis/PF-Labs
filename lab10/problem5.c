/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Mon sep 7 2026*/
/*version : 1.0*/

/*Description:
* Put your description here!
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int isBoardComplete(int** board, int width, int height) {
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            if(board[y][x] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int inBounds(int x, int y, int width, int height) {
    if(x >= 0 && x < width && y >= 0 && y < height) {
        return 1;
    }
    return 0;
}

void switchLight(int x, int y, int width, int height, int** board) {
    board[y][x] = !board[y][x];
    if(inBounds(x-1, y, width, height)) {
        board[y][x-1] = !board[y][x-1];
    }
    if(inBounds(x+1, y, width, height)) {
        board[y][x+1] = !board[y][x+1];
    }
    if(inBounds(x, y-1, width, height)) {
        board[y-1][x] = !board[y-1][x];
    }
    if(inBounds(x, y+1, width, height)) {
        board[y+1][x] = !board[y+1][x];
    }
}

int pressBoard(int** board, int width, int height, int startIndex, int switchesLeft) {
    if(switchesLeft == 0) {
        return isBoardComplete(board, width, height);
    }

    for(int index = startIndex; index < width*height; index++) {
        int completeBoard = 0;
        int x = index % width;
        int y = index / width;

        switchLight(x, y, width, height, board);
        if(y == 0 || board[y-1][x]) {
            completeBoard = pressBoard(board, width, height, index+1, switchesLeft-1);
        }
        switchLight(x, y, width, height, board);

        if(completeBoard) {
            return 1;
        }

        if(y > 0 && !board[y-1][x]) {
            break;
        }
    }
    return 0;
}

int computeIteration(int** board, int width, int height, int iteration, int maxPresses) {
    if(iteration > maxPresses) {
        return -1;
    }
    if(pressBoard(board, width, height, 0, iteration)) {
        return iteration;
    }
    return computeIteration(board, width, height, iteration+1, maxPresses);
}

int main(int argc, char* argv[]) {
    int height, width;
    int amountZeros = 0;
    scanf("%d %d\n", &height, &width);

    int** board = malloc(height * sizeof(int*));
    for(int y = 0; y < height; y++) {
        board[y] = malloc(width * sizeof(int));
        for(int x = 0; x < width; x++) {
            board[y][x] = getchar() - '0';
            if(board[y][x] == 0) {
                amountZeros++;
            }
        }
        getchar();
    }

    clock_t start, end;
    double cpu_time_used;
    start = clock();

    int minimumFlips = amountZeros / 5;

    int depth = computeIteration(board, width, height, minimumFlips, width*height);
    if(depth != -1) {
        printf("%d\n", depth);
    } else {
        printf("IMPOSSIBLE\n");
    }

    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("TIME USED: %lf\n", cpu_time_used);

    for(int y = 0; y < height; y++) {
        free(board[y]);
    }
    free(board);
    return 0;
}