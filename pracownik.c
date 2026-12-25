#include <stdio.h>
#include <unistd.h>
#include "logger.h"
#include <signal.h>
#include <string.h>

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
        printf("Uzycie: ./pracownik <stanowisko>\n");
        return 1;
    }

    char nazwa[256];

    snprintf(nazwa, sizeof(nazwa), "Pracownik stanowiska %s", argv[1]);
    loguj(nazwa, "Rozpoczynam prace");

    while (koniec == 0)
    {
        pause();
    }

    loguj(nazwa, "Koncze prace (polecenie kierownika)");

    return 0;
}