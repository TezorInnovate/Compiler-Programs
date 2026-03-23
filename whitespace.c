#include<stdio.h>

int main()
{
    FILE *fp;
    int OUT_SPACE = 0, IN_SPACE = 1, new_line = 1;
    int state = OUT_SPACE;
    char filename[100], opfilename[100], ch;
    printf("Enter input file name: ");
    scanf("%s", filename);
    fp = fopen(filename, "r");
    printf("Enter output file name: ");
    scanf("%s", opfilename);
    if (fp == NULL)
    {
        printf("Could not open file %s\n", filename);
        return 1;
    }
    FILE *out = fopen(opfilename, "w");
    if (out == NULL)
        {
            printf("Could not open file %s\n", opfilename);
            return 1;
        }

    while ((ch = fgetc(fp)) != EOF)
    {
        if (ch == ' ' || ch == '\t')
        {
            if (state == IN_SPACE || new_line)
            {
                continue;
            }
            else
            {
                state = IN_SPACE;
                fputc(' ', out);
            }
        }
        else if (ch == '\n')
        {
            fputc(ch, out);
            state = OUT_SPACE;
            new_line = 1;
        }
        else
        {
            fputc(ch, out);
            state = OUT_SPACE;
            new_line = 0;
        }
    }
    printf("Whitespace cleanup done. Output written to %s\n", opfilename);

    fclose(fp);
    fclose(out);
}