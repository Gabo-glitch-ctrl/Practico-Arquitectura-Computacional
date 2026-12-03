#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid1, pid2, pid3;

    /* Proceso 1 (proceso original / padre) */
    printf("proceso 1\n");
    fflush(stdout);

    /* Segundo proceso: ejecuta "ls -l" */
    pid1 = fork();
    if (pid1 < 0) {
        perror("Error en fork (proceso 2)");
        exit(EXIT_FAILURE);
    }
    if (pid1 == 0) {
        execlp("ls", "ls", "-l", (char *)NULL);
        perror("Error en execlp (ls -l)");
        exit(EXIT_FAILURE);
    }

    /* Tercer proceso: ejecuta "touch texto.txt" */
    pid2 = fork();
    if (pid2 < 0) {
        perror("Error en fork (proceso 3)");
        exit(EXIT_FAILURE);
    }
    if (pid2 == 0) {
        execlp("touch", "touch", "texto.txt", (char *)NULL);
        perror("Error en execlp (touch texto.txt)");
        exit(EXIT_FAILURE);
    }

    /* Cuarto proceso: ejecuta "cat" sobre los archivos *.c */
    pid3 = fork();
    if (pid3 < 0) {
        perror("Error en fork (proceso 4)");
        exit(EXIT_FAILURE);
    }
    if (pid3 == 0) {
        execlp("sh", "sh", "-c", "cat *.c", (char *)NULL);
        perror("Error en execlp (cat *.c)");
        exit(EXIT_FAILURE);
    }

    /* El proceso 1 espera a que finalicen los otros 3 procesos */
    for (int i = 0; i < 3; i++) {
        wait(NULL);
    }

    return 0;
}
