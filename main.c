#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char firstName[50];
    char lastName[50];
    int points;
} Player;

typedef struct {
    char teamName[100];
    int nrPlayers;
    Player *players;
    double teamScore;
} Team;

// --- Structuri pentru Task 2 ---
typedef struct Node {
    Team team;
    struct Node *next;
} Node;

typedef struct Queue {
    Node *front, *rear;
} Queue;

// --- Structuri pentru Task 3 ---
typedef struct BSTNode {
    Team team;
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

// Functii de baza pentru Stiva
void push(Node **top, Team t) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->team = t;
    newNode->next = *top;
    *top = newNode;
}

Team pop(Node **top) {
    Node *temp = *top;
    Team t = temp->team;
    *top = (*top)->next;
    free(temp);
    return t;
}

// Functii de baza pentru Coada
void enQueue(Queue *q, Team t) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->team = t;
    newNode->next = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
        return;
    }
    q->rear->next = newNode;
    q->rear = newNode;
}

Team deQueue(Queue *q) {
    Node *temp = q->front;
    Team t = temp->team;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    free(temp);
    return t;
}

int getTargetSize(int n) {
    int p = 1;
    while (p * 2 <= n) p *= 2;
    return p;
}

void trim(char *str) {
    int len = strlen(str);
    while (len > 0 && (str[len - 1] == ' ' || str[len - 1] == '\r' || str[len - 1] == '\n' || str[len - 1] == '\t')) {
        str[--len] = '\0';
    }
}

// Creste punctajul fiecarui jucator si recalculeaza media
void updateScores(Team *t) {
    double sum = 0;
    for (int i = 0; i < t->nrPlayers; i++) {
        t->players[i].points += 1;
        sum += t->players[i].points;
    }
    t->teamScore = sum / t->nrPlayers;
}

// --- Functii pentru Task 3 ---
BSTNode* insertBST(BSTNode *root, Team t) {
    if (root == NULL) {
        BSTNode *newNode = (BSTNode *)malloc(sizeof(BSTNode));
        newNode->team = t;
        newNode->left = newNode->right = NULL;
        return newNode;
    }

    if (t.teamScore < root->team.teamScore) {
        root->left = insertBST(root->left, t);
    } else if (t.teamScore > root->team.teamScore) {
        root->right = insertBST(root->right, t);
    } else {
        // Daca scorurile sunt egale, ordonarea se face dupa nume, descrescator
        if (strcmp(t.teamName, root->team.teamName) < 0) {
            root->left = insertBST(root->left, t);
        } else {
            root->right = insertBST(root->right, t);
        }
    }
    return root;
}

// Parcurgere Inordine Inversa pentru ordine descrescatoare
void printBST(BSTNode *root, FILE *fileOut) {
    if (root != NULL) {
        printBST(root->right, fileOut);
        fprintf(fileOut, "%-34s-  %.2f\n", root->team.teamName, root->team.teamScore);
        printBST(root->left, fileOut);
    }
}

void freeBST(BSTNode *root) {
    if (root != NULL) {
        freeBST(root->left);
        freeBST(root->right);
        free(root);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 4) return 1;

    FILE *fileIn = fopen(argv[2], "r");
    FILE *cerIn = fopen(argv[1], "r");
    if (!fileIn) return 1;
    if(!cerIn) return 1;
    int task1, task2, task3;

    fscanf(cerIn, "%d %d %d", &task1, &task2, &task3);
    fclose(cerIn);

    int numTeams;
    fscanf(fileIn, "%d", &numTeams);
    Team *teams = (Team *)malloc(numTeams * sizeof(Team));

    for (int i = 0; i < numTeams; i++) {
        Team t;
        fscanf(fileIn, "%d", &t.nrPlayers);
        char buffer[100];
        fscanf(fileIn, " %[^\n]", buffer); 
        trim(buffer);
        strcpy(t.teamName, buffer);
        t.players = (Player *)malloc(t.nrPlayers * sizeof(Player));
        double sum = 0;
        for (int j = 0; j < t.nrPlayers; j++) {
            fscanf(fileIn, "%s %s %d", t.players[j].firstName, t.players[j].lastName, &t.players[j].points);
            sum += t.players[j].points;
        }
        t.teamScore = sum / t.nrPlayers;
        teams[numTeams - 1 - i] = t;
    }
    fclose(fileIn);

    // Reducere la putere a lui 2 (Task 1 final)
    int currentTeamsCount = numTeams;
    int targetSize = getTargetSize(numTeams);
    while (currentTeamsCount > targetSize) {
        int minIdx = 0;
        for (int i = 1; i < currentTeamsCount; i++) {
            if (teams[i].teamScore < teams[minIdx].teamScore) minIdx = i;
        }
        free(teams[minIdx].players);
        for (int i = minIdx; i < currentTeamsCount - 1; i++) teams[i] = teams[i + 1];
        currentTeamsCount--;
    }

    FILE *fileOut = fopen(argv[3], "w");
    // Afisare echipe ramase dupa Task 1
    if(task1) {
        for (int i = 0; i < currentTeamsCount; i++) {
           fprintf(fileOut, "%s\n", teams[i].teamName);
        }
    }
    
    // Alocam vectorul pentru top 8 in afara blocului if, ca sa fie accesibil si la Task 3
    Team *top8List = (Team *)malloc(8 * sizeof(Team));
    int hasTop8 = 0;

    // --- Task 2: Simularea Turneului ---
    // Rulam simularea daca este cerut Task 2 SAU Task 3 (deoarece T3 depinde de rezultatele din T2)
    if(task2 == 1 || task3 == 1) {
        Queue matchQueue = {NULL, NULL};
        Node *winnerStack = NULL;

        // Initializam coada cu echipele ramase
        for (int i = 0; i < currentTeamsCount; i++) {
            enQueue(&matchQueue, teams[i]);
        }

        int round = 1;
        while (currentTeamsCount > 1) {
            if (task2) fprintf(fileOut, "\n--- ROUND NO:%d\n", round);
            
            // Formam meciurile din coada
            int matchesInRound = currentTeamsCount / 2;
            for (int i = 0; i < matchesInRound; i++) {
                Team t1 = deQueue(&matchQueue);
                Team t2 = deQueue(&matchQueue);

                if (task2) fprintf(fileOut, "%-33s-%33s\n", t1.teamName, t2.teamName);

                if (t1.teamScore > t2.teamScore) {
                    updateScores(&t1);
                    push(&winnerStack, t1);
                } else {
                    updateScores(&t2);
                    push(&winnerStack, t2);
                }
            }

            if (task2) fprintf(fileOut, "\nWINNERS OF ROUND NO:%d\n", round);
            currentTeamsCount /= 2;

            // Daca am ajuns la 8 echipe, le salvam
            if (currentTeamsCount == 8) {
                Node *temp = winnerStack;
                for (int i = 0; i < 8; i++) {
                    top8List[i] = temp->team;
                    temp = temp->next;
                }
                hasTop8 = 1;
            }

            // Mutam castigatorii din stiva inapoi in coada
            Node *tempStack = winnerStack;
            while (tempStack != NULL) {
                if (task2) fprintf(fileOut, "%-34s-  %.2f\n", tempStack->team.teamName, tempStack->team.teamScore);
                enQueue(&matchQueue, pop(&winnerStack));
                tempStack = winnerStack;
            }
            round++;
        }
    }
    
    // --- Task 3: Arbore Binar de Cautare ---
    if (task3 == 1 && hasTop8 == 1) {
        fprintf(fileOut, "\nTOP 8 TEAMS:\n");
        BSTNode *root = NULL;
        
        // Cerinta 1: Crearea arborelui din cele 8 echipe
        for (int i = 0; i < 8; i++) {
            root = insertBST(root, top8List[i]);
        }
        
        // Cerinta 2: Parcurgerea si afisarea in ordine descrescatoare
        printBST(root, fileOut);
        
        // Eliberare memorie arbore
        freeBST(root);
    }
    
    // Curatare finala
    free(top8List);
    free(teams);
    fclose(fileOut);
    return 0;
}