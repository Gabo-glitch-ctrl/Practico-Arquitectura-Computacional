#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pipe_padre_hijo[2];
    int pipe_hijo_padre[2];

    if (pipe(pipe_padre_hijo) == -1 || pipe(pipe_hijo_padre) == -1) {
        perror("pipe");
        exit(1);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        close(pipe_padre_hijo[1]);
        close(pipe_hijo_padre[0]);

        int numeros[10];
        read(pipe_padre_hijo[0], numeros, sizeof(numeros));
        close(pipe_padre_hijo[0]);

        int suma = 0;
        for (int i = 0; i < 10; i++) {
            suma += numeros[i];
        }
        float promedio = suma / 10.0;

        write(pipe_hijo_padre[1], &promedio, sizeof(promedio));
        close(pipe_hijo_padre[1]);
        exit(0);
    } else {
        close(pipe_padre_hijo[0]);
        close(pipe_hijo_padre[1]);

        int datos[10] = {12, 18, 25, 30, 14, 22, 19, 27, 15, 28};
        printf("Padre enviando 10 numeros: ");
        for (int i = 0; i < 10; i++) {
            printf("%d ", datos[i]);
        }
        printf("\n");

        write(pipe_padre_hijo[1], datos, sizeof(datos));
        close(pipe_padre_hijo[1]);

        float resultado;
        read(pipe_hijo_padre[0], &resultado, sizeof(resultado));
        close(pipe_hijo_padre[0]);

        wait(NULL);
        printf("Promedio recibido del hijo: %.2f\n", resultado);
    }

    return 0;
}
