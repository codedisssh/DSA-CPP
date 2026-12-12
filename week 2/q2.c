#include <stdio.h>

int gcd(int a, int b)
{
    if(b == 0)
        return a;

    return gcd(b, a % b);
}

int main(int argc, char *argv[])
{
    FILE *in, *out;
    int a, b;

    in = fopen(argv[1], "r");
    out = fopen(argv[2], "w");

    if(in == NULL || out == NULL)
    {
        printf("File Error!");
        return 0;
    }

    while(fscanf(in, "%d %d", &a, &b) == 2)
    {
        fprintf(out, "GCD of %d and %d = %d\n", a, b, gcd(a, b));
    }
  fclose(in);
    fclose(out);

    out = fopen(argv[2], "r");

    while((a = fgetc(out)) != EOF)
        putchar(a);

    fclose(out);

    return 0;
}