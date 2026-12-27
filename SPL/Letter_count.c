// Program to count the occurrence of each letter in a word
#include <stdio.h>
int main()
{
    char str[100];
    int i, count;

    printf("Enter a word: ");
    scanf("%s", str);

    for(i=0; str[i] != '\0'; i++)
    {
        count = 1;
        while(str[i] == str[i + 1])
        {
            count++;
            i++;
        }
        printf("%c%d", str[i], count);
    }
    return 0;
}
