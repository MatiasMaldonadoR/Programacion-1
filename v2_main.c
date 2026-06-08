#include <stdio.h>
#include "v2_funciones.h"

int main() {
    Libro coleccion[MAX];
    int numLibros = 0;
    int opcion;

    printf("\n*** ADMINISTRADOR DE BIBLIOTECA ***\n");

    do {
        printf("\n========== OPCIONES ==========");
        printf("\n  1) Ingresar libro");
        printf("\n  2) Listar libros");
        printf("\n  3) Encontrar libro");
        printf("\n  4) Modificar estado");
        printf("\n  5) Borrar libro");
        printf("\n  6) Salir");
        printf("\n==============================");
        printf("\nQue desea hacer? ");

        if (scanf("%d", &opcion) != 1) {
            printf("\nError: ingrese solo numeros.\n");
            while (getchar() != '\n');
            opcion = 0;
            continue;
        }

        switch (opcion) {
            case 1:
                ingresarLibro(coleccion, &numLibros);
                break;
            case 2:
                listarColeccion(coleccion, numLibros);
                break;
            case 3:
                encontrarLibro(coleccion, numLibros);
                break;
            case 4:
                modificarEstado(coleccion, numLibros);
                break;
            case 5:
                borrarLibro(coleccion, &numLibros);
                break;
            case 6:
                printf("\nPrograma finalizado.\n");
                break;
            default:
                printf("\nOpcion incorrecta. Intente nuevamente.\n");
        }

    } while (opcion != 6);

    return 0;
}
