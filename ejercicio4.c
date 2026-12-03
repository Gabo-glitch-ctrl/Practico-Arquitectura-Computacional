#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define ESPACIOS 3
#define AUTOS 8

sem_t estacionamiento;

void* auto_proceso(void* arg) {
    int id = *(int*)arg;

    printf("Auto %d llegando y esperando espacio...\n", id);
    sem_wait(&estacionamiento);

    printf("--> Auto %d ENTRO al estacionamiento.\n", id);
    sleep(2);

    printf("<-- Auto %d SALIO y libero espacio.\n", id);
    sem_post(&estacionamiento);

    return NULL;
}

int main() {
    pthread_t autos[AUTOS];
    int ids[AUTOS];

    sem_init(&estacionamiento, 0, ESPACIOS);

    for (int i = 0; i < AUTOS; i++) {
        ids[i] = i + 1;
        pthread_create(&autos[i], NULL, auto_proceso, &ids[i]);
        usleep(200000);
    }

    for (int i = 0; i < AUTOS; i++) {
        pthread_join(autos[i], NULL);
    }

    sem_destroy(&estacionamiento);
    printf("Todos los autos pasaron por el estacionamiento.\n");
    return 0;
}
