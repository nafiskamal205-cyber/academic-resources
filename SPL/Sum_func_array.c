#include <stdio.h>
int sumArray(int arr[], int n);

int main()
{
    int arr[100], n, i, s;
    printf("How many numbers?: ");
    scanf("%d",&n);

    printf("Enter numbers: ");

    for(i=0; i<n; i++)
    {
        scanf("%d", &arr[i]);
    }
    s = sumArray(arr,n);

    printf("Sum = %d\n", s);

    return 0;

}
int sumArray(int arr[], int n)
{
   int i, sum=0;

   for(i=0; i<n; i++)
   {
    sum += arr[i];
   }
   return sum;

}
