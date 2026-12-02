#include <stdio.h>
#include <time.h>

#define N 9

void printGrid(int grid[N][N])
{
    for(int r = 0; r < N; r++)
    {
        if(r > 0 && r % 3 == 0)
            printf("------+-------+------\n");

        for(int c = 0; c < N; c++)
        {
            if(c > 0 && c % 3 == 0)
                printf("| ");
            printf("%d ", grid[r][c]);
        }
        printf("\n");
    }
}

int isSafe(int grid[N][N], int row, int col, int num)
{
    for(int x = 0; x < N; x++)
    {
        if(grid[row][x] == num || grid[x][col] == num)
            return 0;
    }

    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(grid[startRow + i][startCol + j] == num)
                return 0;
        }
    }

    return 1;
}

int isInitialGridValid(int grid[N][N])
{
    for(int r = 0; r < N; r++)
    {
        for(int c = 0; c < N; c++)
        {
            if(grid[r][c] != 0)
            {
                int val = grid[r][c];
                grid[r][c] = 0;
                int safe = isSafe(grid, r, c, val);
                grid[r][c] = val;
                if(!safe)
                    return 0;
            }
        }
    }
    return 1;
}

int findEmptyCell(int grid[N][N], int *row, int *col)
{
    for(*row = 0; *row < N; (*row)++)
    {
        for(*col = 0; *col < N; (*col)++)
        {
            if(grid[*row][*col] == 0)
                return 1;
        }
    }
    return 0;
}

int solveSudoku(int grid[N][N])
{
    int row, col;

    if(!findEmptyCell(grid, &row, &col))
        return 1;

    for(int num = 1; num <= 9; num++)
    {
        if(isSafe(grid, row, col, num))
        {
            grid[row][col] = num;

            if(solveSudoku(grid))
                return 1;

            grid[row][col] = 0;
        }
    }

    return 0;
}

int main()
{
    int grid[N][N];

    printf("Enter the 9x9 Sudoku grid (use 0 for empty cells):\n");
    for(int r = 0; r < N; r++)
    {
        for(int c = 0; c < N; c++)
        {
            if(scanf("%d", &grid[r][c]) != 1 || grid[r][c] < 0 || grid[r][c] > 9)
            {
                printf("All grid entries must be integers between 0 and 9.\n");
                return 1;
            }
        }
    }

    if(!isInitialGridValid(grid))
    {
        printf("Invalid initial Sudoku grid: duplicate numbers in a row, column, or 3x3 box.\n");
        return 1;
    }

    printf("\nInitial Sudoku Grid:\n");
    printGrid(grid);

    clock_t start = clock();
    int solved = solveSudoku(grid);
    clock_t end = clock();

    double timeMs = ((double)(end - start) / CLOCKS_PER_SEC) * 1000;

    printf("\n--- Completed Sudoku Grid (Backtracking) ---\n");
    if(solved)
        printGrid(grid);
    else
        printf("No solution exists for the given Sudoku puzzle.\n");

    printf("\nExecution Time  : %.4f ms\n", timeMs);
    printf("Time Complexity : O(9^E) where E = number of empty cells\n");
    printf("Space Complexity: O(E)\n");

    return 0;
}
