// Program to match two words in string ignoring case
#include <stdio.h>
int main()
{
    char str1[100], str2[100];
    int i, same = 1;

    printf("Enter first word: ");
    scanf("%s", str1);
    printf("Enetr second word: ");
    scanf("%s", str2);

    for(i=0; str1[i] != '\0' || str2[i] != '\0'; i++) // Loop until the null terminator is reached for either string
    {
        if(str1[i] >= 'A' && str1[i] <= 'Z') // Check if the character is uppercase
        str1[i] = str1[i] + 32;

        if(str2[i] >= 'A' && str2[i] <= 'Z')
        str2[i] = str2[i] + 32;

        if(str1[i] != str2[i])
        {
            same = 0;
            break;
        }
    }
    if(same == 1)
    printf("Same");
    else
    printf("Different");

    printf("\n");

    return 0;
}
