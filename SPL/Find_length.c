// Program to find the length of a word in string
#include <stdio.h>
int main()
{
    char str[100];
    int i, length = 0;

    printf("Enter a word: ");
    scanf("%s", str);

    for(i=0; str[i] != '\0'; i++) // Loop until the null terminator is reached
    {
        length++;
    }
    printf("Length of the word: %d\n", length);
    return 0;
}
