#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include<stdlib.h>

#define MAX 200

char keywords[20][50] = {
    "int","float","char","double","if","else","for","while",
    "do","return","break","continue","void","main","printf"
};

char kw[MAX][50], id[MAX][50], num[MAX][50], op[MAX][50], sp[MAX][50];
int kwc=0, idc=0, numc=0, opc=0, spc=0;

int isKeyword(char *s)
{
    for(int i=0;i<15;i++)
        if(strcmp(s, keywords[i])==0)
            return 1;
    return 0;
}

int isNumber(char *s)
{
    for(int i=0;s[i];i++)
        if(!isdigit(s[i]))
            return 0;
    return 1;
}

int exists(char arr[][50], int n, char *s)
{
    for(int i=0;i<n;i++)
        if(strcmp(arr[i], s)==0)
            return 1;
    return 0;
}

int main()
{
    FILE *fp;
    char fname[50], ch, token[50];
    int i=0;

    printf("Enter input file name: ");
    scanf("%s", fname);

    fp = fopen(fname, "r");
    if(fp==NULL)
    {
        printf("File not found\n");
        return 0;
    }

    while((ch=fgetc(fp))!=EOF)
    {
        if(isalnum(ch) || ch=='_')
        {
            token[i++] = ch;
            token[i] = '\0';
        }
        else
        {
            if(i>0)
            {
                if(isKeyword(token))
                {
                    if(!exists(kw, kwc, token))
                        strcpy(kw[kwc++], token);
                }
                else if(isNumber(token))
                {
                    if(!exists(num, numc, token))
                        strcpy(num[numc++], token);
                }
                else
                {
                    if(!exists(id, idc, token))
                        strcpy(id[idc++], token);
                }
                i=0;
            }

            if(ch=='+'||ch=='-'||ch=='*'||ch=='/'||ch=='='||
               ch=='<'||ch=='>'||ch=='!'||ch=='%')
            {
                char t[2]={ch,'\0'};
                if(!exists(op, opc, t))
                    strcpy(op[opc++], t);
            }
            else if(ch==';'||ch==','||ch=='('||ch==')'||
                    ch=='{'||ch=='}'||ch==':'||ch=='"')
            {
                char t[2]={ch,'\0'};
                if(!exists(sp, spc, t))
                    strcpy(sp[spc++], t);
            }
        }
    }

    if(i>0)
    {
        if(isKeyword(token))
            strcpy(kw[kwc++], token);
        else if(isNumber(token))
            strcpy(num[numc++], token);
        else
            strcpy(id[idc++], token);
    }

    fclose(fp);

    printf("\nKEYWORDS: { ");
    for(int i=0;i<kwc;i++)
        printf("%s%s", kw[i], i==kwc-1?" ":" , ");
    printf("}\n");

    printf("IDENTIFIERS: { ");
    for(int i=0;i<idc;i++)
        printf("%s%s", id[i], i==idc-1?" ":" , ");
    printf("}\n");

    printf("NUMBERS: { ");
    for(int i=0;i<numc;i++)
        printf("%s%s", num[i], i==numc-1?" ":" , ");
    printf("}\n");

    printf("OPERATORS: { ");
    for(int i=0;i<opc;i++)
        printf("%s%s", op[i], i==opc-1?" ":" , ");
    printf("}\n");

    printf("SPECIAL SYMBOLS: { ");
    for(int i=0;i<spc;i++)
        printf("%s%s", sp[i], i==spc-1?" ":" , ");
    printf("}\n");

    printf("\nTOKEN COUNT SUMMARY:\n");
    printf("Keywords        : %d\n", kwc);
    printf("Identifiers     : %d\n", idc);
    printf("Numbers         : %d\n", numc);
    printf("Operators       : %d\n", opc);
    printf("Special Symbols : %d\n", spc);

    return 0;
}
