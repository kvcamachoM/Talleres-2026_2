/*
 PROGRAMA DE GESTION DE CONTENEDORES - ARBOL BINARIO DE BUSQUEDA
 Version de un solo archivo para compiladores en linea.
 Compilar como C99 o posterior.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <stddef.h>

#define ID_MINIMO 1
#define ID_MAXIMO 100
#define TAM_PUERTO 50

typedef enum {
    ESTADO_RECIBIDO = 1,
    ESTADO_ALMACENAMIENTO = 2,
    ESTADO_LISTO_EMBARQUE = 3,
    ESTADO_DESPACHADO = 4
} EstadoContenedor;

typedef struct {
    int id;
    float peso_toneladas;
    char puerto_destino[TAM_PUERTO];
    int estado;
} Contenedor;

typedef struct NodoABB {
    Contenedor datos;
    struct NodoABB *izq, *der;
} NodoABB;

typedef struct {
    int cantidad;
    float peso_total;
} EstadisticasRango;

int contar_contenedores(NodoABB *raiz);

/* ===== MODULO DE ARBOL: CREACION, BUSQUEDA, INSERCION Y ELIMINACION ===== */

NodoABB *crear_nodo(Contenedor datos) {
    NodoABB *nuevo = (NodoABB *)malloc(sizeof(NodoABB));
    if (nuevo == NULL) {
        return NULL;
    }

    nuevo->datos = datos;
    nuevo->izq = NULL;
    nuevo->der = NULL;
    return nuevo;
}

int existe_id(NodoABB *raiz, int id) {
    if (raiz == NULL) return 0;
    if (id == raiz->datos.id) return 1;
    if (id < raiz->datos.id) return existe_id(raiz->izq, id);
    return existe_id(raiz->der, id);
}

int generar_id_unico(NodoABB *raiz) {
    int total = contar_contenedores(raiz);
    if (total >= ID_MAXIMO - ID_MINIMO + 1) return -1;

    int candidato;
    do {
        candidato = rand() % (ID_MAXIMO - ID_MINIMO + 1) + ID_MINIMO;
    } while (existe_id(raiz, candidato));

    return candidato;
}

NodoABB *insertar_nodo(NodoABB *raiz, Contenedor datos, int *insertado) {
    if (insertado != NULL) *insertado = 0;

    if (datos.id < ID_MINIMO || datos.id > ID_MAXIMO) return raiz;

    if (raiz == NULL) {
        NodoABB *nuevo = crear_nodo(datos);
        if (nuevo != NULL && insertado != NULL) *insertado = 1;
        return nuevo;
    }

    if (datos.id < raiz->datos.id) {
        raiz->izq = insertar_nodo(raiz->izq, datos, insertado);
    } else if (datos.id > raiz->datos.id) {
        raiz->der = insertar_nodo(raiz->der, datos, insertado);
    }

    return raiz;
}

NodoABB *buscar_nodo(NodoABB *raiz, int id) {
    if (raiz == NULL || raiz->datos.id == id) return raiz;
    if (id < raiz->datos.id) return buscar_nodo(raiz->izq, id);
    return buscar_nodo(raiz->der, id);
}

int actualizar_estado_contenedor(NodoABB *raiz, int id, int nuevo_estado) {
    if (nuevo_estado < ESTADO_RECIBIDO ||
        nuevo_estado > ESTADO_DESPACHADO) return 0;

    NodoABB *objetivo = buscar_nodo(raiz, id);
    if (objetivo == NULL) return 0;

    objetivo->datos.estado = nuevo_estado;
    return 1;
}

static NodoABB *obtener_minimo_nodo(NodoABB *nodo) {
    while (nodo != NULL && nodo->izq != NULL) nodo = nodo->izq;
    return nodo;
}

static NodoABB *eliminar_recursivo(NodoABB *raiz, int id, int *eliminado) {
    if (raiz == NULL) return NULL;

    if (id < raiz->datos.id) {
        raiz->izq = eliminar_recursivo(raiz->izq, id, eliminado);
    } else if (id > raiz->datos.id) {
        raiz->der = eliminar_recursivo(raiz->der, id, eliminado);
    } else {
        *eliminado = 1;

        if (raiz->izq == NULL) {
            NodoABB *temporal = raiz->der;
            free(raiz);
            return temporal;
        }
        if (raiz->der == NULL) {
            NodoABB *temporal = raiz->izq;
            free(raiz);
            return temporal;
        }

        NodoABB *sucesor = obtener_minimo_nodo(raiz->der);
        raiz->datos = sucesor->datos;
        int eliminado_sucesor = 0;
        raiz->der = eliminar_recursivo(raiz->der, sucesor->datos.id,
                                       &eliminado_sucesor);
    }

    return raiz;
}

int eliminar_contenedor(NodoABB **raiz, int id) {
    if (raiz == NULL || *raiz == NULL) return 0;
    int eliminado = 0;
    *raiz = eliminar_recursivo(*raiz, id, &eliminado);
    return eliminado;
}

const char *obtener_nombre_estado(int estado) {
    switch (estado) {
        case ESTADO_RECIBIDO: return "Recibido";
        case ESTADO_ALMACENAMIENTO: return "En almacenamiento";
        case ESTADO_LISTO_EMBARQUE: return "Listo para embarque";
        case ESTADO_DESPACHADO: return "Despachado";
        default: return "Desconocido";
    }
}

void imprimir_contenedor_linea(const Contenedor *c) {
    if (c == NULL) return;
    printf("ID: %3d | Peso: %7.2f t | Destino: %-25s | Estado: %s\n",
           c->id, c->peso_toneladas, c->puerto_destino,
           obtener_nombre_estado(c->estado));
}

void recorrer_preorden(NodoABB *raiz) {
    if (raiz == NULL) return;
    imprimir_contenedor_linea(&raiz->datos);
    recorrer_preorden(raiz->izq);
    recorrer_preorden(raiz->der);
}

void recorrer_inorden(NodoABB *raiz) {
    if (raiz == NULL) return;
    recorrer_inorden(raiz->izq);
    imprimir_contenedor_linea(&raiz->datos);
    recorrer_inorden(raiz->der);
}

void recorrer_postorden(NodoABB *raiz) {
    if (raiz == NULL) return;
    recorrer_postorden(raiz->izq);
    recorrer_postorden(raiz->der);
    imprimir_contenedor_linea(&raiz->datos);
}

int contar_contenedores(NodoABB *raiz) {
    if (raiz == NULL) return 0;
    return 1 + contar_contenedores(raiz->izq) +
               contar_contenedores(raiz->der);
}

float calcular_peso_total(NodoABB *raiz) {
    if (raiz == NULL) return 0.0f;
    return raiz->datos.peso_toneladas +
           calcular_peso_total(raiz->izq) +
           calcular_peso_total(raiz->der);
}

void consultar_rango(NodoABB *raiz, int min_id, int max_id,
                     EstadisticasRango *stats) {
    if (raiz == NULL || stats == NULL) return;

    if (raiz->datos.id > min_id)
        consultar_rango(raiz->izq, min_id, max_id, stats);

    if (raiz->datos.id >= min_id && raiz->datos.id <= max_id) {
        imprimir_contenedor_linea(&raiz->datos);
        stats->cantidad++;
        stats->peso_total += raiz->datos.peso_toneladas;
    }

    if (raiz->datos.id < max_id)
        consultar_rango(raiz->der, min_id, max_id, stats);
}

static void buscar_vecinos_rec(NodoABB *actual, int id,
                               Contenedor **pred, Contenedor **suc) {
    if (actual == NULL) return;

    if (actual->datos.id == id) {
        if (actual->izq != NULL) {
            NodoABB *temp = actual->izq;
            while (temp->der != NULL) temp = temp->der;
            *pred = &temp->datos;
        }
        if (actual->der != NULL) {
            NodoABB *temp = actual->der;
            while (temp->izq != NULL) temp = temp->izq;
            *suc = &temp->datos;
        }
        return;
    }

    if (id < actual->datos.id) {
        *suc = &actual->datos;
        buscar_vecinos_rec(actual->izq, id, pred, suc);
    } else {
        *pred = &actual->datos;
        buscar_vecinos_rec(actual->der, id, pred, suc);
    }
}

void encontrar_vecinos(NodoABB *raiz, int id,
                       Contenedor **predecesor, Contenedor **sucesor) {
    if (predecesor != NULL) *predecesor = NULL;
    if (sucesor != NULL) *sucesor = NULL;
    if (raiz == NULL || predecesor == NULL || sucesor == NULL) return;
    buscar_vecinos_rec(raiz, id, predecesor, sucesor);
}

void liberar_arbol(NodoABB **raiz) {
    if (raiz == NULL || *raiz == NULL) return;
    liberar_arbol(&(*raiz)->izq);
    liberar_arbol(&(*raiz)->der);
    free(*raiz);
    *raiz = NULL;
}

/* ===== MODULO DE ENTRADA Y VALIDACION ===== */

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

/* ===== PROGRAMA PRINCIPAL Y MENU ===== */

static void mostrar_detalle_contenedor(const Contenedor *c) {
    if (c == NULL) return;
    printf("\n--- Detalle del contenedor ---\n");
    printf("ID: %d\n", c->id);
    printf("Peso: %.2f toneladas\n", c->peso_toneladas);
    printf("Puerto de destino: %s\n", c->puerto_destino);
    printf("Estado: %s (%d)\n", obtener_nombre_estado(c->estado), c->estado);
}

static void mostrar_menu(void) {
    printf("\n===============================================\n");
    printf(" TERMINAL MARITIMA DE BUENAVENTURA - GESTION ABB\n");
    printf("===============================================\n");
    printf("1. Registrar nuevo contenedor (ID aleatorio 1-100)\n");
    printf("2. Buscar contenedor por ID\n");
    printf("3. Actualizar estado de un contenedor\n");
    printf("4. Mostrar recorridos (Preorden / Inorden / Postorden)\n");
    printf("5. Contabilizar contenedores registrados\n");
    printf("6. Calcular peso total de contenedores\n");
    printf("7. Eliminar contenedor por ID\n");
    printf("8. Consultar contenedores por rango de ID\n");
    printf("9. Consultar contenedor anterior y posterior a un ID\n");
    printf("10. Salir y liberar memoria\n");
    printf("===============================================\n");
}

int main(void) {
    NodoABB *raiz = NULL;
    int opcion = 0;

    srand((unsigned int)time(NULL));

    do {
        mostrar_menu();

        if (!leer_entero("Seleccione una opcion: ", &opcion)) {
            printf("Entrada invalida. Ingrese un numero entero.\n");
            if (feof(stdin)) break;
            continue;
        }

        switch (opcion) {
            case 1: {
                Contenedor nuevo;
                int insertado = 0;

                memset(&nuevo, 0, sizeof(nuevo));
                nuevo.id = generar_id_unico(raiz);

                if (nuevo.id == -1) {
                    printf("No hay identificadores disponibles en el rango 1-100.\n");
                    break;
                }
                if (!leer_flotante("Ingrese el peso en toneladas (> 0): ",
                                  &nuevo.peso_toneladas)) {
                    printf("Peso invalido. Registro cancelado.\n");
                    break;
                }
                if (!leer_texto("Ingrese el puerto de destino: ",
                                nuevo.puerto_destino, sizeof(nuevo.puerto_destino))) {
                    printf("Puerto invalido o demasiado largo. Registro cancelado.\n");
                    break;
                }

                printf("Estados: 1=Recibido, 2=En almacenamiento, "
                       "3=Listo para embarque, 4=Despachado\n");
                if (!leer_entero("Ingrese el estado (1-4): ", &nuevo.estado) ||
                    nuevo.estado < ESTADO_RECIBIDO ||
                    nuevo.estado > ESTADO_DESPACHADO) {
                    printf("Estado invalido. Registro cancelado.\n");
                    break;
                }

                raiz = insertar_nodo(raiz, nuevo, &insertado);
                if (insertado)
                    printf("Contenedor registrado exitosamente con ID %d.\n", nuevo.id);
                else
                    printf("No se pudo registrar el contenedor (memoria insuficiente).\n");
                break;
            }

            case 2: {
                int id;
                if (!leer_entero("Ingrese el ID a buscar: ", &id)) {
                    printf("ID invalido.\n");
                    break;
                }
                NodoABB *encontrado = buscar_nodo(raiz, id);
                if (encontrado != NULL)
                    mostrar_detalle_contenedor(&encontrado->datos);
                else
                    printf("No existe un contenedor con ID %d.\n", id);
                break;
            }

            case 3: {
                int id, estado;
                if (!leer_entero("Ingrese el ID del contenedor: ", &id)) {
                    printf("ID invalido.\n");
                    break;
                }
                printf("Estados: 1=Recibido, 2=En almacenamiento, "
                       "3=Listo para embarque, 4=Despachado\n");
                if (!leer_entero("Ingrese el nuevo estado (1-4): ", &estado)) {
                    printf("Estado invalido.\n");
                    break;
                }
                if (actualizar_estado_contenedor(raiz, id, estado))
                    printf("Estado actualizado correctamente.\n");
                else
                    printf("No se pudo actualizar. Verifique el ID y el estado (1-4).\n");
                break;
            }

            case 4:
                if (raiz == NULL) {
                    printf("El arbol esta vacio.\n");
                    break;
                }
                printf("\n--- Recorrido Preorden ---\n");
                recorrer_preorden(raiz);
                printf("\n--- Recorrido Inorden (ordenado por ID) ---\n");
                recorrer_inorden(raiz);
                printf("\n--- Recorrido Postorden ---\n");
                recorrer_postorden(raiz);
                break;

            case 5:
                printf("Total de contenedores registrados: %d\n",
                       contar_contenedores(raiz));
                break;

            case 6:
                printf("Peso total acumulado: %.2f toneladas\n",
                       calcular_peso_total(raiz));
                break;

            case 7: {
                int id;
                if (!leer_entero("Ingrese el ID del contenedor a eliminar: ", &id)) {
                    printf("ID invalido.\n");
                    break;
                }
                if (eliminar_contenedor(&raiz, id))
                    printf("Contenedor con ID %d eliminado correctamente.\n", id);
                else
                    printf("No se encontro un contenedor con ID %d.\n", id);
                break;
            }

            case 8: {
                int min_id, max_id;
                if (!leer_entero("Ingrese ID minimo: ", &min_id) ||
                    !leer_entero("Ingrese ID maximo: ", &max_id) ||
                    min_id > max_id) {
                    printf("Rango invalido. Verifique los valores ingresados.\n");
                    break;
                }

                EstadisticasRango stats = {0, 0.0f};
                printf("\n--- Contenedores en rango [%d, %d] ---\n", min_id, max_id);
                consultar_rango(raiz, min_id, max_id, &stats);
                printf("Cantidad en rango: %d | Peso acumulado: %.2f t\n",
                       stats.cantidad, stats.peso_total);
                break;
            }

            case 9: {
                int id;
                Contenedor *pred = NULL, *suc = NULL;

                if (!leer_entero("Ingrese el ID de referencia: ", &id)) {
                    printf("ID invalido.\n");
                    break;
                }
                encontrar_vecinos(raiz, id, &pred, &suc);
                printf("\n--- Vecinos ordenados de ID %d ---\n", id);
                if (pred != NULL) {
                    printf("Anterior: ");
                    imprimir_contenedor_linea(pred);
                } else {
                    printf("Anterior: No existe.\n");
                }
                if (suc != NULL) {
                    printf("Posterior: ");
                    imprimir_contenedor_linea(suc);
                } else {
                    printf("Posterior: No existe.\n");
                }
                break;
            }

            case 10:
                liberar_arbol(&raiz);
                printf("Memoria liberada correctamente. Saliendo...\n");
                break;

            default:
                printf("Opcion fuera de rango (1-10).\n");
                break;
        }
    } while (opcion != 10);

    liberar_arbol(&raiz);
    return 0;
}
