#include<stdio.h>

#define INF 9999

int main()
{
    int n, source;
    int a[20][20];
    int dist[20], visited[20]={0}, parent[20];
    int i,j,u,min;

    FILE *fp=fopen("inDiAdjMat2.dat","r");

    printf("Enter the Number of Vertices: ");
    scanf("%d",&n);

    printf("Enter the Source Vertex: ");
    scanf("%d",&source);

    if(fp==NULL)
    {
        printf("File not found!");
        return 0;
    }


    for(i=0;i<n;i++)
    {
        for(j=0;j<n;j++)
        {
            fscanf(fp,"%d",&a[i][j]);

            if(a[i][j]==0 && i!=j)
                a[i][j]=INF;
        }
    }

    fclose(fp);

    for(i=0;i<n;i++)
    {
        dist[i]=INF;
        parent[i]=-1;
    }

    dist[source-1]=0;

    for(i=0;i<n;i++)
    {
        min=INF;
        u=-1;

        for(j=0;j<n;j++)
        {
            if(!visited[j] && dist[j]<min)
            {
                min=dist[j];
                u=j;
            }
        }

        if(u==-1)
            break;

        visited[u]=1;

        for(j=0;j<n;j++)
        {
            if(!visited[j] &&
               a[u][j]!=INF &&
               dist[u]+a[u][j]<dist[j])
            {
                dist[j]=dist[u]+a[u][j];
                parent[j]=u;
            }
        }
    }

    printf("\nSource\tDestination\tCost\tPath\n");

    for(i=0;i<n;i++)
    {
        printf("%d\t%d\t\t",source,i+1);

        if(dist[i]==INF)
        {
            printf("INF\tNo Path\n");
            continue;
        }

        printf("%d\t",dist[i]);

        if(i==source-1)
        {
            printf("-\n");
            continue;
        }

        int path[20],k=0,x=i;

        while(x!=-1)
        {
            path[k++]=x;
            x=parent[x];
        }

        for(j=k-1;j>=0;j--)
        {
            printf("%d",path[j]+1);

            if(j!=0)
                printf("->");
        }

        printf("\n");
    }

    return 0;
}