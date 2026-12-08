#include "arbol.h"
#include <stdio.h>
#include <stdlib.h>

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
