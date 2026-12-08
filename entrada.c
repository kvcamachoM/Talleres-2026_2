#include "entrada.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static void limpiar_salto_linea(char *cadena) {
    size_t longitud = strlen(cadena);
    if (longitud > 0 && cadena[longitud - 1] == '\n')
        cadena[longitud - 1] = '\0';
}

static void descartar_resto_linea(void) {
    int caracter;
    while ((caracter = getchar()) != '\n' && caracter != EOF) { }
}

int leer_entero(const char *mensaje, int *salida) {
    char buffer[128], *fin;
    long valor;

    printf("%s", mensaje);
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) return 0;
    if (strchr(buffer, '\n') == NULL && !feof(stdin)) descartar_resto_linea();
    limpiar_salto_linea(buffer);

    errno = 0;
    valor = strtol(buffer, &fin, 10);
    while (isspace((unsigned char)*fin)) fin++;

    if (buffer[0] == '\0' || errno != 0 || fin == buffer ||
        *fin != '\0' || valor < INT_MIN || valor > INT_MAX) return 0;

    *salida = (int)valor;
    return 1;
}

int leer_flotante(const char *mensaje, float *salida) {
    char buffer[128], *fin;
    float valor;

    printf("%s", mensaje);
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) return 0;
    if (strchr(buffer, '\n') == NULL && !feof(stdin)) descartar_resto_linea();
    limpiar_salto_linea(buffer);

    errno = 0;
    valor = strtof(buffer, &fin);
    while (isspace((unsigned char)*fin)) fin++;

    if (buffer[0] == '\0' || errno != 0 || fin == buffer ||
        *fin != '\0' || !(valor > 0.0f)) return 0;

    *salida = valor;
    return 1;
}

int leer_texto(const char *mensaje, char *destino, size_t tam) {
    size_t longitud;

    if (destino == NULL || tam < 2) return 0;
    printf("%s", mensaje);
    if (fgets(destino, (int)tam, stdin) == NULL) return 0;

    longitud = strlen(destino);
    if (longitud > 0 && destino[longitud - 1] == '\n') {
        destino[longitud - 1] = '\0';
    } else if (!feof(stdin)) {
        descartar_resto_linea();
        return 0; /* El texto excedió el espacio disponible. */
    }

    return destino[0] != '\0';
}
