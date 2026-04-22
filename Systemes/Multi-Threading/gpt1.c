/* Écris un programme en C qui :
alloue dynamiquement un tableau de taille n contenant les entiers de 1 à n
découpe ce tableau en k segments de taille équivalente
crée k threads avec pthread
chaque thread reçoit :
un pointeur vers le tableau
un indice de début start
un indice de fin end
chaque thread calcule la somme partielle des éléments entre start et end
chaque thread retourne son résultat (via pthread_exit ou une variable partagée protégée)
le thread principal récupère les résultats avec pthread_join
le programme calcule ensuite :
la somme totale via les threads
la somme totale via une boucle simple
compare les deux résultats pour vérifier la cohérence
Contraintes :
utilise une structure pour passer les arguments aux threads
évite les data races (mutex si nécessaire)
mesure le temps d’exécution des deux méthodes (multi-thread vs séquentiel)
Objectif implicite : comprendre la découpe du travail, la synchronisation, et le coût réel du parallélisme en C. */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N 100
#define K 4

typedef struct PerfectSphere {
    int * pointerTab;
    int start;
    int end;
    int slices;
    int * result;
} PerfectSphere;

void * dismantle(void * arg){
    
    printf("[THREAD] Casting Dismantle CT\n");
    sleep(1);

    PerfectSphere * limitless = (PerfectSphere*)arg;

    printf("Start : %d\n", limitless->start);
    printf("End : %d\n", limitless->end);

    for(int i = limitless->start ; i < limitless->end ; i++){
        *(limitless->result) += limitless->pointerTab[i];
    }

    limitless->start = limitless->end;
    limitless->end += limitless->slices;
    
    return NULL;
}

void filltab(int * tab){
    
    for(int i = 0 ; i < N ; i++){
        tab[i] = i + 1;
    }
    
    return;
}

int dummySum(int tab[N]){
    int result = 0;
    for(int i = 0 ; i < N ; i++){
        result += tab[i];
    }
    return result;
}

int main(int argc, char * argv[]){
    
    // implement here
    int slices = N / K;
    int * intTab = (int*)malloc(N * sizeof(int));
    filltab(intTab);

    int * totalThread = (int*)malloc(sizeof(int));
    *totalThread = 0;
    PerfectSphere * infoThread = (PerfectSphere*)malloc(sizeof(PerfectSphere));
    infoThread->pointerTab = intTab;
    infoThread->result = totalThread;
    infoThread->slices = slices;
    
    pthread_t threads[K];
    for(int i = 0 ; i < K ; i++){
        printf("[SYSTEM] Creating New Thread...\n");

        if(infoThread->start == 0){
            infoThread->start = 0;
            infoThread->end = slices;
        }
        
        pthread_create(&threads[i], NULL, dismantle, (void *)infoThread);
        pthread_join(threads[i], NULL);

        printf("[SYSTEM] Thread terminated\n");
    }

    printf("[SYSTEM] All threads are done working !\n");
    sleep(1);
    printf("[SYSTEM] Fetching Result...\n");
    sleep(5);
    printf("[SYSTEM] Total thread : %d\n", *totalThread);
    printf("[SYSTEM] Total dummy sum : %d\n", dummySum(intTab));

    return 0;
}