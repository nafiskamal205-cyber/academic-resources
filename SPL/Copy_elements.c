#include <stdio.h>
int main()
{
    int i, arr1[50], arr2[50],n;
    printf("How many numbers: ");
    scanf("%d",&n);

    for(i=0; i<n; i++)
    {
        scanf("%d",&arr1[i]);
    }

    for(i=1; i<n; i++)
    {
        arr2[i] = arr1[i];
    }

    printf("Array1: ");
    for(i=0; i<n; i++)
    {
        printf("%d ",arr1[i]);
    }

    printf("\nArray2: ");
    for(i=0; i<n; i++)
    {
        printf("%d ",arr2[i]);
    }
    return 0;

}
