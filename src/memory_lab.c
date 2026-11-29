#include <stdio.h>
#include <stdlib.h>

int *crear_datos(int cantidad) {

    int *datos = malloc(cantidad * sizeof(int));

    if (datos == NULL) {
        return NULL;
    }

    for (int i = 0; i < cantidad; i++) {
        datos[i] = (i + 1) * 10;
    }

    return datos;
}

void modificar_datos(int *datos, int cantidad) {

    for (int i = 0; i < cantidad; i++) {
        datos[i] += 5;
    }
}

int calcular_suma(int *datos, int cantidad) {

    int suma = 0;

    for (int i = 0; i < cantidad; i++) {
        suma += datos[i];
    }

    return suma;
}

int main(void) {

    int contador = 100;
    int cantidad = 4;

    int *valores = crear_datos(cantidad);

    if (valores == NULL) {
        return 1;
    }

    modificar_datos(valores, cantidad);

    int resultado = calcular_suma(valores, cantidad);

    printf("Contador: %d\n", contador);
    printf("Suma: %d\n", resultado);

    free(valores);
    valores = NULL;

    return 0;
}
