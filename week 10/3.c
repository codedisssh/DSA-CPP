
#include <stdio.h>

#define BITS 8

int counter[BITS] = {0};

void increment()
{
    int i = 0;

    while (i < BITS && counter[i] == 1)
    {
        counter[i] = 0;
        i++;
    }

    if (i < BITS)
    {
        counter[i] = 1;
    }
    else
    {
        printf("Counter overflow! Reset required.\n");
    }
}

void reset()
{
    int i;

    for (i = 0; i < BITS; i++)
    {
        counter[i] = 0;
    }
}

void display()
{
    int i;

    for (i = BITS - 1; i >= 0; i--)
    {
        printf("%d", counter[i]);
    }

    printf("\n");
}

int main()
{
    int choice;

    while (1)
    {
        printf("\n--- Binary Counter ---\n");
        printf("1. Increment\n");
        printf("2. Reset\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            return 1;
        }

        switch (choice)
        {
            case 1:
                increment();
                printf("Counter: ");
                display();
                break;

            case 2:
                reset();
                printf("Counter after reset: ");
                display();
                break;

            case 3:
                printf("Current counter: ");
                display();
                break;

            case 4:
                printf("Program terminated.\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
