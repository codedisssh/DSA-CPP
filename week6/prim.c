#include <stdio.h>

int main()
{
    int n, start;
    int a[20][20], mst[20][20] = {0};
    int selected[20] = {0};
    int i, j, count = 0, u, v, min, total = 0;

    FILE *fp = fopen("inUnAdjMat.dat", "r");

    printf("Enter the Number of Vertices: ");
    scanf("%d", &n);

    printf("Enter the Starting Vertex: ");
    scanf("%d", &start);

    for(i = 0; i < n; i++)
        for(j = 0; j < n; j++)
            fscanf(fp, "%d", &a[i][j]);

    fclose(fp);

    selected[start - 1] = 1;

    while(count < n - 1)
    {
        min = 9999;

        for(i = 0; i < n; i++)
        {
            if(selected[i])
            {
                for(j = 0; j < n; j++)
                {
                    if(!selected[j] && a[i][j] != 0 &&
                       a[i][j] < min)
                    {
                        min = a[i][j];
                        u = i;
                        v = j;
                    }
                }
            }
        }

        mst[u][v] = min;
        mst[v][u] = min;

        selected[v] = 1;
        total += min;
        count++;
    }

    printf("\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
            printf("%d ", mst[i][j]);

        printf("\n");
    }

    printf("\nTotal Weight of the Spanning Tree: %d\n", total);

    return 0;
}