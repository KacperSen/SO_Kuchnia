#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>


// Tworzy proces potomny i uruchamia w nim podany program.
// program  - sciezka do programu, np. "./dostawca"
// argument - napis przekazany jako argv[1] albo NULL, gdy program nie przyjmuje argumentow
// Zwraca PID utworzonego dziecka.
pid_t uruchom(char *program, char *argument)
{
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        execl(program, program, argument, NULL);
        perror("execl");
        exit(1);       
    }

    return pid;          
}


int main(void)
{

        char numer[16];

    for (int i = 0; i < 4; i++) {
        snprintf(numer, sizeof(numer), "%d", i + 1);
        uruchom("./dostawca", numer);
    }

      for (int i = 0; i < 3; i++) {
        snprintf(numer, sizeof(numer), "%d", i + 1);
        uruchom("./pracownik", numer);
    }

    uruchom("./generator", NULL);
    uruchom("./wydawka", NULL);

    for (int y = 0; y < 9; y++){

        int status;

        pid_t zakonczony = wait(&status);

        if (zakonczony == -1){
            perror("wait");
            continue;
        }

        printf("Kierownik: proces PID %ld zakonczyl prace z kodem %d\n", (long)zakonczony, WEXITSTATUS(status));

    }


    printf("Kierownik: wszystkie procesy zakonczyly prace\n");

    return 0;
}