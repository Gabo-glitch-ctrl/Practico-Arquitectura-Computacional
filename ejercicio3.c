#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <time.h>

#define TOTAL 10000000
#define HILOS 4

int *arreglo;
long total_primos = 0;
pthread_mutex_t mutex;

bool es_primo(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

void* contar_primos(void* arg) {
    int id = *(int*)arg;
    int bloque = TOTAL / HILOS;
    int inicio = id * bloque;
    int fin = (id == HILOS - 1) ? TOTAL : inicio + bloque;
    long locales = 0;

    for (int i = inicio; i < fin; i++) {
        if (es_primo(arreglo[i])) {
            locales++;
        }
    }

    pthread_mutex_lock(&mutex);
    total_primos += locales;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    arreglo = malloc(TOTAL * sizeof(int));
    if (!arreglo) {
        perror("malloc");
        return 1;
    }

    srand(time(NULL));
    for (int i = 0; i < TOTAL; i++) {
        arreglo[i] = rand() % 100000;
    }

    pthread_t hilos[HILOS];
    int ids[HILOS];
    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < HILOS; i++) {
        ids[i] = i;
        pthread_create(&hilos[i], NULL, contar_primos, &ids[i]);
    }

    for (int i = 0; i < HILOS; i++) {
        pthread_join(hilos[i], NULL);
    }

    printf("Total de numeros primos encontrados: %ld\n", total_primos);

    pthread_mutex_destroy(&mutex);
    free(arreglo);
    return 0;
}
