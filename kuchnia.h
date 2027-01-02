#ifndef KUCHNIA_H
#define KUCHNIA_H

enum Skladnik {
    BULKA,
    BULKA_WEGANSKA,
    KOTLET_WOLOWY,
    FILET_Z_KURCZAKA,
    BOCZEK,
    SOS,
    SOS_BBQ,
    KOTLET_ROSLINNY,
    DODATKI_WARZYWNE,
    SER_CHEDDAR,
    LICZBA_SKLADNIKOW
};

struct Magazyn {

    int ilosc[LICZBA_SKLADNIKOW]; // liczba sztuk kazdego skladnika w magazynie

    int zajete; // ile jednostek miejsca zajete

    int pojemnosc; // maksymalna pojemnosc magazynu 
};

#define KLUCZ_MAGAZYN 'M'

#define KLUCZ_SEMAFORY 'S'

#define POJEMNOSC_MAGAZYNU 20 

#define SEM_MAGAZYN 0

#endif