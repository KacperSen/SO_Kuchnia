#include <stdio.h>
#include <unistd.h>
#include "logger.h"

int main(int argc, char *argv[])
{
    if (argc != 1)
    {
        printf("Uzycie: ./wydawka\n");
        return 1;
    }

    loguj("Wydawka", "Rozpoczynam prace");

    return 0;
}