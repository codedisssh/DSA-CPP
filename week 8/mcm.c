#include <stdio.h>
#include <limits.h>

int m[20][20], s[20][20];
int p[20];

void printParenthesis(int i, int j)
{
    if(i == j)
    {
        printf("A%d", i);
        return;
    }

    printf("(");

    printParenthesis(i, s[i][j]);
    printParenthesis(s[i][j] + 1, j);

    printf(")");
}

int main()
{
    int n, i, j, k, l;
    int row, col, cost;

    printf("Enter number of matrices: ");
    scanf("%d", &n);

    printf("Enter row and col size of A1: ");
    scanf("%d %d", &p[0], &p[1]);

    for(i = 2; i <= n; i++)
    {
        printf("Enter row and col size of A%d: ", i);
        scanf("%d %d", &row, &col);

        if(row != p[i-1])
        {
            printf("Invalid matrix dimensions!\n");
            return 0;
        }

        p[i] = col;
    }
    for(i = 1; i <= n; i++)
        m[i][i] = 0;

    for(l = 2; l <= n; l++)
    {
        for(i = 1; i <= n-l+1; i++)
        {
            j = i + l - 1;
            m[i][j] = INT_MAX;

            for(k = i; k < j; k++)
            {
                cost = m[i][k] +
                    m[k+1][j] +
                       p[i-1] * p[k] * p[j];

                if(cost < m[i][j])
                {
                    m[i][j] = cost;
                    s[i][j] = k;
                }
            }
        }
    }

    printf("\nM Table:\n");

    for(i = 1; i <= n; i++)
    {
        for(j = 1; j <= n; j++)
            printf("%d\t", m[i][j]);

        printf("\n");
    }

    printf("\nS Table:\n");

    for(i = 1; i <= n; i++)
    {
        for(j = 1; j <= n; j++)
            printf("%d\t", s[i][j]);

        printf("\n");
    }

    printf("\nOptimal parenthesization: ");
    printParenthesis(1, n);

    printf("\nMinimum scalar multiplications: %d\n",
        m[1][n]);

    return 0;
}