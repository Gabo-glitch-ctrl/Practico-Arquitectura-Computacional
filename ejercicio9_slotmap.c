#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define ANSI_RESET   "\033[0m"
#define ANSI_GREEN   "\033[1;32m"
#define ANSI_CYAN    "\033[1;36m"
#define ANSI_YELLOW  "\033[1;33m"
#define ANSI_RED     "\033[1;31m"
#define ANSI_BOLD    "\033[1m"

typedef struct {
    bool ocupada;
    size_t tam_elemento;
    void *datos;
} Ranura;

typedef struct {
    size_t capacidad;
    size_t tam_slot;
    Ranura *ranuras;
} Slotmap;

Slotmap *slotmap_create(size_t capacidad, size_t tam_slot) {
    if (capacidad == 0 || tam_slot == 0) {
        return NULL;
    }

    Slotmap *sm = (Slotmap *)malloc(sizeof(Slotmap));
    if (!sm) {
        return NULL;
    }

    sm->ranuras = (Ranura *)calloc(capacidad, sizeof(Ranura));
    if (!sm->ranuras) {
        free(sm);
        return NULL;
    }

    for (size_t i = 0; i < capacidad; i++) {
        sm->ranuras[i].ocupada = false;
        sm->ranuras[i].tam_elemento = 0;
        sm->ranuras[i].datos = NULL;
    }

    sm->capacidad = capacidad;
    sm->tam_slot = tam_slot;
    return sm;
}

int slotmap_insert(Slotmap *sm, const void *elemento, size_t tam_elemento) {
    if (!sm || !elemento || tam_elemento == 0) {
        return -1;
    }

    for (size_t i = 0; i < sm->capacidad; i++) {
        if (!sm->ranuras[i].ocupada) {
            void *copia = malloc(tam_elemento);
            if (!copia) {
                return -1;
            }
            memcpy(copia, elemento, tam_elemento);
            sm->ranuras[i].datos = copia;
            sm->ranuras[i].tam_elemento = tam_elemento;
            sm->ranuras[i].ocupada = true;
            return (int)i;
        }
    }

    return -1;
}

void *slotmap_get(const Slotmap *sm, int indice) {
    if (!sm || indice < 0 || (size_t)indice >= sm->capacidad) {
        return NULL;
    }
    if (!sm->ranuras[(size_t)indice].ocupada) {
        return NULL;
    }
    return sm->ranuras[(size_t)indice].datos;
}

bool slotmap_erase(Slotmap *sm, int indice) {
    if (!sm || indice < 0 || (size_t)indice >= sm->capacidad) {
        return false;
    }
    Ranura *r = &sm->ranuras[(size_t)indice];
    if (!r->ocupada) {
        return false;
    }

    free(r->datos);
    r->datos = NULL;
    r->tam_elemento = 0;
    r->ocupada = false;
    return true;
}

void slotmap_destroy(Slotmap *sm) {
    if (!sm) {
        return;
    }
    for (size_t i = 0; i < sm->capacidad; i++) {
        if (sm->ranuras[i].ocupada && sm->ranuras[i].datos != NULL) {
            free(sm->ranuras[i].datos);
            sm->ranuras[i].datos = NULL;
        }
    }
    free(sm->ranuras);
    free(sm);
}

void slotmap_visualizar(const Slotmap *sm, void (*imprimir_dato)(const void *)) {
    if (!sm) {
        printf(ANSI_RED "Slotmap nulo.\n" ANSI_RESET);
        return;
    }

    size_t libres = 0;
    size_t ocupadas = 0;

    printf("\n" ANSI_BOLD "=== VISUALIZADOR DE MEMORIA SLOTMAP (Capacidad: %zu) ===" ANSI_RESET "\n",
           sm->capacidad);

    for (size_t i = 0; i < sm->capacidad; i++) {
        if (!sm->ranuras[i].ocupada) {
            libres++;
            printf("  [%2zu] " ANSI_GREEN "[LIBRE]" ANSI_RESET "   ---\n", i);
        } else {
            ocupadas++;
            printf("  [%2zu] " ANSI_CYAN "[OCUPADO]" ANSI_RESET " (%zu bytes) -> ",
                   i, sm->ranuras[i].tam_elemento);
            if (imprimir_dato && sm->ranuras[i].datos) {
                imprimir_dato(sm->ranuras[i].datos);
            } else {
                printf("dir=%p", sm->ranuras[i].datos);
            }
            printf("\n");
        }
    }

    printf(ANSI_YELLOW "Resumen: %zu ocupadas | %zu libres | %.1f%% utilizacion\n" ANSI_RESET,
           ocupadas, libres, (double)ocupadas * 100.0 / (double)sm->capacidad);
    printf(ANSI_BOLD "==========================================================" ANSI_RESET "\n\n");
}

typedef struct {
    int id;
    char etiqueta[24];
    double valor;
} Registro;

static void imprimir_registro(const void *ptr) {
    const Registro *r = (const Registro *)ptr;
    printf("Registro{id=%d, etiqueta=\"%s\", valor=%.2f}", r->id, r->etiqueta, r->valor);
}

static void imprimir_entero(const void *ptr) {
    printf("int=%d", *(const int *)ptr);
}

int main(void) {
    Slotmap *sm = slotmap_create(8, sizeof(Registro));

    Registro r0 = {101, "bloque_a", 12.50};
    Registro r1 = {102, "bloque_b", 34.75};
    Registro r2 = {103, "bloque_c", 99.10};

    int idx0 = slotmap_insert(sm, &r0, sizeof(Registro));
    int idx1 = slotmap_insert(sm, &r1, sizeof(Registro));
    int idx2 = slotmap_insert(sm, &r2, sizeof(Registro));

    slotmap_visualizar(sm, imprimir_registro);

    printf("Eliminando indice %d...\n", idx1);
    slotmap_erase(sm, idx1);
    slotmap_visualizar(sm, imprimir_registro);

    Registro r3 = {104, "reutilizado", 77.25};
    int idx3 = slotmap_insert(sm, &r3, sizeof(Registro));
    printf("Insertado nuevo elemento en indice %d\n", idx3);

    Registro *consultado = (Registro *)slotmap_get(sm, idx2);
    if (consultado) {
        printf("get(%d) -> id=%d, etiqueta=%s, valor=%.2f\n",
               idx2, consultado->id, consultado->etiqueta, consultado->valor);
    }

    slotmap_visualizar(sm, imprimir_registro);
    slotmap_destroy(sm);

    Slotmap *sm_ints = slotmap_create(4, sizeof(int));
    int a = 42, b = 84;
    int ia = slotmap_insert(sm_ints, &a, sizeof(int));
    int ib = slotmap_insert(sm_ints, &b, sizeof(int));
    slotmap_erase(sm_ints, ia);
    slotmap_visualizar(sm_ints, imprimir_entero);
    (void)ib;
    (void)idx0;
    (void)idx3;
    slotmap_destroy(sm_ints);

    return 0;
}
