#include <stdio.h>

int main()
{
    int x = 15;
    int y = 5;
    int sum;
    
     // Calculate the sum of two numbers
    sum = x + y;

    if (sum > 10)
    {
        printf("Sum is greater\n");
    }
    else
    {
        printf("Sum is smaller\n");
    }

    return 0;
}