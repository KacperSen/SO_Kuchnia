#include <stdio.h>
#include <unistd.h>
#include "logger.h"
#include <fcntl.h>  // open i flagi O_...
#include <string.h>
#include <signal.h>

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

    char nazwa[256];

    snprintf(nazwa, sizeof(nazwa), "Dostawca %s", argv[1]);
    loguj(nazwa, "Rozpoczynam prace");


    while (koniec == 0)
    {
        pause();
    }


    loguj(nazwa, "Koncze prace (polecenie kierownika)");
    
    return 0;
}