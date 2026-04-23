// 1) Dans le fichier "laChenille.c", écrivez un programme en C qui déclare une liste chainée à
// partir d’une structure Job qui contient un pointeur vers un Job, un entier jobIndex indiquant
// le numéro de ‘Job’, et deux entiers a et b, le ‘Job’ à réaliser étant d’effectuer la somme des
// deux nombres (qui seront tirés au hasard) et de l’afficher à l’écran.

// 2) Créez une fonction createJob qui renvoie un pointeur sur un nouveau Job tiré au hasard
// (mais avec un numéro de Job qui suit ceux des jobs précédents).

// 3) Créez une fonction createJobs qui génère une liste chainée sur un nombre n de jobs
// passé en paramètre à la fonction et renvoie un pointeur sur le premier élément de la liste.

// 4) Créez une fonction de thread providerFunction qui fait passer un entier variable globale
// flag à 1 une fois qu’elle a entamé son exécution, puis qui attend de manière sécurisée d’être
// notifiée de l’absence de jobs à traiter, et qui, quand notifiée rajoute un nombre de jobs à la
// liste compris entre NB_JOBS_REFILL et 2xNB_JOBS_REFILL.

// 5) Créez une fonction de thread workerFunction qui prend de manière sécurisée le
// prochain job de la liste ; si aucun job n’est disponible, elle notifie le provider et attend d’être
// notifiée de la présence de jobs dans la liste. Après avoir effectué et être sortie de sa section
// critique, elle effectue le travail du job et attend pendant un temps compris entre 1 secondes
// et 1+SLEEP_TIME secondes avant de recommencer.

// 6) Créez un programme principal (main) qui initialise les différente structures et variables
// nécessaires (toutes ne sont pas décrites dans l’énoncé) à l’exécution du programme, puis crée
// un thread à partir de la fonction providerFunction ; puis le main attend que le flag, initialement
// à zéro, passe à 1 pour commencer à générer un nombre NB_WORKERS de threads basés sur
// la fonction workerFunction ; enfin, pour la forme, le programme principal attend la fin de
// l’exécution des threads worker puis du provider.


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>


#define RANGE 500
#define NB_JOBS_REFILL 3
#define NB_WORKERS 4
#define SLEEP_TIME 2

typedef struct Job {
    struct Job * nextJob;
    int jobIndex;
    int a;
    int b;
} Job;

void * providerFunction(void * arg);
Job * createJob(Job * headJob);
Job * createJobs(int n);
void * workerFunction(void * arg);

Job * jobList = NULL;
int flag = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t listEmpty = PTHREAD_COND_INITIALIZER;
pthread_cond_t listFilled = PTHREAD_COND_INITIALIZER;
pthread_cond_t flagCond = PTHREAD_COND_INITIALIZER;

int main(int argc, char * argv[]){
    
    srand(time(NULL));

    pthread_t providerThread;
    pthread_t workerThreads[NB_WORKERS];

    pthread_create(&providerThread, NULL, providerFunction, NULL);

    pthread_mutex_lock(&lock);
    while(!flag){
        pthread_cond_wait(&flagCond, &lock);
    }
    pthread_mutex_unlock(&lock);
    
    for(int i = 0 ; i < NB_WORKERS ; i++){
        pthread_create(&workerThreads[i], NULL, workerFunction, NULL);
    }

    for(int i = 0 ; i < NB_WORKERS ; i++){
        pthread_join(workerThreads[i], NULL);
    }
    pthread_join(providerThread, NULL);

    return 0;
}
// 6) Créez un programme principal (main) qui initialise les différente structures et variables
// nécessaires (toutes ne sont pas décrites dans l’énoncé) à l’exécution du programme, puis crée
// un thread à partir de la fonction providerFunction ; puis le main attend que le flag, initialement
// à zéro, passe à 1 pour commencer à générer un nombre NB_WORKERS de threads basés sur
// la fonction workerFunction ; enfin, pour la forme, le programme principal attend la fin de
// l’exécution des threads worker puis du provider.

// Function Declaration

Job * createJob(Job * headJob){ // un peu louche le nom mais tkt  

    printf("[SYSTEM] Creation d'un job...\n");
    Job * newJob = (Job*)malloc(sizeof(Job));
    if(!newJob){
        printf("[SYSTEM] Oups je crois t'as bousillé ta mémoire frrot\n");
        return NULL;
    }

    newJob->nextJob = NULL;
    newJob->a = rand() % RANGE;
    newJob->b = rand() % RANGE;

    if(!headJob){
        printf("[SYSTEM] Aucun job précédent, index = 0\n");
        newJob->jobIndex = 0;
        return newJob;
    } 

    Job * elpointer = headJob;
    while(elpointer->nextJob){
        elpointer = elpointer->nextJob;
    }
    newJob->jobIndex = elpointer->jobIndex + 1;
    
    return newJob;
}
Job * createJobs(int n){
    
    if(n <= 0){
        printf("[SYSTEM] %d is not a valid length for a linked list, t'es un peu bête\n",n);
        return NULL;
    }

    Job * headJob = createJob(NULL);
    Job * current = headJob;
    printf("[SYSTEM] Starting Job creation list for n = %d\n", n);
    for(int i = 0 ; i < n-1 ; i++){

        Job * newJob = createJob(current);
        current->nextJob = newJob;
        current = current->nextJob;
        printf("[SYSTEM] Job n = %d created !\n", i + 1);
    
    }

    printf("[SYSTEM] %d jobs were created !\n", n);
    
    return headJob;
}
void * providerFunction(void * arg){
    pthread_mutex_lock(&lock);
    flag = 1;
    pthread_cond_signal(&flagCond);
    pthread_mutex_unlock(&lock);
    while(1){
        pthread_mutex_lock(&lock);

        while(jobList != NULL){
            pthread_cond_wait(&listEmpty, &lock);
        }

        int n = NB_JOBS_REFILL + rand() % (NB_JOBS_REFILL + 1);
        jobList = createJobs(n);

        pthread_cond_broadcast(&listFilled);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}
void * workerFunction(void * arg){
    while(1){
        pthread_mutex_lock(&lock);
        while(jobList == NULL){
            pthread_cond_signal(&listEmpty);
            pthread_cond_wait(&listFilled, &lock);
        }

        Job * myJob = jobList;
        jobList = jobList->nextJob;

        pthread_mutex_unlock(&lock);
    
        printf("[WORKER] Job %d : %d + %d = %d\n", myJob->jobIndex, myJob->a, myJob->b, myJob->a + myJob->b);
        free(myJob);

        sleep(1 + rand() % (SLEEP_TIME + 1));
    }
    return NULL;
}