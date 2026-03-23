#include<stdio.h>
#include<string.h>
#include<ctype.h>

#define MAX_PROD 20
#define MAX_ALT 20
#define MAX_LEN 50

typedef struct {
    char lhs[3];
    char rhs[MAX_ALT][MAX_LEN];
    int rhsCount;
} Production;

Production G[MAX_PROD];
int prodCount = 0;

void removeSpaces(char *s) {
    int i, j = 0;
    for (i = 0; s[i]; i++)
        if (!isspace(s[i]))
            s[j++] = s[i];
    s[j] = '\0';
}

void parseProduction(char *line) {
    char *arrow, *token;
    G[prodCount].lhs[0] = line[0];
    G[prodCount].lhs[1] = '\0';
    G[prodCount].rhsCount = 0;

    arrow = strstr(line, "->");
    token = strtok(arrow + 2, "|");

    while (token) {
        strcpy(G[prodCount].rhs[G[prodCount].rhsCount++], token);
        token = strtok(NULL, "|");
    }
    prodCount++;
}

void displayGrammar() {
    for (int i = 0; i < prodCount; i++) {
        printf("%s -> ", G[i].lhs);
        for (int j = 0; j < G[i].rhsCount; j++) {
            printf("%s", G[i].rhs[j]);
            if (j != G[i].rhsCount - 1)
                printf(" | ");
        }
        printf("\n");
    }
}

void substitute(int i, int j) {
    Production temp;
    strcpy(temp.lhs, G[i].lhs);
    temp.rhsCount = 0;

    for (int k = 0; k < G[i].rhsCount; k++) {
        if (G[i].rhs[k][0] == G[j].lhs[0]) {
            for (int m = 0; m < G[j].rhsCount; m++) {
                char newRHS[MAX_LEN];
                strcpy(newRHS, G[j].rhs[m]);
                strcat(newRHS, G[i].rhs[k] + 1);
                strcpy(temp.rhs[temp.rhsCount++], newRHS);
            }
        } else {
            strcpy(temp.rhs[temp.rhsCount++], G[i].rhs[k]);
        }
    }
    G[i] = temp;
}

void removeRecursion() {
    for (int i = 0; i < prodCount; i++) {
        char alpha[MAX_ALT][MAX_LEN], beta[MAX_ALT][MAX_LEN];
        int a = 0, b = 0;

        for (int k = 0; k < G[i].rhsCount; k++) {
            if (G[i].rhs[k][0] == G[i].lhs[0])
                strcpy(alpha[a++], G[i].rhs[k] + 1);
            else
                strcpy(beta[b++], G[i].rhs[k]);
        }

        if (a > 0) {
            char newNT[3];
            sprintf(newNT, "%s'", G[i].lhs);

            Production newP;
            strcpy(newP.lhs, newNT);
            newP.rhsCount = 0;

            G[i].rhsCount = 0;
            for (int k = 0; k < b; k++) {
                char temp[MAX_LEN];
                strcpy(temp, beta[k]);
                strcat(temp, newNT);
                strcpy(G[i].rhs[G[i].rhsCount++], temp);
            }

            for (int k = 0; k < a; k++) {
                char temp[MAX_LEN];
                strcpy(temp, alpha[k]);
                strcat(temp, newNT);
                strcpy(newP.rhs[newP.rhsCount++], temp);
            }

            strcpy(newP.rhs[newP.rhsCount++], "#");
            G[prodCount++] = newP;
        }
    }
}

void removeFactor() {
    for (int i = 0; i < prodCount; i++) {
        if (G[i].rhsCount < 2) continue;

        int used[MAX_ALT] = {0};

        for (int k = 0; k < G[i].rhsCount; k++) {
            if (used[k]) continue;

            char prefix = G[i].rhs[k][0];
            int group[MAX_ALT];
            int gcount = 0;

            for (int j = k; j < G[i].rhsCount; j++) {
                if (!used[j] && G[i].rhs[j][0] == prefix) {
                    group[gcount++] = j;
                }
            }

            if (gcount > 1) {
                char newNT[3];
                sprintf(newNT, "%s'", G[i].lhs);

                Production newP;
                strcpy(newP.lhs, newNT);
                newP.rhsCount = 0;

                for (int g = 0; g < gcount; g++) {
                    int idx = group[g];
                    used[idx] = 1;

                    if (strlen(G[i].rhs[idx]) == 1)
                        strcpy(newP.rhs[newP.rhsCount++], "#");
                    else
                        strcpy(newP.rhs[newP.rhsCount++], G[i].rhs[idx] + 1);
                }

                char newRHS[MAX_ALT][MAX_LEN];
                int newCount = 0;

                for (int j = 0; j < G[i].rhsCount; j++) {
                    if (!used[j]) {
                        strcpy(newRHS[newCount++], G[i].rhs[j]);
                    }
                }

                char temp[MAX_LEN];
                sprintf(temp, "%c%s", prefix, newNT);
                strcpy(newRHS[newCount++], temp);

                G[i].rhsCount = newCount;
                for (int j = 0; j < newCount; j++)
                    strcpy(G[i].rhs[j], newRHS[j]);

                G[prodCount++] = newP;
                break; 
            }
        }
    }
}


int main() {
    char line[100];

    printf("Enter grammar rules:\n");

    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strncmp(line, "DONE", 4) == 0)
            break;

        removeSpaces(line);
        parseProduction(line);
    }

    removeRecursion();
    printf("\nAfter Removing Left Recursion:\n");
    displayGrammar();

    removeFactor();
    printf("\nAfter Removing Left Factorisation:\n");
    displayGrammar();

    printf("\nFinal Grammar:\n");
    displayGrammar();

    return 0;
}
