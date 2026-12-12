
#include <stdio.h>
#include <time.h>

int comparisons = 0;
void merge(int arr[], int low, int mid, int high)
{
int temp[600]; int i = low, j = mid + 1, k = 0;

    while (i <= mid && j <= high)
    {
    comparisons++;

        if (arr[i] <= arr[j])
            temp[k++] = arr[i++];
        else
        temp[k++] = arr[j++];
    }
    while (i <= mid)
        temp[k++] = arr[i++];

    while (j <= high)
        temp[k++] = arr[j++];

    for (i = low, k = 0; i <= high; i++, k++)
        arr[i] = temp[k];
}
void mergeSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int mid = (low + high) / 2;

        mergeSort(arr, low, mid);
        mergeSort(arr, mid + 1, high);

        merge(arr, low, mid, high);
    }
}
int main()
{
    int choice, arr[600], n = 0, i;
    FILE *fin, *fout;

    printf("MAIN MENU (MERGE SORT)\n");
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
            fout = fopen("outMergeAsce.dat", "w");
            break;

        case 2:
            fin = fopen("inDesc.dat", "r");
            fout = fopen("outMergeDesc.dat", "w");
            break;

        case 3:
            fin = fopen("inRand.dat", "r");
            fout = fopen("outMergeRand.dat", "w");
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

    clock_t start = clock();

    mergeSort(arr, 0, n - 1);

    clock_t end = clock();

    for (i = 0; i < n; i++)
        fprintf(fout, "%d ", arr[i]);

    fclose(fout);

    printf("\n\nAfter Sorting:\n");
    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);

    printf("\n\nNumber of Comparisons: %d", comparisons);

    double time_taken = ((double)(end - start) / CLOCKS_PER_SEC) * 1000000000;
    printf("\nExecution Time: %.0lf nanoseconds", time_taken);
    return 0;
}