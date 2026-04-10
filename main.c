#include "recolector_tesoros.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
	srand((unsigned)time(NULL));

	juego_t juego;
	cargar_juego(&juego);

	char jugada = '-';

	system("clear");

	while (estado_juego(juego) == 0) {
		imprimir_terreno(juego);

		printf("Ingrese su jugada: ");
		scanf(" %c", &jugada);
		jugar(&juego, jugada);

		system("clear");
	}

	return 0;
}
