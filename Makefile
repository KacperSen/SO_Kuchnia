all: kierownik dostawca pracownik generator wydawka

kierownik: kierownik.c
	gcc -Wall -o kierownik kierownik.c

dostawca: dostawca.c
	gcc -Wall -o dostawca dostawca.c

pracownik: pracownik.c
	gcc -Wall -o pracownik pracownik.c

generator: generator.c
	gcc -Wall -o generator generator.c

wydawka: wydawka.c
	gcc -Wall -o wydawka wydawka.c
clean:
	rm -f kierownik
	rm -f dostawca
	rm -f pracownik
	rm -f generator
	rm -f wydawka