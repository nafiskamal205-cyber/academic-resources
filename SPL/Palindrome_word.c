// Program to check whether a word is palindrome or not
#include <stdio.h>
int main()
{
    char str[100];
    int i, length = 0, palindrome = 1;
    printf("Enter a word: ");
    scanf("%s", str);

    for(i=0; str[i] != '\0'; i++)
    {
        length++;
    }

    for(i=0; i < length/2; i++)
    {
        if(str[i] != str[length -1 - i])
        {
            palindrome = 0;
            break;
        }
    }
    if(palindrome == 1)
    printf("Palindrome");
    else
    printf("Not Palindrome");

    printf("\n");

    return 0;
}
