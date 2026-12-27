// Program to find missing letters in a word
#include <stdio.h>
int main()
{
    char str[100];
    int i, seen[26] = {0};

    printf("Enter a word: ");
    scanf("%s", str);

    for(i=0; str[i] != '\0'; i++)
    {
        if(str[i] >= 'A' && str[i] <= 'Z')
        str[i] = str[i] + 32;
        seen[str[i] - 'a'] = 1;
    }
    int missing = 0;

    for(i=0; i < 26; i++)
    {
        if(seen[i] == 0)
        missing++;
    }
    if(missing == 0)
    printf("Pangram\n");

    else
    {
        printf("Missing: ");

        for(i=0; i < 26; i++)
        {
            if(seen[i] == 0)
            printf("%c", 'a' + i);
        }
        printf("\n");
    }
    return 0;
}
