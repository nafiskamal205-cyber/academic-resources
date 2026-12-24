// Program to sort ages of people in ascending order using bubble sort algorithm
#include <stdio.h>
int main()
{
    int n, i, j, temp;

    printf("Enter number of people: ");
    scanf("%d", &n);

    int age[n];

    printf("Enter ages: ");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &age[i]);
    }

    for(i = 0; i < n - 1; i++)
    {
        for(j = 0; j < n - 1 - i; j++)
        {
            if(age[j] > age[j + 1])
            {
                temp = age[j];
                age[j] = age[j + 1];
                age[j + 1] = temp;
            }
        }
    }

    printf("Ages in ascending order: ");
    for(i = 0; i < n; i++)
    {
        printf("%d ", age[i]);
    }
    printf("\n");

    return 0;
}
