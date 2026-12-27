// Program to toggle the case of each character in a string
#include <stdio.h>
int main()
{
    char str[100];
    int i;

    printf("Enter a word: ");
    scanf("%s", str);

    for(i=0; str[i] != '\0'; i++)
    {
        if(str[i] >= 'A' && str[i] <= 'Z')
        str[i] = str[i] + 32;

        else if(str[i] >= 'a' && str[i] <= 'z')
        str[i] = str[i] - 32;
    }

    printf("After changing case: %s\n", str);

    return 0;
}

