// Program to reverse a word in string
#include <stdio.h>
int main()
{
    char str[100];
    int i, length = 0;
     printf("Enter a word: ");
     scanf("%s", str);

     for(i=0; str[i] != '\0'; i++)
     {
        length++;
     }

     printf("Reverse word: \n");
     for(i = length -1; i >=0; i--)
     {
        printf("%c", str[i]);
     }
     return 0;
}
