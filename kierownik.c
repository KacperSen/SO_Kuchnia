#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <signal.h>
#include "logger.h"
#include "ipc.h"
#include "kuchnia.h"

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
// Wysyla podany sygnal do procesow z tablicy o indeksach od pierwszego do ostatniego wlacznie
// dzieci - tablica z procesami
// pierwszy - indeks pierwszego procesu
// ostatni - indeks ostatniego procesu
// sygnal - numer sygnalu
// nic nie zwraca
void wyslij_sygnal(pid_t dzieci[], int pierwszy, int ostatni, int sygnal)
{

    for (int i = pierwszy; i <= ostatni; i++)
    {

        if (kill(dzieci[i], sygnal) == -1)
        {
            perror("kill"); 
        }
    }
}

int main(void)
{

    char numer[16];
    char komunikat[128];
    char linia[32];
    int liczba_dzieci = 0;
    pid_t dzieci[9]; // 0-3 dostawcy, 4-6 pracownicy, 7 - generator, 8 - wydawka

    loguj("Kierownik", "Uruchamiam wszystkie procesy");

    int shm_id = utworz_pamiec(KLUCZ_MAGAZYN, sizeof(struct Magazyn));

    struct Magazyn *magazyn = dolacz_pamiec(shm_id);

    for (int i = 0; i < LICZBA_SKLADNIKOW; i++)
    {
        magazyn->ilosc[i] = 0;
    }
    
    magazyn->zajete = 0;

    magazyn->pojemnosc = POJEMNOSC_MAGAZYNU;

    int sem_id = utworz_semafory(KLUCZ_SEMAFORY, 1);

    ustaw_semafor(sem_id, SEM_MAGAZYN, 1);

    snprintf(komunikat, sizeof(komunikat), "Magazyn utworzony, pojemnosc %d", POJEMNOSC_MAGAZYNU);

    loguj("Kierownik", komunikat);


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
        if (fgets(linia, sizeof(linia), stdin) == NULL){

            printf("\n");
            loguj("Kierownik","Koniec wejscia (CTRL + D) - koncze symulacje");
            wyslij_sygnal(dzieci, 0, (liczba_dzieci - 1), SIGUSR1);
            break;
        }

        char *koniec;

        long wybor = strtol(linia, &koniec, 10);

        if (wybor < 0 || wybor > 4 || (*koniec != '\0' && *koniec != '\n') || koniec == linia)
        {

            printf("Nie mozesz dokonac tego wyboru \n");

            continue;
        }

        if (wybor == 0)
        {
            loguj("Kierownik", "Polecenie 0 - Koncze symulacje");
            wyslij_sygnal(dzieci, 0, (liczba_dzieci - 1), SIGUSR1);
            break;
        }
        else if(wybor == 1){
            loguj("Kierownik", "Polecenie 1 - Kuchnia konczy prace");
            wyslij_sygnal(dzieci, 4, 6, SIGUSR1);
        }
        else if(wybor == 2){
            loguj("Kierownik", "Polecenie 2 - Magazyn konczy prace");
        
        }
        else if(wybor == 3){
            loguj("Kierownik", "Polecenie 3 - Dostawcy koncza prace");
            wyslij_sygnal(dzieci, 0, 3, SIGUSR1);
        }
        else if(wybor == 4){
            loguj("Kierownik", "Polecenie 4 - Kuchnia i magazyn koncza prace");
            wyslij_sygnal(dzieci, 4, 6, SIGUSR1);
        }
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

    snprintf(komunikat, sizeof(komunikat), "Stan koncowy magazynu: bulek = %d, zajete = %d", magazyn->ilosc[BULKA], magazyn->zajete);
    loguj("Kierownik", komunikat);

    odlacz_pamiec(magazyn);

    usun_pamiec(shm_id);

    usun_semafory(sem_id);

    loguj("Kierownik", "Struktury IPC zostaly usuniete");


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