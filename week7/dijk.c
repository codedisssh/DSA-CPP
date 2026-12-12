#include <stdio.h>

#define INF 9999

int main()
{
    int n, source;
    int a[20][20];
    int dist[20], visited[20] = {0};
    int parent[20];
    int i, j, count, u, min;

    FILE *fp = fopen("inDiAdjMat1.dat", "r");

    printf("Enter the Number of Vertices: ");
    scanf("%d", &n);

    printf("Enter the Source Vertex: ");
    scanf("%d", &source);

    if(fp == NULL)
    {
        printf("File not found!");
        return 0;
    }

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            fscanf(fp, "%d", &a[i][j]);

            if(a[i][j] == 0 && i != j)
                a[i][j] = INF;
        }
    }

    fclose(fp);

    for(i = 0; i < n; i++)
    {
        dist[i] = a[source - 1][i];
        parent[i] = source - 1;
    }

    dist[source - 1] = 0;
    visited[source - 1] = 1;

    for(count = 1; count < n; count++)
    {
        min = INF;
        u = -1;

        for(i = 0; i < n; i++)
        {
            if(!visited[i] && dist[i] < min)
            {
                min = dist[i];
                u = i;
            }
        }

        if(u == -1)
            break;

        visited[u] = 1;

        for(j = 0; j < n; j++)
        {
            if(!visited[j] &&
               dist[u] + a[u][j] < dist[j])
            {
                dist[j] = dist[u] + a[u][j];
                parent[j] = u;
            }
        }
    }

    printf("\nSource\tDestination\tCost\tPath\n");

    for(i = 0; i < n; i++)
    {
        printf("%d\t%d\t\t%d\t",
               source, i + 1, dist[i]);

        if(i == source - 1)
        {
            printf("-\n");
            continue;
        }

        int path[20], k = 0;
        int x = i;

        while(x != source - 1)
        {
            path[k++] = x;
            x = parent[x];
        }

        path[k++] = source - 1;

        for(j = k - 1; j >= 0; j--)
        {
            printf("%d", path[j] + 1);

            if(j != 0)
                printf("->");
        }

        printf("\n");
    }

    return 0;
}