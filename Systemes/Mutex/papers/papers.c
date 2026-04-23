#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define NB_PAPERS_REFILL 5
#define NB_EMPLOYEES 3

typedef struct Paper{
    struct Paper * nextPaper;
    int paperIndex;
} Paper;


Paper * paperStack = NULL;
int clockIn = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t stackEmpty = PTHREAD_COND_INITIALIZER;
pthread_cond_t stackFilled = PTHREAD_COND_INITIALIZER;
pthread_cond_t clockInCond = PTHREAD_COND_INITIALIZER;


Paper * createPaper(Paper * headPaper){
    
    Paper * newPaper = (Paper*)malloc(sizeof(Paper));
    if(!newPaper) return NULL;

    newPaper->nextPaper = NULL;

    if(!headPaper){
        newPaper->paperIndex = 0;
        return newPaper;
    }

    Paper * pin = headPaper;
    while(pin->nextPaper){
        pin = pin->nextPaper;
    }

    newPaper->paperIndex = pin->paperIndex + 1;
    
    return newPaper;
}
Paper * createStack(int n){
    
    if(n <= 0) return NULL;

    Paper * stackHead = NULL;
    Paper * pin = NULL;
    for(int i = 0 ; i < n ; i++){
        if(i == 0){
            stackHead = createPaper(NULL);
            pin = stackHead;
        } else {
            pin->nextPaper = createPaper(pin);
            pin = pin->nextPaper;
        }
    }
    
    return stackHead;
}
void * managerFunction(void * arg){
    
    pthread_mutex_lock(&mutex);
    clockIn = 1;
    pthread_cond_signal(&clockInCond);
    pthread_mutex_unlock(&mutex);

    while(1){
        pthread_mutex_lock(&mutex);
        while(paperStack){
            pthread_cond_wait(&stackEmpty, &mutex);
        }

        int n = NB_PAPERS_REFILL + rand() % (NB_PAPERS_REFILL + 1);
        paperStack = createStack(n);

        pthread_cond_broadcast(&stackFilled);
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}
void * employeeFunction(void * arg){
    
    while(1){
        pthread_mutex_lock(&mutex);

        while(!paperStack){
            pthread_cond_signal(&stackEmpty);
            pthread_cond_wait(&stackFilled, &mutex);
        }

        Paper * workingOnIt = paperStack;
        paperStack = paperStack->nextPaper;

        pthread_mutex_unlock(&mutex);

        printf("[WORKER] working on paper %d\n", workingOnIt->paperIndex);
        sleep(1);
        printf("[WORKER] Done\n");
        free(workingOnIt);
        sleep(5);

    }
    
    return NULL;
}



int main(int argc, char * argv[]){

    srand(time(NULL));

    pthread_t manager;
    pthread_t employees[NB_EMPLOYEES];

    pthread_create(&manager, NULL, managerFunction, NULL);

    pthread_mutex_lock(&mutex);
    while(clockIn == 0){
        pthread_cond_wait(&clockInCond, &mutex);
    }
    pthread_mutex_unlock(&mutex);

    for(int i = 0 ; i < NB_EMPLOYEES ; i++){
        pthread_create(&employees[i], NULL, employeeFunction, NULL);
    }
    for(int i = 0 ; i < NB_EMPLOYEES ; i++){
        pthread_join(employees[i], NULL);
    }

    pthread_join(manager, NULL);

    return 0;
}