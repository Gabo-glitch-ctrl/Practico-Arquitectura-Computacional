#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_HILOS 4
#define ITERACIONES 100000000L

typedef struct {
    int id;
    long inicio;
    long fin;
    double suma_parcial;
} DatosHilo;

void *calcular_serie(void *arg) {
    DatosHilo *datos = (DatosHilo *)arg;
    double suma = 0.0;

    for (long i = datos->inicio; i < datos->fin; i++) {
        double termino = 1.0 / (2.0 * (double)i + 1.0);
        if (i % 2 == 0) {
            suma += termino;
        } else {
            suma -= termino;
        }
    }

    datos->suma_parcial = suma;
    pthread_exit(NULL);
}

int main(void) {
    pthread_t hilos[NUM_HILOS];
    DatosHilo datos[NUM_HILOS];
    long bloque = ITERACIONES / NUM_HILOS;
    double suma_total = 0.0;

    for (int i = 0; i < NUM_HILOS; i++) {
        datos[i].id = i;
        datos[i].inicio = i * bloque;
        datos[i].fin = (i == NUM_HILOS - 1) ? ITERACIONES : (i + 1) * bloque;
        datos[i].suma_parcial = 0.0;

        if (pthread_create(&hilos[i], NULL, calcular_serie, &datos[i]) != 0) {
            perror("Error al crear el hilo");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_HILOS; i++) {
        pthread_join(hilos[i], NULL);
        suma_total += datos[i].suma_parcial;
        printf("Hilo %d aporte parcial: %.10f\n", datos[i].id + 1, datos[i].suma_parcial * 4.0);
    }

    double pi_aprox = 4.0 * suma_total;
    printf("Valor aproximado de pi (4 hilos): %.15f\n", pi_aprox);

    return 0;
}
