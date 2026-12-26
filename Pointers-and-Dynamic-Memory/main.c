
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int *numbers;
    int size = 0;
    int capacity = 2;
    int choice;
    int value;

    // Allocate initial memory using malloc()
    numbers = (int *)malloc(capacity * sizeof(int));

    if (numbers == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    while (1)
    {
        printf("\n===== Dynamic Number List =====\n");
        printf("1. Add a number\n");
        printf("2. Display numbers\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            break;
        }

        if (choice == 1)
        {
            printf("Enter a number: ");

            if (scanf("%d", &value) != 1)
            {
                printf("Invalid number!\n");
                break;
            }

            // Increase memory when the list is full
            if (size == capacity)
            {
                capacity *= 2;

                int *temp = (int *)realloc(
                    numbers, capacity * sizeof(int));

                if (temp == NULL)
                {
                    printf("Memory reallocation failed!\n");
                    break;
                }

                numbers = temp;

                printf("Memory increased successfully!\n");
            }

            numbers[size] = value;
            size++;

            printf("Number added successfully!\n");
        }
        else if (choice == 2)
        {
            if (size == 0)
            {
                printf("The list is empty!\n");
            }
            else
            {
                printf("\nNumbers in the list:\n");

                for (int i = 0; i < size; i++)
                {
                    printf("%d ", numbers[i]);
                }

                printf("\n");
            }
        }
        else if (choice == 0)
        {
            break;
        }
        else
        {
            printf("Invalid choice! Try again.\n");
        }
    }

    // Release allocated memory
    free(numbers);
    numbers = NULL;

    printf("\nMemory freed successfully!\n");
    printf("Program ended.\n");

    return 0;
}
