#include <stdio.h>
#include <limits.h>

int m[20][20], s[20][20];
int p[20], n;

void matrixChainOrder()
{
    int i, j, k, l, q;

    for (i = 1; i <= n; i++)
        m[i][i] = 0;

    for (l = 2; l <= n; l++)
    {
        for (i = 1; i <= n - l + 1; i++)
        {
            j = i + l - 1;
            m[i][j] = INT_MAX;

            for (k = i; k < j; k++)
            {
                q = m[i][k] + m[k + 1][j]
                    + p[i - 1] * p[k] * p[j];

                if (q < m[i][j])
                {
                    m[i][j] = q;
                    s[i][j] = k;
                }
            }
        }
    }
}

void printParenthesis(int i, int j)
{
    if (i == j)
    {
        printf("A%d", i);
        return;
    }

    printf("(");
    printParenthesis(i, s[i][j]);
    printParenthesis(s[i][j] + 1, j);
    printf(")");
}

void showMultiplications(int i, int j)
{
    int k;

    if (i == j)
        return;

    k = s[i][j];

    showMultiplications(i, k);
    showMultiplications(k + 1, j);

    printf("Multiply ");
    printParenthesis(i, k);
    printf(" x ");
    printParenthesis(k + 1, j);

    printf(" = %d x %d x %d = %d\n",
           p[i - 1], p[k], p[j],
           p[i - 1] * p[k] * p[j]);
}

int main()
{
    int i;

    printf("Enter number of matrices: ");
    scanf("%d", &n);

    printf("Enter dimensions:\n");
    for (i = 0; i <= n; i++)
        scanf("%d", &p[i]);

    matrixChainOrder();

    printf("\nOptimal Parenthesization: ");
    printParenthesis(1, n);

    printf("\n\nScalar Multiplications:\n");
    showMultiplications(1, n);

    printf("\nTotal Scalar Multiplications = %d\n", m[1][n]);

    return 0;
}