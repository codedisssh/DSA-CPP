#include <stdio.h>

struct ITEM
{
    int item_id;
    float item_profit;
    float item_weight;
    float profit_weight_ratio;
};

void swap(struct ITEM *a, struct ITEM *b)
{
    struct ITEM temp = *a;
    *a = *b;
    *b = temp;
}

void heapify(struct ITEM item[], int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if(left < n &&
       item[left].profit_weight_ratio >
       item[largest].profit_weight_ratio)
    {
        largest = left;
    }

    if(right < n &&
       item[right].profit_weight_ratio >
       item[largest].profit_weight_ratio)
    {
        largest = right;
    }

    if(largest != i)
    {
        swap(&item[i], &item[largest]);
        heapify(item, n, largest);
    }
}

void heapSort(struct ITEM item[], int n)
{
    for(int i = n / 2 - 1; i >= 0; i--)
    {
        heapify(item, n, i);
    }

    for(int i = n - 1; i > 0; i--)
    {
        swap(&item[0], &item[i]);
        heapify(item, i, 0);
    }

    for(int i = 0; i < n / 2; i++)
    {
        swap(&item[i], &item[n - 1 - i]);
    }
}

int main()
{
    int n;
    float capacity, remaining, maxProfit = 0;

    printf("Enter the number of items: ");
    scanf("%d", &n);

    struct ITEM item[n];
    float amount[n];

    for(int i = 0; i < n; i++)
    {
        item[i].item_id = i + 1;

        printf("Enter the profit and weight of item no %d: ", i + 1);

        scanf("%f %f",
               &item[i].item_profit,
               &item[i].item_weight);

        item[i].profit_weight_ratio =
            item[i].item_profit / item[i].item_weight;
    }

    printf("Enter the capacity of knapsack: ");
    scanf("%f", &capacity);

    heapSort(item, n);

    remaining = capacity;

    for(int i = 0; i < n; i++)
    {
        if(item[i].item_weight <= remaining)
        {
            amount[i] = 1.0;

            remaining = remaining - item[i].item_weight;

            maxProfit = maxProfit + item[i].item_profit;
        }
        else if(remaining > 0)
        {
            amount[i] = remaining / item[i].item_weight;

            maxProfit = maxProfit +
                        amount[i] * item[i].item_profit;

            remaining = 0;
        }
        else
        {
            amount[i] = 0.0;
        }
    }
    printf("\nItem No    profit       Weight       Amount to be taken\n");

    for(int i = 0; i < n; i++)
    {
        printf("%-10d %-12.6f %-12.6f %.6f\n",
    item[i].item_id, item[i].item_profit,
        item[i].item_weight, amount[i]);
    }

    printf("\nMaximum profit: %.6f\n", maxProfit);

    return 0;
}