
#define _POSIX_SOURCE    // Pour Cygwin sur Windows.

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>
//------------------------------------------------------------------------------
#define NB_ESSAIMEURS                       4
#define QUADRANT                         5000.0
#define ATTENTE_COURTE                      2
#define ATTENTE_MOYENNE                     5
#define CHANCES_REUSSITE                    5
#define NB_AJOUT                            5
//----------------------------------- Cible ------------------------------
typedef struct Cible Cible;
struct Cible{
    float x, y, z;
    Cible * next;
};
//------------------------------------ Oeuf ------------------------------------
typedef struct Oeuf Oeuf;
struct Oeuf{
    int numero;
    Oeuf * next;
};
//------------------------------------ Essaim ---------------------------------
typedef struct {
    Cible * listeCibles;
    Oeuf * listeOeufs;
    pthread_mutex_t accesListeCibles;
    pthread_mutex_t accesListeOeufs;
    pthread_cond_t plusDeCibles;
    pthread_cond_t nouvellesCiblesDisponibles;
    pthread_cond_t plusDOeufs;
    pthread_cond_t nouveauxOeufsDisponibles;
    int indexOeufs;
    int indexThreads;
}Essaim;
//------------------------------------ Tache de Thread ---------------------------------
typedef struct{
    Essaim * essaim;
    int numeroThread;
}TacheThread;
//------------------------------------- Prototypes -----------------------------
void setThreadColor(TacheThread * tacheThread); // Vous pouvez utiliser ces fonctions
void setColor(int color);			// Vous pouvez utiliser ces fonctions
//------------------------------------ Variables globales ----------------------
int doRun = 1;
//******************************************************************************
int getRandomInt(int intMin, int intMax){   //		     [ intMin ; intMax [
    return intMin + rand()%(intMax-intMin); // Vous pouvez utiliser ces fonctions
}
//******************************************************************************
float getRandomFloat(float floatMin, float floatMax){ // [ floatMin ; floatMax [
    return floatMin + ((float)rand())/RAND_MAX * (floatMax-floatMin); // Idem
}
//******************************************************************************
Cible * creerCible(){
    	Cible * cible = (Cible*)malloc(sizeof(Cible));
        if(!cible) return NULL;
        cible->x = getRandomFloat((-1) * QUADRANT, QUADRANT);
        cible->y = getRandomFloat((-1) * QUADRANT, QUADRANT);
        cible->z = getRandomFloat((-1) * QUADRANT, QUADRANT);
        cible->next = NULL;

        return cible;
}
//******************************************************************************
Oeuf * creerOeuf(Essaim * essaim){
        
        Oeuf * oeuf = (Oeuf*)malloc(sizeof(Oeuf));
        if(!oeuf) return NULL;
        oeuf->next = NULL;
        oeuf->numero = essaim->indexOeufs++;
        return oeuf;
}
//******************************************************************************
int ajouterOeufs(Essaim * essaim, int nb){
        int ajout = 0;
        for(int i = 0 ; i < nb ; i++){
            Oeuf * newOeuf = creerOeuf(essaim);
            if(!newOeuf) break;
            newOeuf->next = essaim->listeOeufs;
            essaim->listeOeufs = newOeuf;
            ajout++;
        }
        return ajout;
}
//******************************************************************************
int ajouterCibles(Essaim * essaim, int nb){
        int ajout = 0;
        for(int i = 0 ; i < nb ; i++){
            Cible * newCible = creerCible();
            if(!newCible) break;
            newCible->next = essaim->listeCibles;
            essaim->listeCibles = newCible;
            ajout++;
        }
        return ajout;
}
//******************************************************************************
Essaim * creerEssaimVide(){
        Essaim * essaim = (Essaim*)malloc(sizeof(Essaim));
        if(!essaim) return NULL;
        essaim->listeCibles = NULL;
        essaim->listeOeufs = NULL;
        pthread_mutex_init(&essaim->accesListeCibles, NULL);
        pthread_mutex_init(&essaim->accesListeOeufs, NULL);
        pthread_cond_init(&essaim->plusDeCibles, NULL);
        pthread_cond_init(&essaim->nouvellesCiblesDisponibles, NULL);
        pthread_cond_init(&essaim->plusDOeufs, NULL);
        pthread_cond_init(&essaim->nouveauxOeufsDisponibles, NULL);
        essaim->indexOeufs = 0;
        essaim->indexThreads = 0;

        return essaim;
}
//******************************************************************************
void libereEssaim(Essaim * essaim){
        Oeuf * Ocourant = essaim->listeOeufs;
        Oeuf * Onext;
        while(Ocourant){
            Onext = Ocourant->next;
            free(Ocourant);
            Ocourant = Onext;    
        }
        Cible * Ccourant = essaim->listeCibles;
        Cible * Cnext;
        while(Ccourant){
            Cnext = Ccourant->next;
            free(Ccourant);
            Ccourant = Cnext;    
        }

        pthread_mutex_destroy(&essaim->accesListeCibles);
        pthread_mutex_destroy(&essaim->accesListeOeufs);
        pthread_cond_destroy(&essaim->plusDeCibles);
        pthread_cond_destroy(&essaim->nouvellesCiblesDisponibles);
        pthread_cond_destroy(&essaim->plusDOeufs);
        pthread_cond_destroy(&essaim->nouveauxOeufsDisponibles);

        free(essaim);

        return;
}
//******************************************************************************
void * fonctionCouveuse(void * params){

    TacheThread * tacheThread = (TacheThread *)params;
    Essaim * essaim = tacheThread->essaim;
    while(doRun){
        pthread_mutex_lock(&essaim->accesListeOeufs);
        pthread_cond_wait(&essaim->plusDOeufs, &essaim->accesListeOeufs);

        if(!essaim->listeOeufs){

            int nb = getRandomInt(NB_AJOUT, 2 * NB_AJOUT + 1);
            ajouterOeufs(essaim, nb);
            pthread_cond_signal(&essaim->nouveauxOeufsDisponibles);

            setThreadColor(tacheThread);
            printf("  COUVEUSE (%d) : création de %d nouveaux oeufs. Notification du thread en attente.\n\033[0m", tacheThread->numeroThread, nb);  

        }

        pthread_mutex_unlock(&essaim->accesListeOeufs);

    }
    free(tacheThread);
    return NULL;
}
//******************************************************************************
void * fonctionStratege(void * params){

    TacheThread * tacheThread = (TacheThread *)params;
    Essaim * essaim = tacheThread->essaim;
    
    while(doRun){
        pthread_mutex_lock(&essaim->accesListeCibles);
        pthread_cond_wait(&essaim->plusDeCibles, &essaim->accesListeCibles);

        if(!essaim->listeCibles){
            int nb = getRandomInt(NB_AJOUT, 2 * NB_AJOUT + 1);
            ajouterCibles(essaim, nb);
            pthread_cond_signal(&essaim->nouvellesCiblesDisponibles);

            setThreadColor(tacheThread);
            printf("  STRATEGE (%d) : création de %d nouvelles cibles. Notification du thread en attente.\n\033[0m", tacheThread->numeroThread, nb);
        }

        pthread_mutex_unlock(&essaim->accesListeCibles);
    }

    free(tacheThread);
    return NULL;

}
//******************************************************************************
Oeuf * preleveOeuf(TacheThread * tacheThread){

	Essaim * essaim = tacheThread->essaim; 

    pthread_mutex_lock(&essaim->accesListeOeufs);

    while(!essaim->listeOeufs){
        setThreadColor(tacheThread);
	    printf(" ESSAIMEUR (%d) : plus d'oeufs ! Notification du thread Couveuse.\n\033[0m", tacheThread->numeroThread);
        pthread_cond_signal(&essaim->plusDOeufs);
        pthread_cond_wait(&essaim->nouveauxOeufsDisponibles, &essaim->accesListeOeufs);
    }

    Oeuf * chosenOne = essaim->listeOeufs;
    essaim->listeOeufs = essaim->listeOeufs->next;
    chosenOne->next = NULL;

    pthread_mutex_unlock(&essaim->accesListeOeufs);

    return chosenOne;
}
//******************************************************************************
Cible * preleveCible(TacheThread * tacheThread){

	Essaim * essaim = tacheThread->essaim; 

    pthread_mutex_lock(&essaim->accesListeCibles);

    while(!essaim->listeCibles){
        setThreadColor(tacheThread);
	    printf(" ESSAIMEUR (%d) : plus de Cibles ! Notification du thread Stratège.\n\033[0m", tacheThread->numeroThread);
        pthread_cond_signal(&essaim->plusDeCibles);
        pthread_cond_wait(&essaim->nouvellesCiblesDisponibles, &essaim->accesListeCibles);
    }

    Cible * chosenOne = essaim->listeCibles;
    essaim->listeCibles = essaim->listeCibles->next;
    chosenOne->next = NULL;

    pthread_mutex_unlock(&essaim->accesListeCibles);

    return chosenOne;
}
//******************************************************************************
int lanceOeufVersCible(Oeuf * oeuf, Cible * cible){
    printf("[ATTACK] Attacking ! Target : %f, %f, %f\n", cible->x,cible->y,cible->z);
    sleep(getRandomInt(ATTENTE_COURTE, ATTENTE_MOYENNE));

    int result = getRandomInt(0, CHANCES_REUSSITE - 1);
    return result;
}
//******************************************************************************
void * fonctionEssaimeur(void * params){
	/* A compléter */
	TacheThread * tacheThread = (TacheThread *)params;
    Essaim * essaim = tacheThread->essaim;
    Oeuf * chosenOeuf = NULL;;
    Cible * chosenCible = preleveCible(tacheThread);

    while(doRun){
        chosenOeuf = preleveOeuf(tacheThread);
        if(!chosenCible) chosenCible = preleverCible(tacheThread);
        int result = lanceOeufVersCible(chosenOeuf, chosenCible);
        if(result == 0){
            setThreadColor(tacheThread);
	        printf(" ESSAIMEUR (%d) : ECHEC de l'envoi de l'oeuf n°%d pour la cible (%6.2f, %6.2f, %6.2f). Nettoyage.\n\033[0m", tacheThread->numeroThread, chosenOeuf->numero, chosenCible->x, chosenCible->y, chosenCible->z); 
            free(chosenOeuf); chosenOeuf = NULL;
            
        } else {
            setThreadColor(tacheThread);
            printf(" ESSAIMEUR (%d) : oeuf n°%d envoyé vers sa cible (%6.2f, %6.2f, %6.2f). Nettoyage.\n\033[0m", tacheThread->numeroThread, chosenOeuf->numero, chosenCible->x, chosenCible->y, chosenCible->z);  
            free(chosenOeuf); free(chosenCible); chosenOeuf = NULL ; chosenCible = NULL;
        }
        sleep(getRandomInt(ATTENTE_COURTE, ATTENTE_MOYENNE));
    }	          

    pthread_cond_signal(&essaim->plusDOeufs);
    pthread_cond_signal(&essaim->plusDeCibles);

    if(chosenCible) free(chosenCible);
    free(tacheThread);
    return NULL;
}
//****************************************************************************** void *(*start_routine) (void *)
void creerThread(pthread_t * threadHandle, void *(*functionPointer)(void *), Essaim * essaim){
	/* A compléter */    
	
	// printf("\033[1;36m MAIN : Thread n°%d créé.\n\033[0m", );
	// printf("\033[1;31m MAIN : erreur à la création du Thread n°%d. FIN !\n\033[0m", );
}
//******************************************************************************
void stopHandler(int signum) {
    printf("\033[1;31m\n STOP HANDLER : Mise à zéro de 'doRun'.\n\n\033[0m");
    doRun = 0;        
}
//******************************************************************************
int main(int argc, char** argv) {
	signal(SIGINT, stopHandler);
    	printf("\033[1;34m\n\n            Université de la Polynésie Française\n");
	printf("       * Contrôle Continu Final de\033[1;31m Votre Nom \033[1;34m*\n");
	printf("      Systèmes d'Exploitation Niveau 2, L3 le 7/4/2021.\n");
	printf("\n             L'Attaque des Poulpes de l'Espace\033[0m\n");
	printf("\033[32m -----------------------------------------------------------------\033[0m\n");
	srand( time(NULL) % getpid() );
	
	/* A compléter */
	
	// printf("\033[1;36m POULPOPOLIS : création d'un Essaim vide.\n\033[0m");
	// printf("\033[1;36m POULPOPOLIS : création du Thread Couveuse :\n\033[0m");
	// printf("\033[1;36m POULPOPOLIS : création du Thread Stratege :\n\033[0m");
	// printf("\033[1;36m\n POULPOPOLIS : création de %d Threads Essaimeurs :\n\033[0m", NB_ESSAIMEURS);
	// printf("\033[1;36m POULPOPOLIS : mise en attente des Threads.\n\033[0m");
	// printf("\033[1;31m POULPOPOLIS : Fin du programme d'invasion.\n\033[0m");
    
	return (EXIT_SUCCESS);
}
//------------------------------------------------------------------------------
#define NB_COLORS_MODULO   13
#define COLOR_Black         0
#define COLOR_Red           1
#define COLOR_Bold_Red      2
#define COLOR_Green         3
#define COLOR_Bold_Green    4
#define COLOR_Yellow        5
#define COLOR_Bold_Yellow   6
#define COLOR_Blue          7
#define COLOR_Bold_Blue     8
#define COLOR_Magenta       9
#define COLOR_Bold_Magenta 10 
#define COLOR_Cyan         11 
#define COLOR_Bold_Cyan    12
void setThreadColor(TacheThread * tacheThread){
    setColor(tacheThread->numeroThread%NB_COLORS_MODULO);
}
// -----------------------------------------------------------------------------
void setColor(int color){
    switch(color){
        case COLOR_Black:
            printf("\033[0m");               break;
        case COLOR_Red:
            printf("\033[0;31m");            break;
        case COLOR_Bold_Red:
            printf("\033[1;31m");            break;
        case COLOR_Green:
            printf("\033[0;32m");            break;
        case COLOR_Bold_Green:
            printf("\033[1;32m");            break;
        case COLOR_Yellow:
            printf("\033[0;33m");            break;
        case COLOR_Bold_Yellow:
            printf("\033[01;33m");           break;
        case COLOR_Blue:
            printf("\033[0;34m");            break;
        case COLOR_Bold_Blue:
            printf("\033[1;34m");            break;
        case COLOR_Magenta:
            printf("\033[0;35m");            break;
        case COLOR_Bold_Magenta:
            printf("\033[1;35m");            break;
        case COLOR_Cyan:
            printf("\033[0;36m");            break;
        case COLOR_Bold_Cyan:
            printf("\033[1;36m");            break;
        default:
            printf("\033[0m");
    }
}
