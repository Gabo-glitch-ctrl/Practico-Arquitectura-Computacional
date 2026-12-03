#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>
#include <time.h>
#include <stdbool.h>

#define N_ELEM 10000000
#define DURACION_SEG 22

typedef struct {
    int id;
    int inicio;
    int fin;
    int objetivo;
    bool encontrado;
    int indice_hallado;
} ArgsBusqueda;

static int arr[N_ELEM];
static pthread_mutex_t lock_archivo = PTHREAD_MUTEX_INITIALIZER;
static volatile sig_atomic_t ejecutar = 1;

void *hilo_fecha_consola(void *arg) {
    (void)arg;
    while (ejecutar) {
        time_t ahora = time(NULL);
        struct tm *tm_info = localtime(&ahora);
        char buf[64];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm_info);
        printf("[Hijo 1 - Consola] Fecha: %s\n", buf);
        fflush(stdout);
        sleep(2);
    }
    return NULL;
}

void *hilo_fecha_archivo(void *arg) {
    (void)arg;
    while (ejecutar) {
        time_t ahora = time(NULL);
        struct tm *tm_info = localtime(&ahora);
        char buf[64];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm_info);

        pthread_mutex_lock(&lock_archivo);
        FILE *f = fopen("fechas.txt", "a");
        if (f != NULL) {
            fprintf(f, "Fecha: %s\n", buf);
            fclose(f);
        }
        pthread_mutex_unlock(&lock_archivo);

        sleep(3);
    }
    return NULL;
}

void *hilo_buscar(void *arg) {
    ArgsBusqueda *args = (ArgsBusqueda *)arg;
    args->encontrado = false;
    args->indice_hallado = -1;

    for (int i = args->inicio; i < args->fin; i++) {
        if (arr[i] == args->objetivo) {
            args->encontrado = true;
            args->indice_hallado = i;
            break;
        }
    }
    return NULL;
}

int main(void) {
    int x;
    printf("Introduce el numero entero x a buscar: ");
    fflush(stdout);
    if (scanf("%d", &x) != 1) {
        fprintf(stderr, "Entrada invalida.\n");
        return EXIT_FAILURE;
    }

    srand((unsigned int)time(NULL));
    for (int i = 0; i < N_ELEM; i++) {
        arr[i] = rand() % 10000000;
    }

    time_t inicio_prog = time(NULL);

    pid_t pid1 = fork();
    if (pid1 < 0) {
        perror("fork hijo 1");
        return EXIT_FAILURE;
    }
    if (pid1 == 0) {
        pthread_t t_cons, t_arch;
        pthread_create(&t_cons, NULL, hilo_fecha_consola, NULL);
        pthread_create(&t_arch, NULL, hilo_fecha_archivo, NULL);

        while (difftime(time(NULL), inicio_prog) < DURACION_SEG) {
            sleep(1);
        }
        ejecutar = 0;

        pthread_join(t_cons, NULL);
        pthread_join(t_arch, NULL);
        _exit(EXIT_SUCCESS);
    }

    pid_t pid2 = fork();
    if (pid2 < 0) {
        perror("fork hijo 2");
        return EXIT_FAILURE;
    }
    if (pid2 == 0) {
        pthread_t t_b1, t_b2;
        ArgsBusqueda a1 = {1, 0, N_ELEM / 2, x, false, -1};
        ArgsBusqueda a2 = {2, N_ELEM / 2, N_ELEM, x, false, -1};

        pthread_create(&t_b1, NULL, hilo_buscar, &a1);
        pthread_create(&t_b2, NULL, hilo_buscar, &a2);

        pthread_join(t_b1, NULL);
        pthread_join(t_b2, NULL);

        if (a1.encontrado) {
            printf("[Hijo 2 - Hilo 1] Numero %d encontrado en indice %d\n", x, a1.indice_hallado);
        } else {
            printf("[Hijo 2 - Hilo 1] Numero %d no encontrado en la primera mitad\n", x);
        }

        if (a2.encontrado) {
            printf("[Hijo 2 - Hilo 2] Numero %d encontrado en indice %d\n", x, a2.indice_hallado);
        } else {
            printf("[Hijo 2 - Hilo 2] Numero %d no encontrado en la segunda mitad\n", x);
        }
        fflush(stdout);

        while (difftime(time(NULL), inicio_prog) < DURACION_SEG) {
            sleep(1);
        }
        _exit(EXIT_SUCCESS);
    }

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);

    time_t fin_prog = time(NULL);
    printf("Ejecucion finalizada tras %.0f segundos (archivo: fechas.txt).\n",
           difftime(fin_prog, inicio_prog));

    return EXIT_SUCCESS;
}
