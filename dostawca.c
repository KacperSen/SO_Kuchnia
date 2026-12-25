#include <stdio.h>
#include <unistd.h>
#include "logger.h"

int main(int argc, char *argv[])
{

    if (argc != 2)
    {
        printf("Uzycie: ./dostawca <numer>\n");
        return 1;
    }
    char nazwa[256];

    snprintf(nazwa, sizeof(nazwa), "Dostawca %s", argv[1]);
    loguj(nazwa, "Rozpoczynam prace");

    return 0;
}