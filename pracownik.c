#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Uzycie: ./pracownik <stanowisko>\n");
        return 1;
    }

    printf("Pracownik stanowiska %s, PID = %d - zaczynam prace\n", argv[1], getpid());

    return 0;
}