/* Dans le fichier "syracuseInverse.c", écrivez un programme en C qui calcule l’arborescence de la
Conjecture Tchèque à partir de sa racine (1). Le programme principal crée un thread de calcul et lui
passe le premier élément d’une liste chainée contenant l’élément racine. Ce Thread crée l’élément
suivant de la liste chainée en multipliant le nombre valuereçu par deux, et si ce nombre moins un est
un multiple de trois, il crée un nouveau thread en lui passant le nouvelélément avec (value-1)/3 pour
calculer la nouvelle branche. Chaque thread qui crée lui-même des threads doit attendre que chacun
de ses fils se termine avant de finir son exécution. L’exploration de l’arborescence de la conjecture se
fait jusqu’à un degré level spécifié par l’utilisateur, et qui doit être stocké dans chaque élément de la
liste chainée. Ces éléments sont donc composés d’une valeur entière, d’un niveau d’exploration level,
et de deux élément suivant : un pair et parfois un impair (quand il existe). Commencez par écrire
l’arborescence sur un papier en partant de 1.  */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>


typedef struct SpecialThread {
    struct SpecialThread * nextThreadId;
    pthread_t myThreadId;
} SpecialThread;

typedef struct Thing {
    struct Thing * nextEven;
    struct Thing * nextOdd;
    int value;
    int levelsLeft;
} Thing;


void * sysracalcul(void * arg){
    
    SpecialThread * firstThread = NULL;
    SpecialThread * lastThread = NULL;
    Thing * parameters = (Thing *)arg;

    printf("Received Value : %d | Remaining Levels : %d\n", parameters->value, parameters->levelsLeft);
    while(parameters->levelsLeft != 0){
        printf("Creating next Even Node : %d * 2 = %d\n", parameters->value, parameters->value * 2);
        Thing * nextEven = (Thing *)malloc(sizeof(Thing));
        nextEven->value = parameters->value * 2;
        nextEven->nextEven = NULL;
        nextEven->nextOdd = NULL;
        parameters->nextEven = nextEven;
        nextEven->levelsLeft = parameters->levelsLeft - 1;
        if((parameters->value - 1) % 3 == 0 && (parameters->value - 1)/3 != 1 && (parameters->value) != 1){
            Thing * nextOdd = (Thing*)malloc(sizeof(Thing));
            nextOdd->value = (parameters->value - 1) / 3;
            nextOdd->levelsLeft = parameters->levelsLeft - 1;
            nextOdd->nextEven = NULL;
            nextOdd->nextOdd = NULL;
            parameters->nextOdd = nextOdd;
            printf("Launching Thread for Odd Node\n");
            SpecialThread * newThread = (SpecialThread*)malloc(sizeof(SpecialThread));
            newThread->nextThreadId = NULL;
            if(!lastThread){
                firstThread = newThread;
            } else {
                lastThread->nextThreadId = newThread;
            }
            lastThread = newThread;
            pthread_create(&lastThread->myThreadId, NULL, sysracalcul, (void*)nextOdd);
        }
        parameters = parameters->nextEven;
        printf("Exploring Next Node...\n");
    }

    printf("[COMPLETION] Branch Explored !\n");
    SpecialThread * currentThread = firstThread;
    if(currentThread){
        printf("[SYSTEM] Waiting for thread to finish working...\n");
        while(currentThread){
            pthread_join(currentThread->myThreadId, NULL);
            currentThread = currentThread->nextThreadId;
            printf("[SYSTEM] Thread Terminated !\n");
        }
    }

    return NULL;
}


int main(int argc, char * argv[]){
    
    pthread_t threadCal;
    Thing * root = (Thing*)malloc(sizeof(Thing));
    root->value = 1;
    root->levelsLeft = 7;
    root->nextEven = NULL;
    root->nextOdd = NULL;

    pthread_create(&threadCal, NULL, sysracalcul, (void *)root);

    pthread_join(threadCal, NULL);

    printf("All tasks are now finished, Syracuse successfully applied\n");
    
    return 0;
}