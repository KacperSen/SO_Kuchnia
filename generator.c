#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc != 1) {
        printf("Uzycie: ./generator\n");
        return 1;
    }

    printf("Generator zamowien, PID = %d - zaczynam prace\n", getpid());

    return 0;
}