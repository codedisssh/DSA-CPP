#include <stdio.h>

int comparisons = 0;

int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = low - 1, j, temp;

    for (j = low; j < high; j++)
    {
        comparisons++;

        if (arr[j] <= pivot)
        {
            i++;

            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    } 

    temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}
void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int p = partition(arr, low, high);

        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

int main()
{
    int choice, arr[600], n = 0, i;
    FILE *fin, *fout;

    printf("MAIN MENU (QUICK SORT)\n");
    printf("1. Ascending Data\n");
    printf("2. Descending Data\n");
    printf("3. Random Data\n");
    printf("4. ERROR (EXIT)\n");

    printf("Enter option: ");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            fin = fopen("inAsce.dat", "r");
            fout = fopen("outQuickAsce.dat", "w");
            break;

        case 2:
            fin = fopen("inDesc.dat", "r");
            fout = fopen("outQuickDesc.dat", "w");
            break;

        case 3:
            fin = fopen("inRand.dat", "r");
            fout = fopen("outQuickRand.dat", "w");
            break;

        case 4:
            return 0;

        default:
            printf("Invalid Choice");
            return 0;
    }

    if (fin == NULL)
    {
        printf("File not found.");
        return 0;
    }

    while (fscanf(fin, "%d", &arr[n]) == 1)
        n++;

    fclose(fin);

    printf("\nBefore Sorting:\n");
    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);

    quickSort(arr, 0, n - 1);

    for (i = 0; i < n; i++)
        fprintf(fout, "%d ", arr[i]);

    fclose(fout);

    printf("\n\nAfter Sorting:\n");
    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);

    printf("\n\nNumber of Comparisons: %d", comparisons);

    if (choice == 3)
        printf("\nScenario: Best Case");
    else
        printf("\nScenario: Worst Case");

    return 0;
}