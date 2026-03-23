#include<stdio.h>
#include<string.h>
#include<ctype.h>

#define MAX_PROD 50
#define MAX_ALT  50
#define MAX_LEN  100
#define MAX_SET  100
#define MAX_NT   50

typedef struct {
    char lhs[10];
    char rhs[MAX_ALT][MAX_LEN];
    int rhsCount;
} Production;

Production G[MAX_PROD];
int prodCount = 0;

char nonTerminals[MAX_NT][10];
int ntCount = 0;

char FIRST[MAX_NT][MAX_SET][10];
char FOLLOW[MAX_NT][MAX_SET][10];
int firstCount[MAX_NT]={0};
int followCount[MAX_NT]={0};

/* ================= UTILITY ================= */

void removeSpaces(char *s){
    int i,j=0;
    for(i=0;s[i];i++)
        if(!isspace(s[i]))
            s[j++]=s[i];
    s[j]='\0';
}

int getNTIndex(char *nt){
    for(int i=0;i<ntCount;i++)
        if(strcmp(nonTerminals[i],nt)==0)
            return i;
    return -1;
}

void addNonTerminal(char *nt){
    if(getNTIndex(nt)==-1)
        strcpy(nonTerminals[ntCount++],nt);
}

int exists(char set[MAX_SET][10],int count,char *val){
    for(int i=0;i<count;i++)
        if(strcmp(set[i],val)==0)
            return 1;
    return 0;
}

void addToSet(char set[MAX_SET][10],int *count,char *val){
    if(!exists(set,*count,val))
        strcpy(set[(*count)++],val);
}

/* ================= PARSE ================= */

void parseProduction(char *line){

    char lhs[10];
    int i=0;

    while(line[i]!='-' && line[i]!='\0'){
        lhs[i]=line[i];
        i++;
    }
    lhs[i]='\0';

    addNonTerminal(lhs);

    strcpy(G[prodCount].lhs,lhs);
    G[prodCount].rhsCount=0;

    char *arrow = strstr(line,"->");
    char *token = strtok(arrow+2,"|");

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
            if(j!=G[i].rhsCount-1) printf(" | ");
        }
        printf("\n");
    }
}

/* ================= TOKEN READER ================= */

int readSymbol(char *rhs,int pos,char *symbol){
    if(rhs[pos]=='\0') return 0;

    if(isupper(rhs[pos])){
        int i=0;
        symbol[i++]=rhs[pos++];
        if(rhs[pos]=='\'') symbol[i++]=rhs[pos++];
        symbol[i]='\0';
        return i;
    }

    if(rhs[pos]=='i' && rhs[pos+1]=='d'){
        strcpy(symbol,"id");
        return 2;
    }

    symbol[0]=rhs[pos];
    symbol[1]='\0';
    return 1;
}

/* ================= FIRST ================= */

void computeFIRST(){

    int changed=1;

    while(changed){
        changed=0;

        for(int i=0;i<prodCount;i++){

            int A = getNTIndex(G[i].lhs);

            for(int j=0;j<G[i].rhsCount;j++){

                int pos=0;
                int epsilonFlag=1;

                while(epsilonFlag){

                    char symbol[10];
                    int step=readSymbol(G[i].rhs[j],pos,symbol);
                    if(step==0) break;

                    pos+=step;

                    if(strcmp(symbol,"#")==0){
                        if(!exists(FIRST[A],firstCount[A],"#")){
                            addToSet(FIRST[A],&firstCount[A],"#");
                            changed=1;
                        }
                        break;
                    }

                    int idx=getNTIndex(symbol);

                    if(idx==-1){ 
                        if(!exists(FIRST[A],firstCount[A],symbol)){
                            addToSet(FIRST[A],&firstCount[A],symbol);
                            changed=1;
                        }
                        break;
                    }

                    for(int k=0;k<firstCount[idx];k++){
                        if(strcmp(FIRST[idx][k],"#")!=0){
                            if(!exists(FIRST[A],firstCount[A],FIRST[idx][k])){
                                addToSet(FIRST[A],&firstCount[A],FIRST[idx][k]);
                                changed=1;
                            }
                        }
                    }

                    if(!exists(FIRST[idx],firstCount[idx],"#"))
                        epsilonFlag=0;
                }
            }
        }
    }
}

/* ================= FOLLOW ================= */

void computeFOLLOW(){

    addToSet(FOLLOW[0],&followCount[0],"$");

    int changed=1;

    while(changed){
        changed=0;

        for(int i=0;i<prodCount;i++){

            int A = getNTIndex(G[i].lhs);

            for(int j=0;j<G[i].rhsCount;j++){

                int pos=0;
                while(G[i].rhs[j][pos]!='\0'){

                    char B[10];
                    int step=readSymbol(G[i].rhs[j],pos,B);
                    pos+=step;

                    int Bidx=getNTIndex(B);
                    if(Bidx==-1) continue;

                    int tempPos=pos;
                    int epsilonFlag=1;

                    while(epsilonFlag){

                        char symbol[10];
                        int nextStep=readSymbol(G[i].rhs[j],tempPos,symbol);

                        if(nextStep==0){
                            for(int k=0;k<followCount[A];k++){
                                if(!exists(FOLLOW[Bidx],followCount[Bidx],FOLLOW[A][k])){
                                    addToSet(FOLLOW[Bidx],&followCount[Bidx],FOLLOW[A][k]);
                                    changed=1;
                                }
                            }
                            break;
                        }

                        tempPos+=nextStep;

                        int idx=getNTIndex(symbol);

                        if(idx==-1){
                            if(!exists(FOLLOW[Bidx],followCount[Bidx],symbol)){
                                addToSet(FOLLOW[Bidx],&followCount[Bidx],symbol);
                                changed=1;
                            }
                            break;
                        }

                        for(int k=0;k<firstCount[idx];k++){
                            if(strcmp(FIRST[idx][k],"#")!=0){
                                if(!exists(FOLLOW[Bidx],followCount[Bidx],FIRST[idx][k])){
                                    addToSet(FOLLOW[Bidx],&followCount[Bidx],FIRST[idx][k]);
                                    changed=1;
                                }
                            }
                        }

                        if(!exists(FIRST[idx],firstCount[idx],"#"))
                            epsilonFlag=0;
                    }
                }
            }
        }
    }
}

/* ================= MAIN ================= */

int main(){

    char line[200];

    printf("Enter Grammar (Type DONE to stop):\n");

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

    printf("\n");

    for(int i=0;i<ntCount;i++){
        printf("FIRST(%s): { ",nonTerminals[i]);
        for(int j=0;j<firstCount[i];j++){
            printf("%s",FIRST[i][j]);
            if(j!=firstCount[i]-1) printf(", ");
        }
        printf(" }\n");
    }

    printf("\n");

    for(int i=0;i<ntCount;i++){
        printf("FOLLOW(%s): { ",nonTerminals[i]);
        for(int j=0;j<followCount[i];j++){
            printf("%s",FOLLOW[i][j]);
            if(j!=followCount[i]-1) printf(", ");
        }
        printf(" }\n");
    }

    return 0;
}