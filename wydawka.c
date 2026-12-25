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

    if (argc != 1)
    {
        printf("Uzycie: ./wydawka\n");
        return 1;
    }

    loguj("Wydawka", "Rozpoczynam prace");

    while (koniec == 0)
    {
        pause();
    }

    loguj("Wydawka", "Koncze prace (polecenie kierownika)");

    return 0;
}