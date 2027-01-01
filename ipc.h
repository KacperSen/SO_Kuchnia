#ifndef IPC_H
#define IPC_H
#include <stddef.h>

// Opuszcza wskazany semafor (operacja P, dekrementacja o 1). Gdy semafor ma wartosc 0 proces zasypia do czasu V, przerwanie sygnalem eintr ponawia czekanie
// sem_id - identyfikator zestawu semaforów (z semget)
// nr     - numer semafora w zestawie (od 0)
void sem_P(int sem_id, int nr);

// Podnosi wskazany semafor (operacja V, inkrementacja o 1).
// sem_id - identyfikator zestawu semaforów (z semget)
// nr     - numer semafora w zestawie (od 0)
void sem_V(int sem_id, int nr);

// Tworzy lub pobiera segment pamieci dzielonej
// litera - znak identyfikujacy segment dla ftok np M
// rozmiar - rozmiar segmentu w bajtach
int utworz_pamiec(char litera, size_t rozmiar);

// Dolacza segment pamieci dzielonej do przestrzeni adresowej procesu
// smh_id - id segmentu pamieci
void* dolacz_pamiec(int shm_id);

// odłacza segment pamieci dzielonej od procesu
// adres - wskaznik zwrocony przez "dolacz pamiec"
void odlacz_pamiec(void* adres);

// oznacza segment pamieci dzielonej do usuniecia z systemu
// shm_id - id segmentu
void usun_pamiec(int shm_id);

// tworzy zestaw semaforow
// litera - znak identyfikujacy zestaw dla ftok np S
// ile - liczba semaforow w zestawie
int utworz_semafory(char litera, int ile);

// ustawia wartosc poczatkowa wskazanego semafora
// sem_id - id zestawu semaforow
// nr - numer semafora
// wartosc - wartosc poczatkowa 1-binarny n-liczacy
void ustaw_semafor(int sem_id, int nr, int wartosc);

// Usuwa caly zestaw semaforow z systemu
// sem_id - identyfikator zestawu semaforow
void usun_semafory(int sem_id);

#endif
