#ifndef ARBOL_H
#define ARBOL_H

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
    struct NodoABB *izq;
    struct NodoABB *der;
} NodoABB;

typedef struct {
    int cantidad;
    float peso_total;
} EstadisticasRango;

NodoABB *crear_nodo(Contenedor datos);
int existe_id(NodoABB *raiz, int id);
int generar_id_unico(NodoABB *raiz);
NodoABB *insertar_nodo(NodoABB *raiz, Contenedor datos, int *insertado);
NodoABB *buscar_nodo(NodoABB *raiz, int id);
int actualizar_estado_contenedor(NodoABB *raiz, int id, int nuevo_estado);
int eliminar_contenedor(NodoABB **raiz, int id);

void recorrer_preorden(NodoABB *raiz);
void recorrer_inorden(NodoABB *raiz);
void recorrer_postorden(NodoABB *raiz);

int contar_contenedores(NodoABB *raiz);
float calcular_peso_total(NodoABB *raiz);
void consultar_rango(NodoABB *raiz, int min_id, int max_id,
                     EstadisticasRango *stats);
void encontrar_vecinos(NodoABB *raiz, int id,
                       Contenedor **predecesor, Contenedor **sucesor);
void imprimir_contenedor_linea(const Contenedor *contenedor);
void liberar_arbol(NodoABB **raiz);
const char *obtener_nombre_estado(int estado);

#endif
