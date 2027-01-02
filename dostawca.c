#include <stdio.h>
#include <unistd.h>
#include "logger.h"
#include <fcntl.h>  // open i flagi O_...
#include <string.h>
#include <signal.h>
#include "ipc.h"
#include "kuchnia.h"



volatile sig_atomic_t koniec = 0;

void obsluga(int sig)
{
    if (sig == SIGUSR1)
    {
        koniec = 1;
    }
}

int main(int argc, char *argv[])
{

    struct sigaction sa;
    sa.sa_handler = obsluga;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGUSR1, &sa, NULL) == -1)
    {
        perror("sigaction");
        return 1;
    }

    if (argc != 2)
    {
        printf("Uzycie: ./dostawca <numer>\n");
        return 1;
    }


    int shm_id = utworz_pamiec(KLUCZ_MAGAZYN, sizeof(struct Magazyn));

    struct Magazyn *magazyn = dolacz_pamiec(shm_id);

    int sem_id = utworz_semafory(KLUCZ_SEMAFORY, 1);


    char nazwa[256];

    snprintf(nazwa, sizeof(nazwa), "Dostawca %s", argv[1]);
    loguj(nazwa, "Rozpoczynam prace");


    sem_P(sem_id, SEM_MAGAZYN);

    magazyn->ilosc[BULKA]++;
    magazyn->zajete++;

    int ile_bulek = magazyn->ilosc[BULKA];

    sem_V(sem_id, SEM_MAGAZYN);

    char buf[128];
    snprintf(buf, sizeof(buf), "Dostarczylem bullke, w magazynie znajduja sie %d bulki", ile_bulek);
    loguj(nazwa, buf);

    while (koniec == 0)
    {
        pause();
    }


    loguj(nazwa, "Koncze prace (polecenie kierownika)");

    odlacz_pamiec(magazyn);
    
    return 0;
}