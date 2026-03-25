/*  Dans le fichier "integrator.c", écrivez un programme en C qui crée un tableau dynamique de taille n
des n premiers entiers naturels dans l'ordre croissant (par exemple n = 5000000). Le programme crée
ensuite nb thread (par exemple nb=5)en leur passant comme argument une structure contenant le
pointeur sur le tableau d'entiers, et deux nombres entiers start et end. Chaque thread est basé sur une
fonction qui calcule la somme des nombres dans le tableau entre les start et end, et renvoie la valeur
calculée au programme principal. Faites ensuite la somme des réponses des différents threads, et
comparez la avec la somme obtenue en la calculant directement sur tout le tableau dans le 'main'.  */
#include <stdio.h>
#include <stdlib.h>
#include <syscall.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define N 5000000
#define NB 5

typedef struct Interval {
    int *tab;
    int start;
    int end;
} Interval;

void * somme(void * arg) {
    Interval *myInterval = (Interval *)arg;

    long *result = malloc(sizeof(long));
    *result = 0;
    for (int i = myInterval->start; i < myInterval->end; i++) {
        *result += myInterval->tab[i];
    }

    printf("[THREAD] start=%d end=%d total=%ld\n", myInterval->start, myInterval->end, *result);

    return result;
}

int main(int argc, char *argv[]) {

    int *tab = (int *)malloc(N * sizeof(int));
    for (int i = 0; i < N; i++) {
        tab[i] = i;
    }

    /* Calcul direct dans le main */
    long somme_directe = 0;
    for (int i = 0; i < N; i++) {
        somme_directe += tab[i];
    }

    /* Création des NB threads avec leurs intervalles */
    pthread_t threads[NB];
    Interval *intervals[NB];
    int chunk = N / NB;

    for (int j = 0; j < NB; j++) {
        intervals[j] = malloc(sizeof(Interval));
        intervals[j]->tab = tab;
        intervals[j]->start = j * chunk;
        intervals[j]->end = (j == NB - 1) ? N : (j + 1) * chunk;
        pthread_create(&threads[j], NULL, somme, (void *)intervals[j]);
    }

    /* Récupération des résultats et somme totale */
    long somme_threads = 0;
    for (int j = 0; j < NB; j++) {
        long *result;
        pthread_join(threads[j], (void **)&result);
        somme_threads += *result;
        free(result);
        free(intervals[j]);
    }

    /* Comparaison */
    printf("\nSomme directe  : %ld\n", somme_directe);
    printf("Somme threads  : %ld\n", somme_threads);
    printf("Égales         : %s\n", somme_directe == somme_threads ? "OUI" : "NON");

    free(tab);
    return 0;
}
