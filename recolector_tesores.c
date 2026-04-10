#include "recolector_tesoros.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

const char JUGADOR = 'J';
const char TESORO = 'T';
const char CAMINO = '#';

const char ARRIBA = 'W';
const char ABAJO = 'S';
const char IZQUIERDA = 'A';
const char DERECHA = 'D';

bool dentro_del_terreno(int fil, int col) {
	return fil >= 0 && fil < MAX_FILAS && col >= 0 && col < MAX_COLUMNAS;
}

bool es_tesoro(juego_t juego, int fil, int col) {
	int i = 0;
	bool es_tesoro = false;

	while (!es_tesoro && i < juego.tope_tesoros) {
		if (juego.tesoros[i].fil == fil && juego.tesoros[i].col == col) {
			es_tesoro = true;
		}
		i++;
	}

	return es_tesoro;
}

int tesoro_por_posicion(juego_t juego, int fil, int col) {
	int i = 0;
	int posicion_encontrada = -1;

	while (posicion_encontrada == -1 && i < juego.tope_tesoros) {
		if (juego.tesoros[i].fil == fil && juego.tesoros[i].col == col) {
			posicion_encontrada = i;
		}
		i++;
	}

	return posicion_encontrada;
}

void eliminar_tesoro(juego_t *juego, int fil, int col) {
	int posicion_encontrada = tesoro_por_posicion(*juego, fil, col);
	int encontrado = posicion_encontrada != -1;

	if (encontrado) {
		for (int j = posicion_encontrada; j < juego->tope_tesoros; j++) {
			juego->tesoros[j] = juego->tesoros[j + 1];
		}
		juego->tope_tesoros--;
	}
}

coordenada_t posicion_random_terreno(juego_t *juego) {
	coordenada_t pos;
	do {
		pos.fil = rand() % MAX_FILAS;
		pos.col = rand() % MAX_COLUMNAS;
	} while ((pos.fil == 0 && pos.col == 0) || es_tesoro(*juego, pos.fil, pos.col));
	return pos;
}

void cargar_juego(juego_t *juego) {
	juego->jugador.posicion.fil = 0;
	juego->jugador.posicion.col = 0;
	juego->jugador.tesoros_recolectados = 0;
	juego->jugador.movimientos_restantes = 100;
	juego->tope_tesoros = 0;
	for (int i = 0; i < MAX_TESOROS; i++) {
		juego->tesoros[i] = posicion_random_terreno(juego);
		juego->tope_tesoros++;
	}
}

void mover_jugador(juego_t *juego, int x, int y) {
	coordenada_t nueva_posicion;
	nueva_posicion.fil = juego->jugador.posicion.fil + y;
	nueva_posicion.col = juego->jugador.posicion.col + x;

	if (!dentro_del_terreno(nueva_posicion.fil, nueva_posicion.col)) {
		return;
	}

	juego->jugador.posicion.fil = nueva_posicion.fil;
	juego->jugador.posicion.col = nueva_posicion.col;

	juego->jugador.movimientos_restantes--;

	if (es_tesoro(*juego, nueva_posicion.fil, nueva_posicion.col)) {
		juego->jugador.tesoros_recolectados++;
		juego->jugador.movimientos_restantes += 10;
		eliminar_tesoro(juego, nueva_posicion.fil, nueva_posicion.col);
	}
}

void jugar(juego_t *juego, char direccion) {
	switch (direccion) {
	case ARRIBA:
		mover_jugador(juego, 0, -1);
		break;
	case ABAJO:
		mover_jugador(juego, 0, 1);
		break;
	case IZQUIERDA:
		mover_jugador(juego, -1, 0);
		break;
	case DERECHA:
		mover_jugador(juego, 1, 0);
		break;
	}
}

char simbolo_terreno(juego_t juego, int fil, int col) {
	if (fil == juego.jugador.posicion.fil && col == juego.jugador.posicion.col) {
		return JUGADOR;
	}

	if (es_tesoro(juego, fil, col)) {
		return TESORO;
	}

	return CAMINO;
}

void imprimir_terreno(juego_t juego) {
	printf("Tesoros recolectados: %d/%d | Movimientos restantes: %d\n", juego.jugador.tesoros_recolectados, MAX_TESOROS, juego.jugador.movimientos_restantes);

	printf("\n");

	for (int i = 0; i < MAX_FILAS; i++) {
		for (int j = 0; j < MAX_COLUMNAS; j++) {
			printf("%c ", simbolo_terreno(juego, i, j));
		}
		printf("\n");
	}

	printf("\n");
}

int estado_juego(juego_t juego) {
	if (juego.jugador.movimientos_restantes == 0) {
		return -1;
	}
	if (juego.jugador.tesoros_recolectados == MAX_TESOROS) {
		return 1;
	}
	return 0;
}
