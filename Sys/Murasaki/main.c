// Créer 3 threads différents, le principe est simple, un thread génère un bleue, un autre
// le rouge, si la masse renvoyer de chacune est égale la fonction murasaki pourra alors fonctionner
// et une masse imaginaire d'une puissance incalculable seras engendré

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <syscall.h>
#include <pthread.h>
#include <time.h>

#define PCE 1
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define RESET   "\033[0m"

typedef struct Murasaki {
    int aoMass;
    int akaMass;
} Murasaki;

void * ao(void * chant){

    srand(time(NULL));
    Murasaki * ct = (Murasaki*)chant;

    printf("Phase...\n");sleep(1);
    printf("Twilight...\n");sleep(1);
    printf("Eyes Of Wisdom...\n");sleep(2);

    printf(BLUE"\nAo\n"RESET);

    ct->aoMass = rand() % PCE;

    printf("\n(Blue mass : %d)\n",ct->aoMass);
    sleep(3);

    return NULL;
}

void * aka(void * chant){

    Murasaki * ct = (Murasaki*)chant;

    printf("\nPhase...\n");sleep(1);
    printf("Paramita...\n");sleep(1);
    printf("Pillars Of Light...\n");sleep(2);

    printf(RED"\nAka\n"RESET);

    ct->akaMass = (-1)*(rand() % PCE);

    printf("\n(Red mass : %d)\n",ct->akaMass);
    sleep(3);

    return NULL;
}

void * murasaki(void * chant){
    
    Murasaki * ct = (Murasaki*)chant;

    if((ct->aoMass + ct->akaMass) != 0){
        printf("\nHollow Purple Didn't Work...\n");
        return NULL;
    }
    printf("\nNine Ropes...\n");
    sleep(2);
    printf("Polarized Light...\n");
    sleep(2);
    printf("Crow and Declaration...\n");
    sleep(2);
    printf("Between Front And Back...\n");
    sleep(4);
    printf("Kyoshiki..\n");
    sleep(1);
    printf("Murasaki\n");
    
    return NULL;
}

int main(int argc, char * argv[]){
    
    Murasaki * hollowPurple = (Murasaki*)malloc(sizeof(Murasaki));
    if(!hollowPurple){
        printf("Not Enough Cursed Energy....(MallocError)\n");
        return 1;
    }

    printf("In the Ultimate Fight Between\nThe Strongest In History\nvs\nThe Strongest Of Today\n\n");
    sleep(3);
    printf("...Gojo unleashes the checkmate move that would stop the rampage of the king of curses...");
    printf("\n\nThe Hollow Purple\n\n");sleep(3);
    
    pthread_t chants[3];
    pthread_create(&chants[0], NULL, ao, (void*)hollowPurple);
    pthread_join(chants[0], NULL);
    pthread_create(&chants[1], NULL, aka, (void*)hollowPurple);
    pthread_join(chants[1], NULL);
    pthread_create(&chants[2], NULL, murasaki, (void*)hollowPurple);
    pthread_join(chants[2], NULL);

    free(hollowPurple);

    return 0;
}