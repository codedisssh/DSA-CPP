#include <stdio.h>

#define MAX 20
#define INF 99999

int main()
{
    int cost[MAX][MAX], next[MAX][MAX];
    int n, i, j, k, u, v;
    FILE *fp;

    printf("Enter the Number of Vertices: ");
    scanf("%d", &n);

    fp = fopen("inDiAdjMat2.dat", "r");

    if (fp == NULL)
    {
        printf("Error opening input file!\n");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (fscanf(fp, "%d", &cost[i][j]) != 1)
            {
                printf("Error reading input file!\n");
                fclose(fp);
                return 1;
            }

            if (i != j && cost[i][j] == 0)
                cost[i][j] = INF;

            next[i][j] = (cost[i][j] != INF) ? j : -1;
        }
    }

    fclose(fp);

    /* Floyd-Warshall Algorithm */
    for (k = 0; k < n; k++)
    {
        for (i = 0; i < n; i++)
        {
            for (j = 0; j < n; j++)
            {
                if (cost[i][k] != INF &&
                    cost[k][j] != INF &&
                    cost[i][k] + cost[k][j] < cost[i][j])
                {
                    cost[i][j] = cost[i][k] + cost[k][j];
                    next[i][j] = next[i][k];
                }
            }
        }
    }

    printf("\nShortest Path Weight Matrix:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (cost[i][j] == INF)
                printf("%7s", "INF");
            else
                printf("%7d", cost[i][j]);
        }
        printf("\n");
    }

    printf("\nEnter the source and destination vertex: ");
    scanf("%d %d", &u, &v);

    if (u < 1 || u > n || v < 1 || v > n)
    {
        printf("Invalid vertex!\n");
        return 1;
    }

    u--;
    v--;

    if (cost[u][v] == INF)
    {
        printf("No path exists from vertex %d to vertex %d.\n",
               u + 1, v + 1);
    }
    else
    {
        printf("Shortest Path from vertex %d to vertex %d: ",
               u + 1, v + 1);

        i = u;
        printf("%d", i + 1);

        while (i != v)
        {
            i = next[i][v];
            printf("-->%d", i + 1);
        }

        printf("\nPath weight: %d\n", cost[u][v]);
    }

    return 0;
}