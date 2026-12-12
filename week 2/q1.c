#include <stdio.h>
#include <stdlib.h>

void binary(int n, FILE *fp)
{
    if(n > 1)
        binary(n / 2, fp);

    fprintf(fp, "%d", n % 2);
}

int main(int argc, char *argv[])
{
    FILE *in, *out;
    int n, num;

    n = atoi(argv[1]);

    in = fopen(argv[2], "r");
    out = fopen(argv[3], "w");
  if(in == NULL || out == NULL)
    {
        printf("File Error!");
        return 0;
    }
for(int i = 0; i < n && fscanf(in, "%d", &num) == 1; i++)
    {
        fprintf(out, "Binary of %d = ", num);
        binary(num, out);
        fprintf(out, "\n");
    }

    fclose(in);
    fclose(out);

    out = fopen(argv[3], "r");

    while((num = fgetc(out)) != EOF)
        putchar(num);

    fclose(out);

    return 0;
}