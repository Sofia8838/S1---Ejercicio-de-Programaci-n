#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NOMBRE 50

int main() {
    int id, stock = 0, cantidad, opcion;
    float precio, total_ganancias = 0.0, descuento = 0.0, venta_actual = 0.0;
    char nombre[MAX_NOMBRE];
    int salir = 0;

    // Registro de producto
    printf("Ingrese el ID del producto: ");
    scanf("%d", &id);
    getchar(); // Limpiar buffer
    printf("Ingrese el nombre del producto: ");
    fgets(nombre, MAX_NOMBRE, stdin);
    nombre[strcspn(nombre, "\n")] = 0; // Eliminar salto de línea
    printf("Ingrese la cantidad inicial en stock: ");
    scanf("%d", &stock);
    while (stock < 0) {
        printf("Stock no puede ser negativo. Ingrese nuevamente: ");
        scanf("%d", &stock);
    }
    printf("Ingrese el precio unitario: ");
    scanf("%f", &precio);
    while (precio < 0) {
        printf("Precio no puede ser negativo. Ingrese nuevamente: ");
        scanf("%f", &precio);
    }

    do {
        printf("\n--- MENU ---\n");
        printf("1. Vender producto\n");
        printf("2. Reabastecer stock\n");
        printf("3. Consultar información del producto\n");
        printf("4. Mostrar ganancias acumuladas\n");
        printf("5. Salir\n");
        printf("Seleccione una opción: ");
        scanf("%d", &opcion);
        switch(opcion) {
            case 1:
                printf("Ingrese la cantidad a vender: ");
                scanf("%d", &cantidad);
                if (cantidad <= 0) {
                    printf("Cantidad inválida.\n");
                    break;
                }
                if (cantidad > stock) {
                    printf("No hay suficiente stock para la venta.\n");
                } else {
                    printf("Ingrese descuento (0 para ninguno, en porcentaje): ");
                    scanf("%f", &descuento);
                    if (descuento < 0 || descuento > 100) {
                        printf("Descuento inválido. Se aplicará 0%%.\n");
                        descuento = 0.0;
                    }
                    venta_actual = cantidad * precio * (1 - descuento/100.0);
                    stock -= cantidad;
                    total_ganancias += venta_actual;
                    printf("Venta realizada. Total: $%.2f\n", venta_actual);
                }
                break;
            case 2:
                printf("Ingrese la cantidad a agregar al stock: ");
                scanf("%d", &cantidad);
                if (cantidad <= 0) {
                    printf("Cantidad inválida.\n");
                } else {
                    stock += cantidad;
                    printf("Stock actualizado. Nuevo stock: %d\n", stock);
                }
                break;
            case 3:
                printf("\nID: %d\nNombre: %s\nStock: %d\nPrecio unitario: $%.2f\n", id, nombre, stock, precio);
                break;
            case 4:
                printf("Ganancias acumuladas: $%.2f\n", total_ganancias);
                break;
            case 5:
                printf("Saliendo del programa...\n");
                salir = 1;
                break;
            default:
                printf("Opción no válida. Intente de nuevo.\n");
        }
    } while (!salir);

    return 0;
}
