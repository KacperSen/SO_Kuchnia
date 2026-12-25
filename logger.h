#ifndef LOGGER_H
#define LOGGER_H

// Zapisuje zdarzenie do pliku kuchnia.log i wypisuje je na ekran.
// kto  - nazwa procesu, np. "Dostawca 2"
// tekst - opis zdarzenia
void loguj(const char *kto, const char *tekst);

#endif