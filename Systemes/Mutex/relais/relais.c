#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

int depart = 0;  // 0 = pas parti, 1 = le signal est donné

pthread_mutex_t laMain = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t  filled = PTHREAD_COND_INITIALIZER;

void* coureur(void* arg) {
    printf("[Coureur] Prêt dans les starting-blocks, j'attends le signal...\n");

    // TODO 1 : prendre le mutex
    pthread_mutex_lock(&laMain);
    // TODO 2 : tant que depart == 0, attendre sur la cond
    while(depart == 0){
        pthread_cond_wait(&filled, &laMain);
    }
    // TODO 3 : libérer le mutex
    pthread_mutex_unlock(&laMain);

    printf("[Coureur] GO ! Je cours !\n");
    return NULL;
}

void* starter(void* arg) {
    sleep(2);  // il prend son temps pour vérifier que tout le monde est prêt

    // TODO 4 : prendre le mutex
    pthread_mutex_lock(&laMain);
    // TODO 5 : passer depart à 1
    depart = 1;
    // TODO 6 : signaler la cond
    pthread_cond_signal(&filled);
    // TODO 7 : libérer le mutex
    pthread_mutex_unlock(&laMain);

    printf("[Starter] PAN ! (signal donné)\n");
    return NULL;
}

int main() {
    pthread_t tCoureur, tStarter;

    pthread_create(&tCoureur, NULL, coureur, NULL);
    pthread_create(&tStarter, NULL, starter, NULL);

    pthread_join(tCoureur, NULL);
    pthread_join(tStarter, NULL);

    return 0;
}
