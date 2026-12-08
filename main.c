<<<<<<< HEAD
#include "arbol.h"
#include "entrada.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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
=======
#include <stdio.h>
#include "patio.h"

int main() {

    Patio patio;
    Contenedor contenedor;
    Contenedor retirado;

    int opcion;
    char codigo[5];

    inicializarPatio(&patio);

    do {

        printf("\n==============================\n");
        printf("     PUERTO MANAGER\n");
        printf("==============================\n");
        printf("1. Registrar contenedor\n");
        printf("2. Mostrar patio\n");
        printf("3. Buscar contenedor\n");
        printf("4. Retirar contenedor\n");
        printf("5. Salir\n");
        printf("==============================\n");

        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {

            case 1:

                if (patioLleno(&patio)) {

                    printf("\nEl patio esta lleno.\n");

                } else {

                    registrarContenedor(&contenedor);

                    if (insertarContenedor(&patio, contenedor)) {
                        printf("\nContenedor registrado correctamente.\n");
                    }
                }

                break;

            case 2:

                mostrarPatio(&patio);

                break;

            case 3:

                printf("\nIngrese codigo a buscar: ");
                scanf("%4s", codigo);

                int posicion = buscarContenedor(&patio, codigo);

                if (posicion == -1) {

                    printf("Contenedor no encontrado.\n");

                } else {

                    printf("Contenedor encontrado en la posicion %d.\n",
                           posicion + 1);

                    mostrarContenedor(&patio.contenedores[posicion]);
                }

                break;

            case 4:

                if (retirarContenedor(&patio, &retirado)) {

                    printf("\nContenedor retirado:\n");
                    mostrarContenedor(&retirado);

                } else {

                    printf("\nEl patio esta vacio.\n");
                }

                break;

            case 5:

                printf("\nPrograma finalizado.\n");

                break;

            default:

                printf("\nOpcion invalida.\n");
        }

    } while (opcion != 5);

    return 0;
}
>>>>>>> 5f3d1874c5397c76d1e65f8daf809bb10f75a349
