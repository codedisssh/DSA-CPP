#include <stdio.h>
#include <string.h>

int fib[100];

long long value(char s[])
{
    int len = strlen(s), i;
    long long num = 0;

    for(i = 0; i < len; i++)
        if(s[i] == '1')
            num += fib[len - i + 1];

    return num;
}

void display(long long num)
{
    int i = 2, j;

    fib[2] = 1;
    fib[3] = 2;

    while(i < 90)
    {
        i++;
        fib[i] = fib[i-1] + fib[i-2];

        if(fib[i] > num && num > 0)
            break;
    }

    if(num == 0)
    {
        printf("0");
        return;
    }

    for(j = i - 1; j >= 2; j--)
    {
        if(fib[j] <= num)
        {
            printf("1");
            num -= fib[j];
        }
        else
            printf("0");
    }
}

int main()
{
    char s[100];
    long long num;
    int choice, i;

    fib[2] = 1;
    fib[3] = 2;

    for(i = 4; i < 100; i++)
        fib[i] = fib[i-1] + fib[i-2];

    printf("Enter Fibonacci fitstring: ");
    scanf("%99s", s);

    num = value(s);

    printf("1. Increment\n2. Decrement\nEnter choice: ");
    scanf("%d", &choice);

    if(choice == 1)
        num++;
    else if(choice == 2 && num > 0)
        num--;
    else
    {
        printf("Invalid operation!\n");
        return 0;
    }

    printf("Updated fitstring: ");
    display(num);
    printf("\n");

    return 0;
}