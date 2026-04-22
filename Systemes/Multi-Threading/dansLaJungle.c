/*  Dans le fichier "dansLaJungle.c", écrivez un programme en C qui crée 6 threads et leur passe à chacun
une chaine de caractère issue de la liste ci-après : «Le», «lion», «est», «mort», «ce», «soir». Chaque
thread est créé à partir d’une fonction print qui affiche la chaine de caractère reçue dans une boucle
infinie. */
#include <stdio.h>
#include <stdlib.h>
#include <syscall.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define N 6 /* nombre de thread à créer */

const char * Simbabwe[] =  {
    "Le",
    "Lion",
    "Est",
    "Mort",
    "Ce",
    "Soir"
};

void * print(void * arg){

    char * word = (char *)arg;
    
    while(1){
        int whichOneeee = rand() % 6;
        printf("[Thread] : %s\n", word);
        sleep(1);
    }

    return NULL;
    
}

int main(int argc, char * argv[]){
    
    //implement here

    pthread_t threads[N];
    for(int i = 0 ; i < N ; i++){
        printf("[SYSTEM]...Creating thread for : %s\n", Simbabwe[i]);
        pthread_create(&threads[i], NULL, print, (void *)Simbabwe[i]);
    }

    while(1){
        printf("[Main] : I'm still Alive !\n");
        sleep(5);
    }
    
    return 0;
}