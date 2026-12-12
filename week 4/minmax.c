#include <stdio.h>
#include <time.h>

struct result
{
    int min;
    int max;
    long comparisons;
};


struct result linearMinMax(int a[], int n)
{
    struct result r;
    r.min = a[0];
    r.max = a[0];
    r.comparisons = 0;

    for(int i = 1; i < n; i++)
    {
        r.comparisons++;

        if(a[i] < r.min)
            r.min = a[i];

        r.comparisons++;

        if(a[i] > r.max)
            r.max = a[i];
    }

    return r;
}


struct result dacMinMax(int a[], int low, int high)
{
    struct result r, left, right;

    if(low == high)
    {
        r.min = a[low];
        r.max = a[low];
        r.comparisons = 0;

        return r;
    }

    if(high == low + 1)
    {
        r.comparisons = 1;

        if(a[low] < a[high])
        {
            r.min = a[low];
            r.max = a[high];
        }
        else
        {
            r.min = a[high];
            r.max = a[low];
        }

        return r;
    }

    int mid = (low + high) / 2;

    left = dacMinMax(a, low, mid);
    right = dacMinMax(a, mid + 1, high);

    r.comparisons = left.comparisons + right.comparisons;

    r.comparisons++;

    if(left.min < right.min)
        r.min = left.min;
    else
        r.min = right.min;

    r.comparisons++;

    if(left.max > right.max)
        r.max = left.max;
    else
        r.max = right.max;

    return r;
}

int main()
{
    int n;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int a[n];

    printf("Enter %d elements:\n", n);

    for(int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    clock_t start = clock();

    struct result linear = linearMinMax(a, n);

    clock_t end = clock();

    double linearTime =
        ((double)(end - start) / CLOCKS_PER_SEC) * 1000000000;

    
    start = clock();

    struct result dac = dacMinMax(a, 0, n - 1);

    end = clock();

    double dacTime =
        ((double)(end - start) / CLOCKS_PER_SEC) * 1000000000;

    printf("\n WITHOUT DAC \n");

    printf("Minimum = %d\n", linear.min);
    printf("Maximum = %d\n", linear.max);
    printf("Number of Comparisons = %ld\n", linear.comparisons);
    printf("Execution Time = %.0f nanoseconds\n", linearTime);

    printf("\nUSING DAC\n");

    printf("Minimum = %d\n", dac.min);
    printf("Maximum = %d\n", dac.max);
    printf("Number of Comparisons = %ld\n", dac.comparisons);
    printf("Execution Time = %.0f nanoseconds\n",dacTime);

    printf("\n COMPARISON \n");

    if(linear.comparisons < dac.comparisons)
        printf("Linear method uses fewer comparisons.\n");
    else if(linear.comparisons > dac.comparisons)
        printf("DAC method uses fewer comparisons.\n");
    else
        printf("Both use same number of comparisons.\n");

    return 0;
}