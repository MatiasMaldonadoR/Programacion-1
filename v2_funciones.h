#ifndef V2_FUNCIONES_H
#define V2_FUNCIONES_H

#define MAX 10

typedef struct {
    int id;
    char titulo[100];
    char autor[50];
    int anio;
    char estado[20];
} Libro;

void ingresarLibro(Libro coleccion[], int *numLibros);
void listarColeccion(Libro coleccion[], int numLibros);
void encontrarLibro(Libro coleccion[], int numLibros);
void modificarEstado(Libro coleccion[], int numLibros);
void borrarLibro(Libro coleccion[], int *numLibros);
int verificarId(Libro coleccion[], int numLibros, int id);

#endif
