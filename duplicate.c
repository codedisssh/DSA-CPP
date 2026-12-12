#include <stdio.h>

int main()
{
    int a[100], n, i, j, count, max = 0, element, dup = 0;

    printf("Enter how many numbers you want to read from file: ");
    scanf("%d", &n);

    printf("Enter array elements: ");
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    printf("The content of the array: ");
    for(i = 0; i < n; i++)
        printf("%d ", a[i]);

    for(i = 0; i < n; i++)
    {
        count = 1;

        for(j = i + 1; j < n; j++)
        {
            if(a[i] == a[j])
                count++;
        }

        if(count > 1)
            dup++;

        if(count > max)
        {
            max = count;
            element = a[i];
        }
    }

    printf("\nTotal number of duplicate values = %d", dup);
    printf("\nThe most repeating element in the array = %d", element);

    return 0;
}