#include<stdio.h>
#include<string.h>
#include<ctype.h>

#define MAX_PROD 20
#define MAX_ALT 10
#define MAX_LEN 100

typedef struct {
    char lhs;
    char rhs[MAX_ALT][MAX_LEN];
    int rhsCount;
} Production;

Production G[MAX_PROD];
int prodCount = 0;

char leftAssocOps[] = {'+', '-', '*', '/'};
char rightAssocOps[] = {'^'};
int leftAssocCount = 4;
int rightAssocCount = 1;

void removeSpaces(char *s) {
    int i, j = 0;
    for (i = 0; s[i]; i++)
        if (!isspace(s[i]))
            s[j++] = s[i];
    s[j] = '\0';
}

int isLeftAssocOp(char c) {
    for (int i = 0; i < leftAssocCount; i++)
        if (leftAssocOps[i] == c) return 1;
    return 0;
}

int isRightAssocOp(char c) {
    for (int i = 0; i < rightAssocCount; i++)
        if (rightAssocOps[i] == c) return 1;
    return 0;
}

int isOperator(char c) {
    return isLeftAssocOp(c) || isRightAssocOp(c);
}

void parseProduction(char *line) {
    char *arrow = strstr(line, "->");
    if (!arrow) return;
    
    G[prodCount].lhs = line[0];
    G[prodCount].rhsCount = 0;

    char lineCopy[MAX_LEN];
    strcpy(lineCopy, line);
    
    arrow = strstr(lineCopy, "->");
    char *token = strtok(arrow + 2, "|");
    while (token && G[prodCount].rhsCount < MAX_ALT) {
        strcpy(G[prodCount].rhs[G[prodCount].rhsCount++], token);
        token = strtok(NULL, "|");
    }
    prodCount++;
}

void displayGrammar() {
    for (int i = 0; i < prodCount; i++) {
        printf("%c -> ", G[i].lhs);
        for (int j = 0; j < G[i].rhsCount; j++) {
            printf("%s", G[i].rhs[j]);
            if (j != G[i].rhsCount - 1) printf(" | ");
        }
        printf("\n");
    }
}

int rule1() {
    for (int i = 0; i < prodCount; i++) {
        int hasLeftRecursionWithOp = 0;
        int hasRightRecursionWithOp = 0;
        char detectedOp = '\0';
        
        for (int j = 0; j < G[i].rhsCount; j++) {
            char *rhs = G[i].rhs[j];
            int len = strlen(rhs);
            
            if (len > 0 && rhs[0] == G[i].lhs) {
                for (int k = 1; k < len; k++) {
                    if (isLeftAssocOp(rhs[k])) {
                        hasLeftRecursionWithOp = 1;
                        detectedOp = rhs[k];
                        break;
                    }
                }
            } 
            
            if (len > 0 && rhs[len-1] == G[i].lhs) {
                for (int k = len - 2; k >= 0; k--) {
                    if (isLeftAssocOp(rhs[k])) {
                        hasRightRecursionWithOp = 1;
                        detectedOp = rhs[k];
                        break;
                    }
                }
            }
        }
        
        if (hasLeftRecursionWithOp && hasRightRecursionWithOp) {
            printf("\nAmbiguity DETECTED by Rule 1 (Left Associativity Conflict):\n");
            printf("LHS: %c\n", G[i].lhs);
            printf("Operator '%c' has conflicting recursion:\n", detectedOp);
            printf("  - Left recursive: %c op ... (correct for left associativity)\n", G[i].lhs);
            printf("  - Right recursive: ... op %c (incorrect - creates ambiguity)\n", G[i].lhs);
            return 1;
        }
        
        int allAltsRightRec = 0;
        int hasAnyLeftRec = hasLeftRecursionWithOp;
        int hasAnyRightRec = 0;
        
        for (int j = 0; j < G[i].rhsCount; j++) {
            char *rhs = G[i].rhs[j];
            int len = strlen(rhs);
            
            if (len > 0 && rhs[len-1] == G[i].lhs) {
                hasAnyRightRec = 1;
                for (int k = 0; k < len; k++) {
                    if (isLeftAssocOp(rhs[k])) {
                        allAltsRightRec = 1;
                        detectedOp = rhs[k];
                        break;
                    }
                }
            }
        }
        
        if (allAltsRightRec && !hasAnyLeftRec) {
            printf("\nAmbiguity DETECTED by Rule 1 (Incorrect Left Recursion):\n");
            printf("LHS: %c\n", G[i].lhs);
            printf("Operator '%c' uses right recursion with left-associative operator:\n", detectedOp);
            printf("Left-associative operators require LEFT recursion to avoid ambiguity\n");
            return 1;
        }
    }
    return 0;
}

int rule2() {
    for (int i = 0; i < prodCount; i++) {
        int hasLeftRecursionWithOp = 0;
        int hasRightRecursionWithOp = 0;
        char detectedOp = '\0';
        
        for (int j = 0; j < G[i].rhsCount; j++) {
            char *rhs = G[i].rhs[j];
            int len = strlen(rhs);
            
            if (len > 0 && rhs[0] == G[i].lhs) {
                for (int k = 1; k < len; k++) {
                    if (isRightAssocOp(rhs[k])) {
                        hasLeftRecursionWithOp = 1;
                        detectedOp = rhs[k];
                        break;
                    }
                }
            }
            
            if (len > 0 && rhs[len-1] == G[i].lhs) {
                for (int k = len - 2; k >= 0; k--) {
                    if (isRightAssocOp(rhs[k])) {
                        hasRightRecursionWithOp = 1;
                        detectedOp = rhs[k];
                        break;
                    }
                }
            }
        }
        
        if (hasLeftRecursionWithOp && hasRightRecursionWithOp) {
            printf("\nAmbiguity DETECTED by Rule 2 (Right Associativity Conflict):\n");
            printf("LHS: %c\n", G[i].lhs);
            printf("Operator '%c' has conflicting recursion:\n", detectedOp);
            printf("  - Left recursive: %c op ... (incorrect - creates ambiguity)\n", G[i].lhs);
            printf("  - Right recursive: ... op %c (correct for right associativity)\n", G[i].lhs);
            return 1;
        }
        
        int allAltsLeftRec = 0;
        int hasAnyRightRec = hasRightRecursionWithOp;
        int hasAnyLeftRec = 0;
        
        for (int j = 0; j < G[i].rhsCount; j++) {
            char *rhs = G[i].rhs[j];
            int len = strlen(rhs);
            
            if (len > 0 && rhs[0] == G[i].lhs) {
                hasAnyLeftRec = 1;
                for (int k = 1; k < len; k++) {
                    if (isRightAssocOp(rhs[k])) {
                        allAltsLeftRec = 1;
                        detectedOp = rhs[k];
                        break;
                    }
                }
            }
        }
        
        if (allAltsLeftRec && !hasAnyRightRec) {
            printf("\nAmbiguity DETECTED by Rule 2 (Incorrect Right Recursion):\n");
            printf("LHS: %c\n", G[i].lhs);
            printf("Operator '%c' uses left recursion with right-associative operator:\n", detectedOp);
            printf("Right-associative operators require RIGHT recursion to avoid ambiguity\n");
            return 1;
        }
    }
    return 0;
}

int rule3() {
    for (int i = 0; i < prodCount; i++) {
        int hasLowPriority = 0; 
        int hasMidPriority = 0; 
        int hasHighPriority = 0;
        char lowOps[10] = {0};
        char midOps[10] = {0};
        char highOps[10] = {0};
        int hasOpWithLHS = 0;  
        int hasSamePriorityAmbiguity = 0;
        
        for (int j = 0; j < G[i].rhsCount; j++) {
            char *rhs = G[i].rhs[j];
            for (int k = 0; rhs[k]; k++) {
                if (rhs[k] == '+' || rhs[k] == '-') {
                    hasLowPriority = 1;
                    if (!strchr(lowOps, rhs[k])) {
                        int len = strlen(lowOps);
                        lowOps[len] = rhs[k];
                        lowOps[len+1] = '\0';
                    }
                    if (rhs[0] == G[i].lhs && rhs[strlen(rhs)-1] == G[i].lhs) {
                        hasOpWithLHS = 1;
                    }
                }
                if (rhs[k] == '*' || rhs[k] == '/') {
                    hasMidPriority = 1;
                    if (!strchr(midOps, rhs[k])) {
                        int len = strlen(midOps);
                        midOps[len] = rhs[k];
                        midOps[len+1] = '\0';
                    }
                    if (rhs[0] == G[i].lhs && rhs[strlen(rhs)-1] == G[i].lhs) {
                        hasOpWithLHS = 1;
                    }
                }
                if (rhs[k] == '^') {
                    hasHighPriority = 1;
                    if (!strchr(highOps, rhs[k])) {
                        int len = strlen(highOps);
                        highOps[len] = rhs[k];
                        highOps[len+1] = '\0';
                    }
                    if (rhs[0] == G[i].lhs && rhs[strlen(rhs)-1] == G[i].lhs) {
                        hasOpWithLHS = 1;
                    }
                }
            }
        }
        
        int priorityCount = (hasLowPriority ? 1 : 0) + (hasMidPriority ? 1 : 0) + (hasHighPriority ? 1 : 0);
        
        if (priorityCount > 1) {
            printf("\nAmbiguity DETECTED by Rule 3 (Multiple Operator Priorities):\n");
            printf("LHS: %c\n", G[i].lhs);
            printf("Multiple operator priorities mixed in same rule:\n");
            if (hasLowPriority) printf("  - Low priority (apply last): %s\n", lowOps);
            if (hasMidPriority) printf("  - Medium priority: %s\n", midOps);
            if (hasHighPriority) printf("  - High priority (apply first): %s\n", highOps);
            
            printf("\nSuggested Corrected Grammar (applying precedence):\n");
            
            char baseNT = G[i].lhs;
            char midNT, highNT;
            
            if (baseNT == 'E') {
                midNT = 'T';
                highNT = 'F';
            } else {
                midNT = baseNT + 1;
                highNT = baseNT + 2;
            }
            
            if (hasLowPriority) {
                printf("%c -> %c", baseNT, baseNT);
                for (int k = 0; lowOps[k]; k++) printf(" %c", lowOps[k]);
                printf(" %c | %c\n", midNT, midNT);
            }
            
            if (hasMidPriority) {
                printf("%c -> %c", midNT, midNT);
                for (int k = 0; midOps[k]; k++) printf(" %c", midOps[k]);
                printf(" %c | %c\n", highNT, highNT);
            }
            
            printf("%c -> (%c) | id\n", highNT, baseNT);
            
            return 1;
        }
        else if (priorityCount == 1 && hasOpWithLHS) {
            char *ops = (hasLowPriority) ? lowOps : (hasMidPriority) ? midOps : highOps;
            printf("\nAmbiguity DETECTED by Rule 3 (Same Priority Operator with Direct Recursion):\n");
            printf("LHS: %c\n", G[i].lhs);
            printf("Operators appear in direct recursion form (");
            for (int k = 0; ops[k]; k++) {
                if (k > 0) printf(" | ");
                printf("%c op %c", G[i].lhs, ops[k]);
                printf("%c", G[i].lhs);
            }
            printf("):\n");
            printf("Terminals must be factored into separate non-terminal to resolve ambiguity.\n");
            
            printf("\nSuggested Corrected Grammar:\n");
            
            char baseNT = G[i].lhs;
            char nextNT = (baseNT == 'E') ? 'T' : baseNT + 1;
            
            printf("%c -> %c", baseNT, baseNT);
            for (int k = 0; ops[k]; k++) printf(" %c", ops[k]);
            printf(" %c | %c\n", nextNT, nextNT);
            printf("%c -> (%c) | id\n", nextNT, baseNT);
            
            return 1;
        }
    }
    return 0;
}

int rule4() {
    for (int i = 0; i < prodCount; i++) {
        for (int j = 0; j < G[i].rhsCount; j++) {
            char *rhs = G[i].rhs[j];
            
            int hasPlus = strchr(rhs, '+') != NULL;
            int hasMinus = strchr(rhs, '-') != NULL;
            int hasMul = strchr(rhs, '*') != NULL;
            int hasDiv = strchr(rhs, '/') != NULL;
            int hasPower = strchr(rhs, '^') != NULL;
            
            int leftOpCount = 0;
            if (hasPlus) leftOpCount++;
            if (hasMinus) leftOpCount++;
            if (hasMul) leftOpCount++;
            if (hasDiv) leftOpCount++;
            
            if (leftOpCount > 1) {
                printf("\nAmbiguity DETECTED by Rule 4 (Same Priority Mixing):\n");
                printf("LHS: %c\n", G[i].lhs);
                printf("Production: %c -> %s\n", G[i].lhs, rhs);
                printf("Multiple operators of same priority should not appear in same rule alternative\n");
                printf("They must be separated to ensure correct evaluation order\n");
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    char line[MAX_LEN];

    printf("Enter grammar rules (use -> for arrow, | for alternatives, type DONE to finish):\n");
    printf("Example: E -> E + T | E - T | T\n");
    
    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strncmp(line, "DONE", 4) == 0) break;
        removeSpaces(line);
        if (strlen(line) > 0) {
            parseProduction(line);
        }
    }

    printf("\n========== Input Grammar ==========\n");
    displayGrammar();

    printf("\n========== Testing for Ambiguity ==========\n");
    
    if (rule3()) {
        printf("\n-> Grammar needs fixing to resolve operator precedence ambiguity\n");
        return 0;
    }
    
    if (rule1()) {
        printf("\n-> Grammar needs fixing to resolve left-associativity ambiguity\n");
        return 0;
    }
    
    if (rule2()) {
        printf("\n-> Grammar needs fixing to resolve right-associativity ambiguity\n");
        return 0;
    }
    
    if (rule4()) {
        printf("\n-> Grammar needs fixing to resolve same-priority operator ambiguity\n");
        return 0;
    }

    printf("\nNo ambiguities detected! Grammar is unambiguous.\n");
    return 0;
}
