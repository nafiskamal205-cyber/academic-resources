// Program to count the number of vowels in an array of characters
#include <stdio.h>
int countVowel(char arr[], int n);

int main()
{
    char arr[100];
    int n, i, count;

    printf("How many character?: ");
    scanf("%d", &n);

    printf("Enter characters: ");
    for(i=0; i<n; i++)
    {
        scanf(" %c", &arr[i]); // Space before %c to consume any whitespace
    }
    count = countVowel(arr, n);

    printf("Count: %d\n", count);

    return 0;
}
int countVowel(char arr[], int n)
{
    int i, count = 0;
    for(i=0; i<n; i++)
    {
        if(arr[i] == 'A' || arr[i] == 'a' ||
           arr[i] == 'E' || arr[i] == 'e' ||
           arr[i] == 'I' || arr[i] == 'i' ||
           arr[i] == 'O' || arr[i] == 'o' ||
           arr[i] == 'U' || arr[i] == 'u' )
         {
            count++;
         }
    }
    return count;
}
