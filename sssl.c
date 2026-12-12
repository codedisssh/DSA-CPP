#include <stdio.h>
int main()
{
  int a[100], n, i, small, secondSmall, large, secondLarge;

  printf("Enter n- ");
  scanf("%d", &n);

    printf("Enter elements: ");
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    small = secondSmall = large = secondLarge = a[0];
    for(i = 1; i < n; i++)
    {
        if(a[i] < small)
        {
            secondSmall = small;
            small = a[i];
        }
        else if(a[i] < secondSmall)
            secondSmall = a[i];

        if(a[i] > large)
        {
            secondLarge = large;
            large = a[i];
        }
        else if(a[i] > secondLarge)
            secondLarge = a[i];
    }
    printf("Second Smallest = %d\n", secondSmall);
    printf("Second Largest = %d", secondLarge);

    return 0;
}