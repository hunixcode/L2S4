// 1) Dans le fichier "laChenille.c", écrivez un programme en C qui déclare une liste chainée à
// partir d’une structure Job qui contient un pointeur vers un Job, un entier jobIndex indiquant
// le numéro de ‘Job’, et deux entiers a et b, le ‘Job’ à réaliser étant d’effectuer la somme des
// deux nombres (qui seront tirés au hasard) et de l’afficher à l’écran.
// 2) Créez une fonction createJob qui renvoie un pointeur sur un nouveau Job tiré au hasard
// (mais avec un numéro de Job qui suit ceux des jobs précédents).
// 3) Créez une fonction createJobs qui génère une liste chainée sur un nombre n de jobs
// passé en paramètre à la fonction et renvoie un pointeur sur le premier élément de la liste.
// 4) Créez une fonction de thread providerFunction qui fait passer un entier variable globale
// flag à 1 une fois qu’elle a entamé son exécution, puis qui attend se manière sécurisée d’être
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
#include <syscall.h>
#include <time.h>
#include <pthread.h>

#define NB_JOBS_REFILL 5
#define NB_WORKERS 4
#define SLEEP_TIME 3

typedef struct Job {
    struct Job * jobSuiv;
    int jobIndex;
    int a;
    int b;
} Job;

int flag = 0;
Job * jobList = NULL;
pthread_mutex_t jobMutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condEmpty = PTHREAD_COND_INITIALIZER;
pthread_cond_t condFilled = PTHREAD_COND_INITIALIZER;

Job * createJob(Job * jobs){
    Job * job = (Job*)malloc(sizeof(Job));
    job->a = rand() % 100;
    job->b = rand() % 100;
    job->jobSuiv = NULL;

    if(!jobs){
        job->jobIndex = 0;
        return job;
    }
    while(jobs->jobSuiv){
        jobs = jobs->jobSuiv;
    }
    job->jobIndex = jobs->jobIndex + 1;
    jobs->jobSuiv = job;
    return job;
}

Job * createJobs(int n){
    if(n <= 0) return NULL;
    Job * headJob = createJob(NULL);
    Job * currentJob = headJob;
    for(int i = 1 ; i < n ; ++i){
        printf("\nCreating Job...");
        currentJob = createJob(currentJob);
    }
    return headJob;
}

void * providerFunction(void * arg){
    pthread_mutex_lock(&jobMutex);
    flag = 1;
    pthread_mutex_unlock(&jobMutex);

    while(1){
        pthread_mutex_lock(&jobMutex);
        while(jobList != NULL){
            pthread_cond_wait(&condEmpty, &jobMutex);
        }
        int n = NB_JOBS_REFILL + rand() % (NB_JOBS_REFILL + 1);
        printf("\n[Provider] Refilling %d jobs...", n);
        jobList = createJobs(n);
        pthread_cond_broadcast(&condFilled);
        pthread_mutex_unlock(&jobMutex);
    }
    return NULL;
}

int main(int argc, char * argv[]){

    srand(time(NULL));
    


    

}