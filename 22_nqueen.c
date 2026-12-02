#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int solutionCount = 0;

int isSafe(int **board, int row, int col, int n)
{
    for(int j = 0; j < col; j++)
    {
        if(board[row][j])
            return 0;
    }

    for(int i = row, j = col; i >= 0 && j >= 0; i--, j--)
    {
        if(board[i][j])
            return 0;
    }

    for(int i = row, j = col; i < n && j >= 0; i++, j--)
    {
        if(board[i][j])
            return 0;
    }

    return 1;
}

void solveNQueens(int **board, int col, int n)
{
    if(col >= n)
    {
        solutionCount++;
        return;
    }

    for(int i = 0; i < n; i++)
    {
        if(isSafe(board, i, col, n))
        {
            board[i][col] = 1;
            solveNQueens(board, col + 1, n);
            board[i][col] = 0;
        }
    }
}

int main()
{
    int n;

    printf("Enter number of Queens (N): ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("N must be a positive integer.\n");
        return 1;
    }

    int **board = malloc(n * sizeof(int *));
    for(int i = 0; i < n; i++)
    {
        board[i] = malloc(n * sizeof(int));
        for(int j = 0; j < n; j++)
            board[i][j] = 0;
    }

    solutionCount = 0;

    clock_t start = clock();
    solveNQueens(board, 0, n);
    clock_t end = clock();

    double time = ((double)(end - start) / CLOCKS_PER_SEC) * 1000;

    printf("\n==================================================");
    printf("\nTotal Solutions Found for N = %d: %d", n, solutionCount);
    printf("\nExecution Time: %.4f ms", time);
    printf("\nTime Complexity: O(N!)");
    printf("\nSpace Complexity: O(N^2)");
    printf("\n==================================================\n");

    for(int i = 0; i < n; i++)
        free(board[i]);
    free(board);

    return 0;
}
