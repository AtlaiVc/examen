//Programa en C que permita registrar calificaciones de estudiantes utilizando memoria dinámica.

#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, nuevo_tamano, i,respuesta;
    float *calificaciones ;
    float suma = 0;
     int adicionales;
    //char respuesta;

    // 1. Pedir al usuario cuántos estudiantes desea registrar inicialmente.
    printf("¿Cuantos estudiantes desea registrar? ");
    scanf("%d", &n);

    // 2. Reservar memoria dinámicamente con malloc()
    calificaciones = (float *)malloc(n * sizeof(float));
    
    // Verificar si malloc() devolvió NULL
    if (calificaciones == NULL) {
        printf("Error\n");
        return 1; // Terminar el programa con error
    }

    // 3. Capturar las calificaciones desde teclado
    for (i = 0; i < n; i++) {
        printf("Ingrese la calificacion %d: ", i + 1);
        scanf("%f", &calificaciones[i]);
        suma += calificaciones[i];
    }

    // 4. Mostrar calificaciones y promedio general
    printf("\nCalificaciones registradas\n");
    for (i = 0; i < n; i++) {
        printf("Estudiante #%d: %f\n", i + 1, calificaciones[i]);
    }
    printf("Promedio : %f\n", suma / n);

    // 5. Preguntar si desea agregar más estudiantes
    printf("\n¿Desea agregar más estudiantes? (Oprima 0 para salir)");
    scanf(" %d", &respuesta); 
    while (respuesta !=0) {
       
        suma = 0; // Reiniciar la suma para nuevo promedio

        printf("¿Cuántos estudiantes desea agregar? ");
        scanf("%d", &adicionales);

        nuevo_tamano = n + adicionales;

        // 6. Usar realloc() para ampliar el tamaño del arreglo
        float *ptr = (float *)realloc(calificaciones, nuevo_tamano * sizeof(float));

        // Verificar si realloc() devolvió NULL
        if (ptr == NULL) {
            printf("Error\n");
            free(calificaciones); 
            return 1;
        }

        calificaciones = ptr; 

        // Capturar nuevas calificaciones
        for (i = n; i < nuevo_tamano; i++) {
            printf("Ingrese la calificación del estudiante #%d:", i + 1);
            scanf("%f", &calificaciones[i]);
        }

        
        n = nuevo_tamano;

        // Calcular la nueva suma
        for (i = 0; i < n; i++) {
            suma += calificaciones[i];
        }

        // Mostrar todas las calificaciones y nuevo promedio
        printf("\nCalificaciones actualizadas\n");
        for (i = 0; i < n; i++) {
            printf("Estudiante #%d: %f\n", i + 1, calificaciones[i]);
        }
        printf("Nuevo promedio general: %f\n", suma / n);

        // Preguntar si quiere seguir agregando
        printf("\n¿Desea agregar más estudiantes? (Oprima 0 para salir)");
        scanf(" %d", &respuesta);
    }

    // 7. Liberar la memoria utilizada
    free(calificaciones);
    return 0;
}

