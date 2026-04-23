#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NB_PLATS 5

// Variable globale
int plats = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t dishReady = PTHREAD_COND_INITIALIZER;
pthread_cond_t dishTaken = PTHREAD_COND_INITIALIZER;

void * remy(void * arg){
    
    for(int i = 0 ; i < NB_PLATS ; i++){

        sleep(1);
        printf("[REMY] On cuisine : Plat[%d]!\n", i + 1);

        pthread_mutex_lock(&lock);
        while(plats != 0){
            printf("[REMY] Oh sheet, the comptoir is not vide, I have to attendre\n");
            pthread_cond_wait(&dishTaken, &lock);
        }
        plats = 1;
        pthread_cond_signal(&dishReady);
        printf("[REMY] The plat is Ready to be servir\n");

        pthread_mutex_unlock(&lock);
    }
    
    return NULL;
}

void * waiter(void * arg){
    
    for(int i = 0 ; i < NB_PLATS ; i++){
        pthread_mutex_lock(&lock);

        while(plats == 0){
            pthread_cond_wait(&dishReady, &lock);
        }

        pthread_cond_signal(&dishTaken);

        plats = 0;
        printf("[WAITER] I have pris the plat and I'm serving it maintenant.\n");

        pthread_mutex_unlock(&lock);
    }
    
    return NULL;
}

int main(int argc, char * argv[]){
    
    pthread_t tRemy, tWaiter;
    pthread_create(&tRemy, NULL, remy, NULL);
    pthread_create(&tWaiter, NULL, waiter, NULL);

    pthread_join(tRemy, NULL);
    pthread_join(tWaiter, NULL);

    printf("[MANAGER] Work done, super job les zamis");

    return 0;
}