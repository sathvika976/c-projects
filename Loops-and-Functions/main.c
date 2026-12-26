
#include <stdio.h>

// Function to print multiplication table
void multiplicationTable(int num)
{
    printf("\nMultiplication Table of %d\n", num);

    for (int i = 1; i <= 10; i++)
    {
        printf("%d x %d = %d\n", num, i, num * i);
    }
}

// Function to print star pattern
void starPattern(int size)
{
    printf("\nStar Pattern:\n");

    if (size <= 0)
    {
        printf("No star pattern for zero or negative size.\n");
        return;
    }

    for (int i = 1; i <= size; i++)
    {
        for (int j = 1; j <= i; j++)
        {
            printf("* ");
        }

        printf("\n");
    }
}

int main()
{
    int number, size;

    printf("Enter a number for multiplication table: ");
    scanf("%d", &number);

    printf("Enter the size of star pattern: ");
    scanf("%d", &size);

    multiplicationTable(number);
    starPattern(size);

    return 0;
}
