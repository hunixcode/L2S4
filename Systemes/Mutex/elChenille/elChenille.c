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
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define RANGE 100
#define NB_JOBS_REFILL 5
#define SLEEP_TIME 5
#define NB_WORKERS 5

typedef struct Job {
    struct Job * nextJob;
    int jobIndex;
    int a;
    int b;
}Job;


int flag = 0;
Job * jobList = NULL; 
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t emptyList = PTHREAD_COND_INITIALIZER;
pthread_cond_t filledList = PTHREAD_COND_INITIALIZER;
pthread_cond_t flagUp = PTHREAD_COND_INITIALIZER;


Job * createJob(Job * headJob){
    
    Job * newJob = (Job*)malloc(sizeof(Job));
    if(!newJob) return NULL;
    
    newJob->nextJob = NULL;
    newJob->a = rand() % RANGE + 1;
    newJob->b = rand() % RANGE + 1;
    
    if(!headJob){
        newJob->jobIndex = 0;
        return newJob;
    }

    Job * elPointeur = headJob;
    while(elPointeur->nextJob){
        elPointeur = elPointeur->nextJob;
    }

    newJob->jobIndex = elPointeur->jobIndex + 1;
    
    return newJob;
}
Job * createJobs(int n){
    
    if(n <= 0){
        printf("[Warning - SYSTEM] 'n' variable for createJobs must be positive or 0, no jobs created\n");
        return NULL;
    }
    Job * headJob = NULL;
    Job * elPointeur = NULL;
    for(int i = 0 ; i < n ; i++){
        if(i == 0){
            headJob = createJob(NULL);
            elPointeur = headJob;
        } else {
            elPointeur->nextJob = createJob(elPointeur);
            elPointeur = elPointeur->nextJob;
        }
    }
    
    return headJob;
}
void * providerFunction(void * arg){
    
    pthread_mutex_lock(&mutex);
    flag = 1;
    pthread_cond_signal(&flagUp);
    pthread_mutex_unlock(&mutex);
    while(1){
        pthread_mutex_lock(&mutex);

        while(jobList){
            pthread_cond_wait(&emptyList, &mutex);
        }

        int n = NB_JOBS_REFILL + rand() % (NB_JOBS_REFILL + 1);
        jobList = createJobs(n);
        
        pthread_cond_broadcast(&filledList);
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}
void * workerFunction(void * arg){
    while(1){
        pthread_mutex_lock(&mutex);
        while(!jobList){
            pthread_cond_signal(&emptyList);
            pthread_cond_wait(&filledList, &mutex);
        }
        Job * actualJob = jobList;
        jobList = jobList->nextJob;
        pthread_mutex_unlock(&mutex);
    
        // Outside la zone critique

        printf("[WORKER] Job %d : %d + %d = %d\n", actualJob->jobIndex, actualJob->a, actualJob->b, actualJob->a + actualJob->b);
        free(actualJob);
        sleep(1 + rand() % (SLEEP_TIME + 1));

    }
    return NULL;
}



// Main FUnction


int main(int argc, char * argv[]){
    
    srand(time(NULL));

    pthread_t providerThread;
    pthread_t workerThreads[NB_WORKERS];

    pthread_create(&providerThread, NULL, providerFunction, NULL);
    pthread_mutex_lock(&mutex);
    while(flag == 0){
        pthread_cond_wait(&flagUp, &mutex);
    }
    pthread_mutex_unlock(&mutex);

    for(int i = 0 ; i < NB_WORKERS ; i++){
        pthread_create(&workerThreads[i], NULL, workerFunction, NULL);
    }
    for(int i = 0 ; i < NB_WORKERS ; i++){
        pthread_join(workerThreads[i], NULL);
    }

    pthread_join(providerThread, NULL);
    
    return 0;
}