#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main() {
    pid_t pids[3];
    int codigos[3] = {10, 20, 30};

    printf("Padre PID: %d\n\n", getpid());

    for (int i = 0; i < 3; i++) {
        pids[i] = fork();

        if (pids[i] < 0) {
            perror("fork");
            exit(1);
        }

        if (pids[i] == 0) {
            srand(time(NULL) ^ (getpid() << 16));
            int tiempo = (rand() % 3) + 1;

            printf("Hijo %d -> PID: %d | Padre PID: %d | Duerme: %d s\n",
                   i + 1, getpid(), getppid(), tiempo);
            sleep(tiempo);
            exit(codigos[i]);
        }
    }

    printf("\nEsperando hijos...\n");
    for (int i = 0; i < 3; i++) {
        int estado;
        pid_t terminado = wait(&estado);

        if (WIFEXITED(estado)) {
            printf("Termino PID %d con codigo de salida: %d\n",
                   terminado, WEXITSTATUS(estado));
        }
    }

    return 0;
}
