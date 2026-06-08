#include <stdio.h>
#include <string.h>
#include "v2_funciones.h"

int verificarId(Libro coleccion[], int numLibros, int id) {
    for (int i = 0; i < numLibros; i++) {
        if (coleccion[i].id == id) {
            return 0;
        }
    }
    return 1;
}

void ingresarLibro(Libro coleccion[], int *numLibros) {
    int id;

    if (*numLibros >= MAX) {
        printf("\nLa coleccion esta llena. Elimine un libro primero.\n");
        return;
    }

    printf("\n-- Nuevo libro --\n");
    printf("ID del libro: ");

    if (scanf("%d", &id) != 1) {
        printf("\nEntrada invalida. Solo numeros.\n");
        while (getchar() != '\n');
        return;
    }

    if (verificarId(coleccion, *numLibros, id) == 0) {
        printf("\nEse ID ya esta registrado.\n");
        return;
    }

    coleccion[*numLibros].id = id;
    getchar();

    printf("Titulo: ");
    fgets(coleccion[*numLibros].titulo, 100, stdin);
    coleccion[*numLibros].titulo[strcspn(coleccion[*numLibros].titulo, "\n")] = 0;

    printf("Autor: ");
    fgets(coleccion[*numLibros].autor, 50, stdin);
    coleccion[*numLibros].autor[strcspn(coleccion[*numLibros].autor, "\n")] = 0;

    printf("Anio: ");
    if (scanf("%d", &coleccion[*numLibros].anio) != 1) {
        printf("\nEl anio debe ser un numero.\n");
        while (getchar() != '\n');
        return;
    }

    strcpy(coleccion[*numLibros].estado, "Disponible");
    (*numLibros)++;

    printf("\nLibro ingresado con exito.\n");
}

void listarColeccion(Libro coleccion[], int numLibros) {
    if (numLibros == 0) {
        printf("\nLa coleccion esta vacia.\n");
        return;
    }

    printf("\n*** COLECCION ACTUAL ***\n");
    printf("%-6s %-28s %-22s %-8s %-15s\n",
           "ID", "Titulo", "Autor", "Anio", "Estado");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < numLibros; i++) {
        printf("%-6d %-28s %-22s %-8d %-15s\n",
               coleccion[i].id,
               coleccion[i].titulo,
               coleccion[i].autor,
               coleccion[i].anio,
               coleccion[i].estado);
    }

    printf("\n%d libro(s) en total.\n", numLibros);
}

void encontrarLibro(Libro coleccion[], int numLibros) {
    int opcion, id, hallado = 0;
    char titulo[100];

    printf("\n-- Busqueda --");
    printf("\n1. Por ID");
    printf("\n2. Por titulo");
    printf("\nTipo de busqueda: ");

    if (scanf("%d", &opcion) != 1) {
        printf("\nEntrada invalida.\n");
        while (getchar() != '\n');
        return;
    }

    if (opcion == 1) {
        printf("ID a buscar: ");
        if (scanf("%d", &id) != 1) {
            printf("\nDebe ser un numero.\n");
            while (getchar() != '\n');
            return;
        }
        for (int i = 0; i < numLibros; i++) {
            if (coleccion[i].id == id) {
                printf("\n[Resultado encontrado]");
                printf("\nID     : %d", coleccion[i].id);
                printf("\nTitulo : %s", coleccion[i].titulo);
                printf("\nAutor  : %s", coleccion[i].autor);
                printf("\nAnio   : %d", coleccion[i].anio);
                printf("\nEstado : %s\n", coleccion[i].estado);
                hallado = 1;
            }
        }

    } else if (opcion == 2) {
        getchar();
        printf("Titulo a buscar: ");
        fgets(titulo, 100, stdin);
        titulo[strcspn(titulo, "\n")] = 0;

        for (int i = 0; i < numLibros; i++) {
            if (strcmp(coleccion[i].titulo, titulo) == 0) {
                printf("\n[Resultado encontrado]");
                printf("\nID     : %d", coleccion[i].id);
                printf("\nTitulo : %s", coleccion[i].titulo);
                printf("\nAutor  : %s", coleccion[i].autor);
                printf("\nAnio   : %d", coleccion[i].anio);
                printf("\nEstado : %s\n", coleccion[i].estado);
                hallado = 1;
            }
        }

    } else {
        printf("\nOpcion no reconocida.\n");
        return;
    }

    if (hallado == 0) {
        printf("\nNo se encontro el libro.\n");
    }
}

void modificarEstado(Libro coleccion[], int numLibros) {
    int id;

    printf("\n-- Cambiar estado --\n");
    printf("ID del libro: ");

    if (scanf("%d", &id) != 1) {
        printf("\nDebe ingresar un numero.\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < numLibros; i++) {
        if (coleccion[i].id == id) {
            printf("Estado anterior: %s\n", coleccion[i].estado);

            if (strcmp(coleccion[i].estado, "Disponible") == 0) {
                strcpy(coleccion[i].estado, "Prestado");
            } else {
                strcpy(coleccion[i].estado, "Disponible");
            }

            printf("Estado nuevo   : %s\n", coleccion[i].estado);
            printf("Actualizado correctamente.\n");
            return;
        }
    }

    printf("\nNo se encontro ese ID.\n");
}

void borrarLibro(Libro coleccion[], int *numLibros) {
    int id;

    printf("\n-- Borrar libro --\n");
    printf("ID del libro a borrar: ");

    if (scanf("%d", &id) != 1) {
        printf("\nDebe ingresar un numero.\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < *numLibros; i++) {
        if (coleccion[i].id == id) {
            printf("Borrando \"%s\"...\n", coleccion[i].titulo);

            for (int j = i; j < *numLibros - 1; j++) {
                coleccion[j] = coleccion[j + 1];
            }

            (*numLibros)--;
            printf("Libro borrado exitosamente.\n");
            return;
        }
    }

    printf("\nLibro no encontrado.\n");
}
