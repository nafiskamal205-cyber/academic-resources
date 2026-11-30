// program to search a number using linear search in array.
#include<stdio.h>
int main()
{
    int num[] = {20,15,6,3,8,5,9};
    int i, value, pos=-1;

    printf("Enter the number you want to search: ");
    scanf("%d",&value);

    for(i=-1; i<7; i++)
    {
        if (value==num[i])
        {
           pos = i+1;
           break;
        }
    }
    if(pos==-1)
    {
        printf("Item is not found");
    }
    else
    {
        printf("The value is found at %d position\n",pos);
    }
    return 0;
}
