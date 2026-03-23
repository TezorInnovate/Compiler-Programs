#include<stdio.h>
#include<string.h>
#include<ctype.h>
#define MAX_PROD 50
#define MAX_ALT 20
#define MAX_LEN 50
#define MAX_SET 50
#define MAX_SYMBOLS 50
#define STACK_SIZE 100
typedef struct{
    char lhs[10];
    char rhs[MAX_ALT][MAX_LEN];
    int rhsCount;
}Production;
Production G[MAX_PROD];
int prodCount=0;
char nonTerminals[MAX_SYMBOLS][10];
char terminals[MAX_SYMBOLS][10];
int ntCount=0;
int tCount=0;
char FIRST[MAX_SYMBOLS][MAX_SET][10];
char FOLLOW[MAX_SYMBOLS][MAX_SET][10];
int firstCount[MAX_SYMBOLS];
int followCount[MAX_SYMBOLS];
char parseTable[MAX_SYMBOLS][MAX_SYMBOLS][MAX_LEN];
void removeSpaces(char *s){
    int i,j=0;
    for(i=0;s[i];i++)
        if(!isspace(s[i]))
            s[j++]=s[i];
    s[j]='\0';
}
int exists(char set[MAX_SET][10],int count,char *val){
    for(int i=0;i<count;i++)
        if(strcmp(set[i],val)==0)
            return 1;
    return 0;
}
int addToSet(char set[MAX_SET][10],int *count,char *val){
    if(!exists(set,*count,val)){
        strcpy(set[*count],val);
        (*count)++;
        return 1;
    }
    return 0;
}
int getNTIndex(char *nt){
    for(int i=0;i<ntCount;i++)
        if(strcmp(nonTerminals[i],nt)==0)
            return i;
    return -1;
}
int getTIndex(char *t){
    for(int i=0;i<tCount;i++)
        if(strcmp(terminals[i],t)==0)
            return i;
    return -1;
}
void addNonTerminal(char *nt){
    if(getNTIndex(nt)==-1)
        strcpy(nonTerminals[ntCount++],nt);
}
void addTerminal(char *t){
    if(getTIndex(t)==-1)
        strcpy(terminals[tCount++],t);
}
void parseProduction(char *line){
    char lhs[10];
    int i=0;
    while(line[i]!='-'){
        lhs[i]=line[i];
        i++;
    }
    lhs[i]='\0';
    addNonTerminal(lhs);
    strcpy(G[prodCount].lhs,lhs);
    G[prodCount].rhsCount=0;
    char *arrow=strstr(line,"->");
    char *token=strtok(arrow+2,"|");
    while(token){
        strcpy(G[prodCount].rhs[G[prodCount].rhsCount++],token);
        token=strtok(NULL,"|");
    }
    prodCount++;
}
void displayGrammar(){
    for(int i=0;i<prodCount;i++){
        printf("%s -> ",G[i].lhs);
        for(int j=0;j<G[i].rhsCount;j++){
            printf("%s",G[i].rhs[j]);
            if(j!=G[i].rhsCount-1)
                printf(" | ");
        }
        printf("\n");
    }
}
int readSymbol(char *rhs,int pos,char *sym){
    if(rhs[pos]=='\0') return 0;
    if(isupper(rhs[pos])){
        int i=0;
        sym[i++]=rhs[pos++];
        if(rhs[pos]=='\'')
            sym[i++]=rhs[pos++];
        sym[i]='\0';
        return i;
    }
    if(rhs[pos]=='i' && rhs[pos+1]=='d'){
        strcpy(sym,"id");
        return 2;
    }
    sym[0]=rhs[pos];
    sym[1]='\0';
    return 1;
}
void computeFIRST(){
    int changed=1;
    while(changed){
        changed=0;
        for(int i=0;i<prodCount;i++){
            int A=getNTIndex(G[i].lhs);
            for(int j=0;j<G[i].rhsCount;j++){
                int pos=0;
                int epsilonFlag=1;
                while(epsilonFlag){
                    char symbol[10];
                    int step=readSymbol(G[i].rhs[j],pos,symbol);
                    if(step==0) break;
                    pos+=step;
                    int idx=getNTIndex(symbol);
                    if(idx==-1){
                        if(addToSet(FIRST[A],&firstCount[A],symbol))
                            changed=1;
                        break;
                    }
                    for(int k=0;k<firstCount[idx];k++){
                        if(strcmp(FIRST[idx][k],"#")!=0){
                            if(addToSet(FIRST[A],&firstCount[A],FIRST[idx][k]))
                                changed=1;
                        }
                    }
                    if(!exists(FIRST[idx],firstCount[idx],"#"))
                        epsilonFlag=0;
                }
            }
        }
    }
}
void computeFOLLOW(){
    addToSet(FOLLOW[0],&followCount[0],"$");
    int changed=1;
    while(changed){
        changed=0;
        for(int i=0;i<prodCount;i++){
            int A=getNTIndex(G[i].lhs);
            for(int j=0;j<G[i].rhsCount;j++){
                int pos=0;
                while(G[i].rhs[j][pos]){
                    char B[10];
                    int step=readSymbol(G[i].rhs[j],pos,B);
                    pos+=step;
                    int Bidx=getNTIndex(B);
                    if(Bidx==-1) continue;
                    int tempPos=pos;
                    int epsilonFlag=1;
                    while(epsilonFlag){
                        char symbol[10];
                        int next=readSymbol(G[i].rhs[j],tempPos,symbol);
                        if(next==0){
                            for(int k=0;k<followCount[A];k++)
                                if(addToSet(FOLLOW[Bidx],&followCount[Bidx],FOLLOW[A][k]))
                                    changed=1;
                            break;
                        }
                        tempPos+=next;
                        int idx=getNTIndex(symbol);
                        if(idx==-1){
                            if(addToSet(FOLLOW[Bidx],&followCount[Bidx],symbol))
                                changed=1;

                            break;
                        }
                        for(int k=0;k<firstCount[idx];k++){
                            if(strcmp(FIRST[idx][k],"#")!=0)
                                if(addToSet(FOLLOW[Bidx],&followCount[Bidx],FIRST[idx][k]))
                                    changed=1;
                        }
                        if(!exists(FIRST[idx],firstCount[idx],"#"))
                            epsilonFlag=0;
                    }
                }
            }
        }
    }
}
void findTerminals(){
    for(int i=0;i<prodCount;i++){
        for(int j=0;j<G[i].rhsCount;j++){
            int pos=0;
            while(G[i].rhs[j][pos]){
                char sym[10];
                int step=readSymbol(G[i].rhs[j],pos,sym);
                pos+=step;
                if(getNTIndex(sym)==-1 && strcmp(sym,"#")!=0)
                    addTerminal(sym);
            }
        }
    }
    addTerminal("$");
}
void constructTable(){
    for(int i=0;i<prodCount;i++){
        int A=getNTIndex(G[i].lhs);
        for(int j=0;j<G[i].rhsCount;j++){
            char *rhs=G[i].rhs[j];
            int pos=0;
            int epsilonFlag=1;
            while(epsilonFlag){
                char sym[10];
                int step=readSymbol(rhs,pos,sym);
                if(step==0) break;
                pos+=step;
                int idx=getNTIndex(sym);
                if(idx==-1){
                    int t=getTIndex(sym);
                    strcpy(parseTable[A][t],rhs);
                    epsilonFlag=0;
                }
                else{
                    for(int k=0;k<firstCount[idx];k++){
                        if(strcmp(FIRST[idx][k],"#")!=0){
                            int t=getTIndex(FIRST[idx][k]);
                            strcpy(parseTable[A][t],rhs);
                        }
                    }
                    if(!exists(FIRST[idx],firstCount[idx],"#"))
                        epsilonFlag=0;
                }
            }
            if(epsilonFlag || strcmp(rhs,"#")==0){
                for(int k=0;k<followCount[A];k++){
                    int t=getTIndex(FOLLOW[A][k]);
                    strcpy(parseTable[A][t],rhs);
                }
            }
        }
    }
}
void displayParseTable(){
    printf("\nLL(1) Parsing Table\n\n");
    printf("%10s","");
    for(int i=0;i<tCount;i++)
        printf("%10s",terminals[i]);
    printf("\n");
    for(int i=0;i<ntCount;i++){
        printf("%10s",nonTerminals[i]);
        for(int j=0;j<tCount;j++){
            if(strlen(parseTable[i][j])==0)
                printf("%10s","-");
            else
                printf("%10s",parseTable[i][j]);
        }
        printf("\n");
    }
}
void parseInput(){
    char input[200];
    printf("\nEnter input string (space separated, end with $):\n");
    fgets(input,sizeof(input),stdin);
    char tokens[50][10];
    int tokenCount=0;
    char *tok=strtok(input," \n");
    while(tok){
        strcpy(tokens[tokenCount++],tok);
        tok=strtok(NULL," \n");
    }
    char stack[STACK_SIZE][10];
    int top=0;
    strcpy(stack[top++],"$");
    strcpy(stack[top++],nonTerminals[0]);
    int ip=0;
    printf("\n%-25s %-25s %-25s\n","STACK","INPUT","ACTION");
    while(top>0){
        char X[10];
        strcpy(X,stack[top-1]);
        char a[10];
        strcpy(a,tokens[ip]);
        char stackStr[200]="";
        char inputStr[200]="";
        for(int i=top-1;i>=0;i--){
            strcat(stackStr,stack[i]);
            strcat(stackStr," ");
        }
        for(int i=ip;i<tokenCount;i++){
            strcat(inputStr,tokens[i]);
            strcat(inputStr," ");
        }
        printf("%-25s %-25s ",stackStr,inputStr);
        if(strcmp(X,a)==0){
            printf("Match %s",a);
            top--;
            ip++;
        }
        else{
            int row=getNTIndex(X);
            int col=getTIndex(a);
            if(row==-1 || col==-1 || strlen(parseTable[row][col])==0){
                printf("ERROR\nString NOT accepted\n");
                return;
            }
            printf("%s -> %s",X,parseTable[row][col]);
            top--;
            char rhs[MAX_LEN];
            strcpy(rhs,parseTable[row][col]);
            char symbols[50][10];
            int count=0;
            int pos=0;
            while(rhs[pos]){
                char sym[10];
                int step=readSymbol(rhs,pos,sym);
                pos+=step;
                strcpy(symbols[count++],sym);
            }
            for(int i=count-1;i>=0;i--){
                if(strcmp(symbols[i],"#")!=0)
                    strcpy(stack[top++],symbols[i]);
            }
        }
        printf("\n");
        if(strcmp(X,"$")==0 && strcmp(a,"$")==0){
            printf("\nString ACCEPTED\n");
            return;
        }
    }
}
int main(){
    char line[200];
    printf("Enter Grammar (type DONE to stop)\n");
    while(1){
        fgets(line,sizeof(line),stdin);
        if(strncmp(line,"DONE",4)==0)
            break;
        removeSpaces(line);
        parseProduction(line);
    }
    printf("\nInput Grammar:\n");
    displayGrammar();
    computeFIRST();
    computeFOLLOW();
    printf("\nFIRST Sets\n");
    for(int i=0;i<ntCount;i++){
        printf("FIRST(%s) = { ",nonTerminals[i]);
        for(int j=0;j<firstCount[i];j++)
            printf("%s ",FIRST[i][j]);
        printf("}\n");
    }
    printf("\nFOLLOW Sets\n");
    for(int i=0;i<ntCount;i++){
        printf("FOLLOW(%s) = { ",nonTerminals[i]);
        for(int j=0;j<followCount[i];j++)
            printf("%s ",FOLLOW[i][j]);
        printf("}\n");
    }
    findTerminals();
    constructTable();
    displayParseTable();
    parseInput();
    return 0;
}