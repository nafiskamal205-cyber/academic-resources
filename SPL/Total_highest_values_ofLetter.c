// Program to calculate the total value of letters in a word and find the highest letter
#include <stdio.h>
int main()
{
    char str[100], highest = 'a';
    int i, total = 0;

    printf("Enter a word: ");
    scanf("%s", str);

    for(i=0; str[i] != '\0'; i++)
    {
        if(str[i] >= 'A' &&str[i] <= 'Z')
        str[i] = str[i] + 32;

        total = total + (str[i] -'a' + 1); // Calculate the total value of letters (a=1, b=2, ..., z=26)

        if(str[i] > highest)
        highest = str[i];
    }
    printf("Total value: %d\n", total);
    printf("Highest value: %c\n", highest);

    return 0;
}
