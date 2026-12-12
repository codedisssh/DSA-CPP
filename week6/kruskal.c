#include <stdio.h>

struct Edge
{
    int u, v, w;
};

int parent[20];

int find(int x)
{
    while(parent[x] != x)
        x = parent[x];

    return x;
}

void sort(struct Edge e[], int m)
{
    int i, j;
    struct Edge temp;

    for(i = 0; i < m - 1; i++)
    {
        for(j = 0; j < m - i - 1; j++)
        {
            if(e[j].w > e[j + 1].w)
            {
                temp = e[j];
                e[j] = e[j + 1];
                e[j + 1] = temp;
            }
        }
    }
}

int main()
{
    int n, m;
    int i, count = 0, total = 0;
    struct Edge e[100];

    printf("Enter number of vertices and edges: ");
    scanf("%d %d", &n, &m);

    for(i = 0; i < m; i++)
        scanf("%d %d %d", &e[i].u, &e[i].v, &e[i].w);

    for(i = 1; i <= n; i++)
        parent[i] = i;

    sort(e, m);

    printf("\nEdge\tCost\n");

    for(i = 0; i < m && count < n - 1; i++)
    {
        int a = find(e[i].u);
        int b = find(e[i].v);

        if(a != b)
        {
            printf("%d--%d\t%d\n",
                   e[i].u, e[i].v, e[i].w);

            parent[a] = b;
            total += e[i].w;
            count++;
        }
    }

    printf("\nTotal Weight of the Spanning Tree: %d\n",
           total);

    return 0;
}