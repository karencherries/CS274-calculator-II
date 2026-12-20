#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_STRING 33
#define MAX_STACK 5

typedef struct Level {
    int type;                       
    long longvalue;
    double doublevalue;
    char stringvalue[MAX_STRING];
    struct Level* next;
} Level;

Level* head = NULL;
int stackSize = 0;
FILE* logFile = NULL;


void logOnly(const char* text);
void logOutput(const char* text);
void displayError(char* msg);
int add(Level** head);
int subtract(Level** head);
int multiply(Level** head);
int divide(Level** head);
void rotate(Level** head);
int deleteTop(Level** head);
void displayStack(Level* head);

void logOnly(const char* text) {
    fprintf(logFile, "%s", text);
    fflush(logFile);
}



void logOutput(const char* text) {
    printf("%s", text);
    fprintf(logFile, "%s", text);
    fflush(logFile);
}


Level* push(Level* head, int type, long lval, double dval, char* sval) {
    Level* node = (Level*)malloc(sizeof(Level));
    
    node->type = type;
    node->longvalue = lval;
    node->doublevalue = dval;
    
    if (sval != NULL) {
        strncpy(node->stringvalue, sval, MAX_STRING - 1);
        node->stringvalue[MAX_STRING - 1] = '\0';
    } else {
        node->stringvalue[0] = '\0';
    }
    
    node->next = head;  
    

    if (stackSize >= MAX_STACK) {
        Level* curr = node;
        while (curr->next != NULL && curr->next->next != NULL) {
            curr = curr->next;
        }
        if (curr->next != NULL) {
            free(curr->next);
            curr->next = NULL;
        }
        stackSize = MAX_STACK;
    }
    
    return node;  
}



Level* pop(Level* head) {
    if (head == NULL) {
        displayError("Insufficient Arguments");
        return NULL;
    }
    
    Level* temp = head;
    head = head->next;
    free(temp);
    stackSize--;
    return head;
}

void displayStack(Level* head) {
    if (head == NULL) {
        logOutput("Empty Stack\n");
        return;
    }
    

    int levelCount = 0;
    Level* curr = head;
    while (curr != NULL) {
        levelCount++;
        curr = curr->next;
    }
    
  
    Level** levels = (Level**)malloc(levelCount * sizeof(Level*));
    curr = head;
    for (int i = 0; i < levelCount; i++) {
        levels[i] = curr;
        curr = curr->next;
    }
    
    // Print from highest level to level 1 
    char buffer[256];
    for (int i = levelCount - 1; i >= 0; i--) {
        int displayLevel = i + 1;
        Level* node = levels[i];
        
        if (node->type == 0) {
            sprintf(buffer, "%d: %ld\n", displayLevel, node->longvalue);
            logOutput(buffer);
        } else if (node->type == 1) {
        
            sprintf(buffer, "%d: %g\n", displayLevel, node->doublevalue);
            logOutput(buffer);
        } else {
            sprintf(buffer, "%d: %s\n", displayLevel, node->stringvalue);
            logOutput(buffer);
        }
    }
    
    free(levels);
}

int isValid(char* input) {
    int len = strlen(input);
    
    if (len < 1 || len > 32)
        return 0;
    
    int hasDecimal = 0;
    int decimalCount = 0;
    
    for (int i = 0; i < len; i++) {
        char c = input[i];
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || 
              c == ' ' || c == '-' || c == '.')) {
            return 0;
        }
        

        if (c == '.') {
            decimalCount++;
            hasDecimal = 1;
        }
        if (c == '-' && i != 0) {
         
            return 0;
        }
    }
    
    if (decimalCount > 1) {
        return 0;
    }
    
    return 1;
}

int getType(char* input) {
    char* endptr;
    
    strtol(input, &endptr, 10);
    if (*endptr == '\0')
        return 0;
    
    int decimalCount = 0;
    int hasDigit = 0;
    int hasDecimal = 0;
    
    for (int i = 0; input[i] != '\0'; i++) {
        char c = input[i];
        if (c == '.') {
            decimalCount++;
            hasDecimal = 1;
        } else if (c >= '0' && c <= '9') {
            hasDigit = 1;
        } else if (c == '-' && i == 0) {
         
            continue;
        } else {
          
            return 2;
        }
    }
    
    if (hasDecimal && decimalCount == 1 && hasDigit) {
        strtod(input, &endptr);
        if (*endptr == '\0')
            return 1;
    }
    
    return 2;
}

void displayError(char* msg) {
    char buffer[256];
    sprintf(buffer, "%s\n", msg);
    logOutput(buffer);
}

int add(Level** head) {
    if (stackSize < 2) {
        displayError("Insufficient Arguments");
        return 1;
    }
    
    Level* level1 = *head;
    Level* level2 = (*head)->next;
    
  
    if (level1->type == 2 || level2->type == 2) {
        char str1[MAX_STRING] = "";
        char str2[MAX_STRING] = "";
        
        if (level1->type == 2) strcpy(str1, level1->stringvalue);
        else if (level1->type == 0) sprintf(str1, "%ld", level1->longvalue);
        else sprintf(str1, "%g", level1->doublevalue);
        
        if (level2->type == 2) strcpy(str2, level2->stringvalue);
        else if (level2->type == 0) sprintf(str2, "%ld", level2->longvalue);
        else sprintf(str2, "%g", level2->doublevalue);
        
        *head = pop(*head);
        *head = pop(*head);
        
        char result[MAX_STRING];
        snprintf(result, MAX_STRING, "%s%s", str2, str1);
        *head = push(*head, 2, 0, 0.0, result);
        stackSize++;
    } else {
    
        double result;
        int resultType;
        
        double val1 = (level1->type == 0) ? (double)level1->longvalue : level1->doublevalue;
        double val2 = (level2->type == 0) ? (double)level2->longvalue : level2->doublevalue;
        
        result = val1 + val2;
        resultType = (level1->type == 1 || level2->type == 1) ? 1 : 0;
        
        *head = pop(*head);
        *head = pop(*head);
        
        if (resultType == 0) {
            *head = push(*head, 0, (long)result, 0.0, NULL);
        } else {
            *head = push(*head, 1, 0, result, NULL);
        }
        stackSize++;
    }
    return 0;
}

int subtract(Level** head) {
    if (stackSize < 2) {
        displayError("Insufficient Arguments");
        return 1;
    }
    
    Level* level1 = *head;
    Level* level2 = (*head)->next;
    
    if (level1->type == 2 || level2->type == 2) {
        displayError("Bad Arguments");
        return 2;
    }
    
    double val1 = (level1->type == 0) ? (double)level1->longvalue : level1->doublevalue;
    double val2 = (level2->type == 0) ? (double)level2->longvalue : level2->doublevalue;
    double result = val2 - val1;
    int resultType = (level1->type == 1 || level2->type == 1) ? 1 : 0;
    
    *head = pop(*head);
    *head = pop(*head);
    
    if (resultType == 0) {
        *head = push(*head, 0, (long)result, 0.0, NULL);
    } else {
        *head = push(*head, 1, 0, result, NULL);
    }
    stackSize++;
    return 0;
}

int multiply(Level** head) {
    if (stackSize < 2) {
        displayError("Insufficient Arguments");
        return 0;
    }
    
    Level* level1 = *head;
    Level* level2 = (*head)->next;
    
    if (level1->type == 2 || level2->type == 2) {
        displayError("Bad Arguments");
        return 0;
    }
    
    double val1 = (level1->type == 0) ? (double)level1->longvalue : level1->doublevalue;
    double val2 = (level2->type == 0) ? (double)level2->longvalue : level2->doublevalue;
    double result = val1 * val2;
    int resultType = (level1->type == 1 || level2->type == 1) ? 1 : 0;
    
    *head = pop(*head);
    *head = pop(*head);
    
    if (resultType == 0) {
        *head = push(*head, 0, (long)result, 0.0, NULL);
    } else {
        *head = push(*head, 1, 0, result, NULL);
    }
    stackSize++;
    return 0;
}

int divide(Level** head) {
    if (stackSize < 2) {
        displayError("Insufficient Arguments");
        return 1;
    }
    
    Level* level1 = *head;
    Level* level2 = (*head)->next;
    
    if (level1->type == 2 || level2->type == 2) {
        displayError("Bad Arguments");
        return 2;
    }
    
    double val1 = (level1->type == 0) ? (double)level1->longvalue : level1->doublevalue;
    double val2 = (level2->type == 0) ? (double)level2->longvalue : level2->doublevalue;
    
    if (val1 == 0) {
        displayError("Cannot divide by zero");
        return 1;
    }
    
    double result = val2 / val1;
    int resultType = (level1->type == 1 || level2->type == 1) ? 1 : 0;
    
    *head = pop(*head);
    *head = pop(*head);
    
    if (resultType == 0) {
        *head = push(*head, 0, (long)result, 0.0, NULL);
    } else {
        *head = push(*head, 1, 0, result, NULL);
    }
    stackSize++;
    return 0;
}

void rotate(Level** head) {
    if (stackSize < 2) {
        displayError("Insufficient Arguments");
        return;
    }
    
    Level* curr = *head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    
    Level* lastNode = curr;
    
    if (stackSize > 1) {
        curr = *head;
        while (curr->next != lastNode) {
            curr = curr->next;
        }
        curr->next = NULL;
    }
    
    lastNode->next = *head;
    *head = lastNode;
}

int deleteTop(Level** head) {
    if (stackSize == 0) {
        displayError("Insufficient Arguments");
        return 1;
    }
    *head = pop(*head);
    return 0;
}


int main() {
    char input[MAX_STRING];
    int running = 1;
    int shouldDisplayStack = 1;
    
    logFile = fopen("prog5_log.txt", "w");
    if (logFile == NULL) {
        printf("Error: Cannot open log file\n");
        return 1;
    }
    
    while (running) {
        if (shouldDisplayStack) {
            displayStack(head);
        }
        logOutput("# ");
        
        if (fgets(input, MAX_STRING, stdin) == NULL) {
            break;
        }
        
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        
        logOnly(input);
        logOnly("\n");
        
        if (strlen(input) == 0) {
            shouldDisplayStack = 0;
            continue;
        }
        
        shouldDisplayStack = 1;
        
        if (strlen(input) == 1) {
            char c = input[0];
          
            if (c >= '0' && c <= '9') {
               
                int type = getType(input);
                if (type == 0) {
                    long val = strtol(input, NULL, 10);
                    head = push(head, 0, val, 0.0, NULL);
                    if (stackSize < MAX_STACK) {
                        stackSize++;
                    }
                }
            } else {
              
                switch (c) {
                    case '+': {
                        int result = add(&head);
                        if (result == 1) {
                            shouldDisplayStack = 0;
                            displayStack(head);
                        }
                        break;
                    }
                    case '-': {
                        int result = subtract(&head);
                        if (result == 1) shouldDisplayStack = 0;
                        break;
                    }
                    case '*': multiply(&head); break;
                    case '/': {
                        int result = divide(&head);
                        if (result == 1) shouldDisplayStack = 0;
                        break;
                    }
                    case 'r': rotate(&head); break;
                    case 'd': {
                        int result = deleteTop(&head);
                        if (result == 1) {
                            shouldDisplayStack = 0;
                            displayStack(head);
                        }
                        break;
                    }
                    case 'q': running = 0; break;
                    default: 
                        displayError("Bad Input");
                }
            }
        } else {
            if (!isValid(input)) {
                displayError("Bad Input");
                continue;
            }
            
            int type = getType(input);
            if (type == 0) {
                long val = strtol(input, NULL, 10);
                head = push(head, 0, val, 0.0, NULL);
                if (stackSize < MAX_STACK) {
                    stackSize++;
                }
            } else if (type == 1) {
                double val = strtod(input, NULL);
                head = push(head, 1, 0, val, NULL);
                if (stackSize < MAX_STACK) {
                    stackSize++;
                }
            } else {
                head = push(head, 2, 0, 0.0, input);
                if (stackSize < MAX_STACK) {
                    stackSize++;
                }
            }
        }
    }
    
    fclose(logFile);
    return 0;
}
