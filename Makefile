all: kierownik dostawca pracownik generator wydawka

kierownik: kierownik.c logger.c logger.h ipc.c ipc.h kuchnia.h
	gcc -Wall kierownik.c logger.c ipc.c -o kierownik

dostawca: dostawca.c logger.c logger.h ipc.c ipc.h kuchnia.h 
	gcc -Wall dostawca.c logger.c ipc.c -o dostawca

pracownik: pracownik.c logger.c logger.h
	gcc -Wall pracownik.c logger.c -o pracownik

generator: generator.c logger.c logger.h
	gcc -Wall generator.c logger.c -o generator

wydawka: wydawka.c logger.c logger.h
	gcc -Wall wydawka.c logger.c -o wydawka

clean:
	rm -f kierownik
	rm -f dostawca
	rm -f pracownik
	rm -f generator
	rm -f wydawka
