#include <stdio.h>
#include <unistd.h>
#include "logger.h"

int main(int argc, char *argv[]) {
    if (argc != 1) {
        printf("Uzycie: ./generator\n");
        return 1;
    }

    loguj("Generator", "Rozpoczynam prace");
    return 0;
}