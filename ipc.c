#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include "ipc.h"

void sem_V(int sem_id, int nr)
{
    struct sembuf operacja;
    operacja.sem_num = nr;
    operacja.sem_op = +1;
    operacja.sem_flg = SEM_UNDO;

    if (semop(sem_id, &operacja, 1) == -1)
    {
        perror("semop V");
        exit(1);
    }
}

void sem_P(int sem_id, int nr)
{
    struct sembuf operacja;
    operacja.sem_num = nr;
    operacja.sem_op = -1;
    operacja.sem_flg = SEM_UNDO;

    int wynik;
    do
    {
        wynik = semop(sem_id, &operacja, 1);
    } while (wynik == -1 && errno == EINTR);

    if (wynik == -1)
    {
        perror("semop P");
        exit(1);
    }
}

int utworz_pamiec(char litera, size_t rozmiar)
{

    key_t klucz = ftok(".", litera);

    if (klucz == -1)
    {
        perror("ftok");
        exit(1);
    }

    int shm_id = shmget(klucz, rozmiar, IPC_CREAT | 0600);

    if (shm_id == -1)
    {
        perror("shmget");
        exit(1);
    }

    return shm_id;
}

void *dolacz_pamiec(int shm_id)
{

    void *adres = shmat(shm_id, NULL, 0);

    if (adres == (void *)-1)
    {
        perror("shmat");
        exit(1);
    }

    return adres;
}

void odlacz_pamiec(void *adres)
{

    if (shmdt(adres) == -1)
    {
        perror("shmdt");
        exit(1);
    }
}

void usun_pamiec(int shm_id)
{

    if (shmctl(shm_id, IPC_RMID, NULL) == -1)
    {

        perror("shmctl");
        exit(1);
    }
}

int utworz_semafory(char litera, int ile)
{

    key_t klucz = ftok(".", litera);

    if (klucz == -1)
    {
        perror("ftok");
        exit(1);
    }

    int sem_id = semget(klucz, ile, IPC_CREAT | 0600);

    if (sem_id == -1)
    {
        perror("semget");
        exit(1);
    }

    return sem_id;
}

void ustaw_semafor(int sem_id, int nr, int wartosc)
{

    if (semctl(sem_id, nr, SETVAL, wartosc) == -1)
    {
        perror("semctl");
        exit(1);
    }
}

void usun_semafory(int sem_id) {

    if (semctl(sem_id, 0, IPC_RMID) == -1) {
        perror("semctl IPC_RMID");
        exit(1);
    }
}