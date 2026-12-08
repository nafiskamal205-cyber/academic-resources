#include <stdio.h>
int main()
{
    int i,j, numberOfRows, numberOfCols;
    int A[10][10], B[10][10], C[10][10], D[10][10];

    printf("Enter number of rows and cols: ");
    scanf("%d %d", &numberOfRows, &numberOfCols);

    printf("Enter elements for A matrix.\n");
    for(i=0; i<numberOfRows; i++)
    {
        for(j=0; j<numberOfCols; j++)
        {
        printf("Enter A[%d][%d]:",i,j);
        scanf("%d", &A[i][j]);
        }
        printf("\n");
    }

    printf("Enter elements for B matrix.\n");
    for(i=0; i<numberOfRows; i++)
    {
        for(j=0; j<numberOfCols; j++)
        {
        printf("Enter B[%d][%d]:",i,j);
        scanf("%d", &B[i][j]);
        }
        printf("\n");
    }

    for(i=0; i<numberOfRows; i++)
    {

        for(j=0; j<numberOfCols; j++)
        {
            C[i][j] = A[i][j] + B[i][j];
            D[i][j] = A[i][j] - B[i][j];
        }
        printf("\n");
    }

    printf("Enter elements for A matrix.\n");
    for(i=0; i<numberOfRows; i++)
    {
        for(j=0; j<numberOfCols; j++)
        {
        printf("Enter A[%d][%d]:",i,j);
        scanf("%d", &A[i][j]);
        }
        printf("\n");
    }

    printf("Enter elements for B matrix.\n");
    for(i=0; i<numberOfRows; i++)
    {
        for(j=0; j<numberOfCols; j++)
        {
        printf("Enter B[%d][%d]:",i,j);
        scanf("%d", &B[i][j]);
        }
        printf("\n");
    }

     printf("A = ");
    for(i=0; i<numberOfRows; i++)
    {
        printf("\t");
        for(j=0; j<numberOfCols; j++)
        {
            printf("%d ", A[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    printf("B = ");
    for(i=0; i<numberOfRows; i++)
    {
        printf("\t");
        for(j=0; j<numberOfCols; j++)
        {
            printf("%d ", B[i][j]);
        }
        printf("\n");
    }

    printf("\nA + B = ");
    for(i=0; i<numberOfRows; i++)
    {
        printf("\t");
        for(j=0; j<numberOfCols; j++)
        {
            printf("%d ", C[i][j]);
        }
        printf("\n");
        printf("\t");
    }

    printf("\nA - B = ");
    for(i=0; i<numberOfRows; i++)
    {
        printf("\t");
        for(j=0; j<numberOfCols; j++)
        {
            printf("%d ", D[i][j]);
        }
        printf("\n");
        printf("\t");
    }

    return 0;
}
