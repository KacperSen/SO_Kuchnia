#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(void)
{

    for (int i = 0; i < 4; i++)
    {

        pid_t pid = fork();

        if (pid == -1)
        {
            perror("fork");
            exit(1);
        }

        else if (pid == 0)
        {

            char numer[16];
            snprintf(numer, sizeof(numer), "%d", i+1);

            char *args[] = {"dostawca", numer, NULL};
            execv("./dostawca", args);
            perror("execv");
            exit(1);
        }
    }

    for (int y = 0; y < 4; y++){

        int status;

        pid_t zakonczony = wait(&status);

        if (zakonczony == -1){
            perror("wait");
            continue;
        }

        printf("Kierownik: dostawca PID %ld zakonczyl prace z kodem %d\n", (long)zakonczony, WEXITSTATUS(status));

    }


    printf("Kierownik: wszyscy dostawcy zakonczyli prace\n");

    return 0;
}