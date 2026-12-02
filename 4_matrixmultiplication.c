#include<stdio.h>

int main(){


    int n;

    printf("Enter order of matrix");
    scanf("%d",&n);

    int A[n][n],B[n][n],C[n][n];


    for(int i = 0;i<n;i++){

        for(int j = 0;j<n;j++){

            printf("Enter element [%d][%d] of matrix 1\n",i,j);
            scanf("%d",&A[i][j]);
        }
    }

    for(int i = 0;i<n;i++){

        for(int j = 0;j<n;j++){

            printf("Enter element [%d][%d] of matrix 2\n",i,j);
            scanf("%d",&B[i][j]);
        }
    }


    for(int i = 0;i<n;i++){

        for(int j = 0;j<n;j++){

            C[i][j] = 0;

            for(int k = 0;k<n;k++){
                

                C[i][j]= C[i][j] +  A[i][k]*B[k][j];
            }
        }
    }

    printf("Resultant Matrix\n");

    for(int i = 0;i<n;i++){

        for(int j = 0;j<n;j++){

            printf("%d ",C[i][j]);
        }

        printf("\n");
    }
    return 0;

} 