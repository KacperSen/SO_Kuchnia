#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include "logger.h"

// Tworzy proces potomny i uruchamia w nim podany program.
// program  - sciezka do programu, np. "./dostawca"
// argument - napis przekazany jako argv[1] albo NULL, gdy program nie przyjmuje argumentow
// Zwraca PID utworzonego dziecka.
pid_t uruchom(char *program, char *argument)
{
    pid_t pid = fork();

    if (pid == -1)
    {
        perror("fork");
        exit(1);
    }

    if (pid == 0)
    {
        execl(program, program, argument, NULL);
        perror("execl");
        exit(1);
    }

    return pid;
}

int main(void)
{

    char numer[16];
    char komunikat[128];
    char linia[32];
    int liczba_dzieci = 0;
    pid_t dzieci[9];

    loguj("Kierownik", "Uruchamiam wszystkie procesy");

    for (int i = 0; i < 4; i++)
    {
        snprintf(numer, sizeof(numer), "%d", i + 1);
        dzieci[liczba_dzieci++] = uruchom("./dostawca", numer);
    }

    for (int i = 0; i < 3; i++)
    {
        snprintf(numer, sizeof(numer), "%d", i + 1);
        dzieci[liczba_dzieci++] = uruchom("./pracownik", numer);
    }

    dzieci[liczba_dzieci++] = uruchom("./generator", NULL);
    dzieci[liczba_dzieci++] = uruchom("./wydawka", NULL);

    while (1)
    {
        printf("1 - kuchnia konczy prace\n");
        printf("2 - magazyn konczy prace\n");
        printf("3 - dostawcy koncza prace\n");
        printf("4 - kuchnia i magazyn koncza prace\n");
        printf("0 - koniec symulacji\n");
        printf("Wybierz: ");
        fgets(linia, sizeof(linia), stdin);

        char *koniec;

        long wybor = strtol(linia, &koniec, 10);

        if (wybor < 0 || wybor > 4 || (*koniec != '\0' && *koniec != '\n') || koniec == linia) {

            printf("Nie mozesz dokonac tego wyboru \n");

            continue;
        }

        if (wybor == 0){
            loguj("Kierownik", "Koncze symulacje");
            break;
        }


        printf("Wpis jest dobry, wybrano: %ld\n", wybor);
    }

    for (int y = 0; y < liczba_dzieci; y++)
    {

        int status;

        pid_t zakonczony = wait(&status);

        if (zakonczony == -1)
        {
            perror("wait");
            continue;
        }

        snprintf(komunikat, sizeof(komunikat), "Proces PID %ld zakonczyl prace z kodem %d", (long)zakonczony, WEXITSTATUS(status));
        loguj("Kierownik", komunikat);
    }

    snprintf(komunikat, sizeof(komunikat), "Lista wszystkich uruchomionych PID-ow (%d):", liczba_dzieci);
    loguj("Kierownik", komunikat);

    for (int i = 0; i < liczba_dzieci; i++)
    {
        snprintf(komunikat, sizeof(komunikat), "Dziecko [%d]: PID %ld", i, (long)dzieci[i]);
        loguj("Kierownik", komunikat);
    }

    loguj("Kierownik", "Wszystkie procesy zakonczyly prace");

    return 0;
}