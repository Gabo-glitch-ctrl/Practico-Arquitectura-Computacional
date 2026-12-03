#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define TAM_BUFFER 5
#define ITEMS_POR_PRODUCTOR 10
#define NUM_PRODUCTORES 2
#define NUM_CONSUMIDORES 2

static int buffer[TAM_BUFFER];
static int in_idx = 0;
static int out_idx = 0;

static sem_t vacios;
static sem_t llenos;
static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;

void *productor(void *arg) {
    int id = *(int *)arg;
    unsigned int semilla = (unsigned int)(time(NULL) ^ (id * 1337u) ^ (unsigned long)pthread_self());

    for (int i = 0; i < ITEMS_POR_PRODUCTOR; i++) {
        int dato = rand_r(&semilla) % 1000;

        sem_wait(&vacios);
        pthread_mutex_lock(&mtx);

        buffer[in_idx] = dato;
        printf("[Productor %d] Inserto %d en pos %d\n", id, dato, in_idx);
        fflush(stdout);
        in_idx = (in_idx + 1) % TAM_BUFFER;

        pthread_mutex_unlock(&mtx);
        sem_post(&llenos);

        usleep(150000);
    }

    return NULL;
}

void *consumidor(void *arg) {
    int id = *(int *)arg;
    int total_items = NUM_PRODUCTORES * ITEMS_POR_PRODUCTOR;
    int items_por_consumidor = total_items / NUM_CONSUMIDORES;
    int resto = total_items % NUM_CONSUMIDORES;
    int mis_items = items_por_consumidor + (id <= resto ? 1 : 0);

    for (int i = 0; i < mis_items; i++) {
        sem_wait(&llenos);
        pthread_mutex_lock(&mtx);

        int dato = buffer[out_idx];
        printf("[Consumidor %d] Extrajo %d desde pos %d\n", id, dato, out_idx);
        fflush(stdout);
        out_idx = (out_idx + 1) % TAM_BUFFER;

        pthread_mutex_unlock(&mtx);
        sem_post(&vacios);

        usleep(220000);
    }

    return NULL;
}

int main(void) {
    pthread_t prod[NUM_PRODUCTORES], cons[NUM_CONSUMIDORES];
    int id_prod[NUM_PRODUCTORES] = {1, 2};
    int id_cons[NUM_CONSUMIDORES] = {1, 2};

    if (sem_init(&vacios, 0, TAM_BUFFER) != 0 || sem_init(&llenos, 0, 0) != 0) {
        perror("Error al inicializar semaforos");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < NUM_PRODUCTORES; i++) {
        if (pthread_create(&prod[i], NULL, productor, &id_prod[i]) != 0) {
            perror("Error al crear hilo productor");
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < NUM_CONSUMIDORES; i++) {
        if (pthread_create(&cons[i], NULL, consumidor, &id_cons[i]) != 0) {
            perror("Error al crear hilo consumidor");
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < NUM_PRODUCTORES; i++) {
        pthread_join(prod[i], NULL);
    }

    for (int i = 0; i < NUM_CONSUMIDORES; i++) {
        pthread_join(cons[i], NULL);
    }

    pthread_mutex_destroy(&mtx);
    sem_destroy(&vacios);
    sem_destroy(&llenos);

    printf("Proceso productor-consumidor finalizado.\n");
    return EXIT_SUCCESS;
}
