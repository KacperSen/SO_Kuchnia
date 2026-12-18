all: kierownik dostawca

kierownik: kierownik.c
	gcc -Wall -o kierownik kierownik.c

dostawca: dostawca.c
	gcc -Wall -o dostawca dostawca.c

clean:
	rm -f kierownik
	rm -f dostawca