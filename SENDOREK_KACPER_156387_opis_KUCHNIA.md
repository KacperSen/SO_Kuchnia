# Temat 4: Kuchnia w restauracji „fast food” – opis projektu i plan testów

**Autor:** Kacper Sendorek  
**Nr albumu:** 156387  
**Repozytorium:** https://github.com/KacperSen/SO_Kuchnia

## 1. Opis zadania

Projekt symuluje pracę kuchni w restauracji fast food, która przygotowuje 6 rodzajów dań. Składniki dostarcza czterech niezależnych dostawców w losowych momentach, a przechowywane są one w magazynie o pojemności P jednostek. Każdy składnik zajmuje różną liczbę jednostek (1, 2 lub 3).

W kuchni działają 3 stanowiska przygotowujące dania. Na stanowisku pierwszym powstają hamburgery, cheeseburgery oraz burgery premium, drugie stanowisko odpowiada za kanapki z drobiem, a trzecie przyrządza burgery wegetariańskie i wegańskie. Pracownicy pobierają składniki z magazynu, a gotowe dania odkładają do pojemnika swojego stanowiska o pojemności odpowiednio P1, P2 i P3 dań. Zamówienia na dania przychodzą losowo do odpowiednich stanowisk.

Całą kuchnią zarządza kierownik – od jego poleceń zależy, czy kuchnia, magazyn lub dostawcy kończą pracę. Polecenie 4 kończy jednocześnie pracę kuchni i magazynu, a aktualny stan magazynu jest zapisywany do pliku. Przy ponownym uruchomieniu programu stan magazynu jest odtwarzany z tego pliku.

### 1.1 Procesy w systemie

- **Kierownik (1 proces):** uruchamia wszystkie pozostałe procesy i zarządza pracą całej kuchni. Za pomocą sygnałów wydaje 4 polecenia:
    - polecenie 1 – kończy pracę kuchni,
    - polecenie 2 – kończy pracę magazynu,
    - polecenie 3 – kończy pracę dostawców,
    - polecenie 4 – jednocześnie kończy pracę kuchni i magazynu oraz zapisuje stan magazynu do pliku.

  Po zakończeniu symulacji kierownik usuwa wszystkie utworzone struktury.

- **Generator zamówień (1 proces, założenie własne):** w losowych momentach tworzy zamówienia na dania i przekazuje je do odpowiednich stanowisk. Wydzielony z kierownika, aby uniknąć rozwiązania scentralizowanego.

- **Dostawca (4 procesy):** w losowych momentach dostarcza składniki do magazynu:
    - dostawca 1 – bułka, bułka wegańska,
    - dostawca 2 – kotlet wołowy, filet z kurczaka, chrupiący boczek,
    - dostawca 3 – sos, sos BBQ,
    - dostawca 4 – kotlet roślinny, dodatki warzywne, ser cheddar (założenie własne – w treści tematu ser nie ma przypisanego dostawcy).

  Gdy w magazynie brakuje miejsca, dostawca zasypia i czeka, aż pracownik pobierze składniki i zwolni miejsce.

- **Pracownik (3 procesy, po jednym na stanowisko):** odbiera zamówienie od generatora, pobiera składniki z magazynu, przygotowuje danie i odkłada je do pojemnika swojego stanowiska (P1, P2 lub P3). Gdy brakuje składnika, zasypia do czasu dostawy. Gdy pojemnik jest pełny, zasypia do czasu odebrania dania.

- **Wydawka (1 proces, założenie własne):** w losowych momentach odbiera gotowe dania z pojemników stanowisk i wydaje je klientom, zwalniając miejsce w pojemnikach. Gdy wszystkie pojemniki są puste, zasypia do czasu przygotowania dania. W treści tematu nie określono, kto opróżnia pojemniki.

### 1.2 Zasoby i synchronizacja

Procesy korzystają z dwóch rodzajów zasobów współdzielonych:

- **Magazyn (pojemność P jednostek)** – dostawcy wkładają do niego składniki, a pracownicy je wyjmują.
- **Pojemniki na gotowe dania (pojemność P1, P2, P3)** – pracownik danego stanowiska odkłada do nich dania, a wydawka je odbiera.

Synchronizacja musi zagwarantować, że:

- ten sam składnik nie zostanie pobrany przez dwóch pracowników jednocześnie,
- liczba jednostek w magazynie nigdy nie przekroczy P, a liczba dań w pojemniku – jego pojemności,
- procesy czekające na miejsce lub składnik zasypiają, zamiast aktywnie sprawdzać stan zasobu.

## 2. Plan testów

### Test 1: Dostawcy przestają dostarczać
- **Warunki początkowe:** kuchnia działa normalnie, magazyn częściowo zapełniony.
- **Akcja:** kierownik wydaje polecenie 3 (dostawcy kończą pracę).
- **Oczekiwany rezultat:** pracownicy zużywają pozostałe składniki, a gdy któregoś zabraknie, zasypiają w oczekiwaniu na dostawę – nie zużywają procesora i nie dochodzi do zakleszczenia.

### Test 2: Duże obciążenie małego magazynu
- **Warunki początkowe:** bardzo mała pojemność magazynu (np. P = 10), dostawcy dostarczają składniki praktycznie bez przerw.
- **Akcja:** uruchomienie symulacji na dłuższy czas przy dużej liczbie zamówień.
- **Oczekiwany rezultat:** w logach stan magazynu nigdy nie przekracza P ani nie spada poniżej zera (żaden składnik nie zostaje pobrany dwukrotnie), a symulacja działa płynnie, bez zakleszczenia.

### Test 3: Brak zamówień
- **Warunki początkowe:** kuchnia działa normalnie.
- **Akcja:** zatrzymanie procesu generatora zamówień.
- **Oczekiwany rezultat:** pracownicy zasypiają w oczekiwaniu na zamówienie, wydawka – po opróżnieniu pojemników – w oczekiwaniu na danie, a dostawcy – po zapełnieniu magazynu – w oczekiwaniu na wolne miejsce; polecenie `top` pokazuje, że procesy nie zużywają procesora.

### Test 4: Zapis i odtworzenie stanu magazynu
- **Warunki początkowe:** kuchnia działa, w magazynie znajdują się składniki.
- **Akcja:** kierownik wydaje polecenie 4, a następnie symulacja zostaje uruchomiona ponownie.
- **Oczekiwany rezultat:** stan magazynu po ponownym uruchomieniu jest identyczny z zapisanym w pliku; po zakończeniu pierwszego uruchomienia polecenie `ipcs` nie pokazuje żadnych pozostawionych struktur.
