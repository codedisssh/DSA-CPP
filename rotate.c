#include <stdio.h>

void EXCHANGE(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}



int main()
{
    int a[9];

    printf("Enter 9 elements:\n");
    for(int i=0;i<9;i++)
        scanf("%d",&a[i]);

    printf("Before Rotate:\n");
    for(int i=0;i<9;i++)
        printf("%d ",a[i]);
    for(int i=4;i>0;i--)
        EXCHANGE(&a[i], &a[i-1]);

    printf("\nAfter Rotate:\n");
    for(int i=0;i<9;i++)
        printf("%d ",a[i]);

    return 0;
}