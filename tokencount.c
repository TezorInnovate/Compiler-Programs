#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include<stdlib.h>

int main()
{
    FILE *fp;
    char ch;
    char *token = NULL;
    int i = 0, count = 0;
    fp = fopen("input.txt", "r");

    if (fp == NULL)
    {
        printf("File not found.\n");
        return 1;
    }
    printf("Tokens Display:\n\n");
    while ((ch = fgetc(fp)) != EOF)
    {
        if (isalnum(ch) || ch == '_')
        {
            token = realloc(token, i+2);
            token[i++] = ch;
            token[i] = '\0';
        }
        else
        {
            if (i > 0)
            {
                printf("%s\n", token);
                count++;
                free(token);
                token = NULL;
                i = 0;
            }
            if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '=' || 
                ch == ';' || ch == ',' || ch == '(' || ch == ')' || ch == '{' || 
                ch == '}' || ch == '<' || ch == '>' || ch == '!')
            {
                printf("%c\n", ch);
                count++;
            }
        }
    }
    if (i > 0)
    {
        printf("%s\n", token);
        count++;
        free(token);
    }
    fclose(fp);
    printf("\nTotal number of tokens: %d\n", count);
    return 0;
}