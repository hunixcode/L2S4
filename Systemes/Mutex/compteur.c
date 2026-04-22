#include <stdio.h>
#include <pthread.h>

#define NB_THREADS 4
#define NB_INCREMENTS 1000000

int compteur = 0; /* C'est la ressource qui doit être partagé */
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void* incrementer(void* arg) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < NB_INCREMENTS; i++) {
        compteur++;
    }
    pthread_mutex_unlock(&lock);
    return NULL;
}

int main() {
    pthread_t threads[NB_THREADS];

    for (int i = 0; i < NB_THREADS; i++) {
        pthread_create(&threads[i], NULL, incrementer, NULL);
    }

    for (int i = 0; i < NB_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Compteur final : %d\n", compteur);
    printf("Valeur attendue : %d\n", NB_THREADS * NB_INCREMENTS);

    return 0;
}
