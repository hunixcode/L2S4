#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define LEN 3

const char * phrases[] = {
    "Vent frais",
    "Vent du matin",
    "Vent au sommet des grands pins"
};

void * print(void * arg) {
    srand(time(NULL));

    while (1) {
        int result = rand() % 3;
        printf("%s\n", phrases[result]);
        sleep(1);
    }

    return NULL;
}

int main(int argc, char * argv[]) {

    pthread_t threads[LEN]; /* Associe le tableau de LEN élément thread */

    for (int i = 0; i < LEN; i++) {
        pthread_create(&threads[i], NULL, print, NULL); /* créer le pthread selon le thread du tableau */
    }

    while (1) {
        sleep(5);
    }

    return 0;
}
