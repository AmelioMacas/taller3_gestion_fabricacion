#include <stdio.h>
#include <string.h>

// Constantes globales
#define MAX_PRODUCTOS 5
#define LONG_NOMBRE 50

// Arreglos paralelos para almacenar datos
char nombres[MAX_PRODUCTOS][LONG_NOMBRE];
float tiempos[MAX_PRODUCTOS];
int recursos[MAX_PRODUCTOS];
int demandas[MAX_PRODUCTOS];
int contadorProductos = 0; // Lleva la cuenta de productos ingresados

// Función para limpiar el buffer de entrada
void limpiarBuffer()
{
    while (getchar() != '\n')
        ;
}

// Función para ingresar productos
void ingresarProductos()
{
    if (contadorProductos >= MAX_PRODUCTOS)
    {
        printf("No se pueden ingresar mas productos. Limite alcanzado.\n");
        return;
    }

    printf("\n INGRESAR PRODUCTO \n");

    char *nombrePtr = nombres[contadorProductos];
    float *tiempoPtr = &tiempos[contadorProductos];
    int *recursoPtr = &recursos[contadorProductos];
    int *demandaPtr = &demandas[contadorProductos];

    printf("Nombre del producto: ");
    limpiarBuffer();
    fgets(nombrePtr, LONG_NOMBRE, stdin);
    // Eliminar el salto de línea del final
    nombrePtr[strcspn(nombrePtr, "\n")] = 0;
    
    // Validar que el nombre no esté vacío
    if (strlen(nombrePtr) == 0)
    {
        printf("Error: El nombre del producto no puede estar vacio.\n");
        return;
    }

    printf("Tiempo de fabricacion (horas): ");
    while (scanf("%f", tiempoPtr) != 1 || *tiempoPtr <= 0)
    {
        printf("Error: Ingrese un tiempo valido (mayor a 0): ");
        limpiarBuffer();
    }

    printf("Recursos necesarios: ");
    while (scanf("%d", recursoPtr) != 1 || *recursoPtr <= 0)
    {
        printf("Error: Ingrese una cantidad valida de recursos (mayor a 0): ");
        limpiarBuffer();
    }

    printf("Cantidad demandada: ");
    while (scanf("%d", demandaPtr) != 1 || *demandaPtr <= 0)
    {
        printf("Error: Ingrese una demanda valida (mayor a 0): ");
        limpiarBuffer();
    }

    contadorProductos++;
    printf("Producto ingresado exitosamente!\n");
}

// Función para mostrar todos los productos
void mostrarProductos()
{
    printf("\n PRODUCTOS REGISTRADOS \n");
    if (contadorProductos == 0)
    {
        printf("No hay productos registrados.\n");
        return;
    }

    char *nombrePtr;
    float *tiempoPtr;
    int *recursoPtr, *demandaPtr;

    for (int i = 0; i < contadorProductos; i++)
    {
        nombrePtr = nombres[i];
        tiempoPtr = &tiempos[i];
        recursoPtr = &recursos[i];
        demandaPtr = &demandas[i];

        printf("%d. %s - Tiempo: %.2f hrs - Recursos: %d - Demanda: %d\n",
               i + 1, nombrePtr, *tiempoPtr, *recursoPtr, *demandaPtr);
    }
}

// Función para buscar producto por nombre
int buscarProducto(char *nombreBuscar) 
{
    char *nombreActual;

    for (int i = 0; i < contadorProductos; i++)
    {
        nombreActual = nombres[i]; 

        if (strcmp(nombreActual, nombreBuscar) == 0)
        {
            return i; // Retorna la posición del producto
        }
    }
    return -1; // No encontrado
}

// Función para editar producto
void editarProducto()
{
    char nombreBuscar[LONG_NOMBRE];
    int posicion;

    printf("\n EDITAR PRODUCTO \n");
    printf("Ingrese el nombre del producto a editar: ");
    limpiarBuffer();
    fgets(nombreBuscar, LONG_NOMBRE, stdin);
    nombreBuscar[strcspn(nombreBuscar, "\n")] = 0;

    posicion = buscarProducto(nombreBuscar);

    if (posicion == -1)
    {
        printf("Producto no encontrado.\n");
        return;
    }

    char *nombrePtr = nombres[posicion];
    float *tiempoPtr = &tiempos[posicion];
    int *recursoPtr = &recursos[posicion];
    int *demandaPtr = &demandas[posicion];

    printf("Editando producto: %s\n", nombrePtr);
    printf("Nuevo tiempo de fabricacion (actual: %.2f): ", *tiempoPtr);
    while (scanf("%f", tiempoPtr) != 1 || *tiempoPtr <= 0)
    {
        printf("Error: Ingrese un tiempo valido (mayor a 0): ");
        limpiarBuffer();
    }

    printf("Nuevos recursos necesarios (actual: %d): ", *recursoPtr);
    while (scanf("%d", recursoPtr) != 1 || *recursoPtr <= 0)
    {
        printf("Error: Ingrese una cantidad valida de recursos (mayor a 0): ");
        limpiarBuffer();
    }

    printf("Nueva cantidad demandada (actual: %d): ", *demandaPtr);
    while (scanf("%d", demandaPtr) != 1 || *demandaPtr <= 0)
    {
        printf("Error: Ingrese una demanda valida (mayor a 0): ");
        limpiarBuffer();
    }

    printf("Producto editado exitosamente!\n");
}

// Función para eliminar producto
void eliminarProducto()
{
    char nombreBuscar[LONG_NOMBRE];
    int posicion;

    printf("\nELIMINAR PRODUCTO\n");
    printf("Ingrese el nombre del producto a eliminar: ");
    limpiarBuffer();
    fgets(nombreBuscar, LONG_NOMBRE, stdin);
    nombreBuscar[strcspn(nombreBuscar, "\n")] = 0;

    posicion = buscarProducto(nombreBuscar);

    if (posicion == -1)
    {
        printf("Producto no encontrado.\n");
        return;
    }
    
    char *nombreDest, *nombreSrc;
    float *tiempoDest, *tiempoSrc;
    int *recursoDest, *recursoSrc, *demandaDest, *demandaSrc;

    // Mover todos los productos una posición hacia atrás usando punteros
    for (int i = posicion; i < contadorProductos - 1; i++)
    {

        nombreDest = nombres[i];
        tiempoDest = &tiempos[i];
        recursoDest = &recursos[i];
        demandaDest = &demandas[i];

        nombreSrc = nombres[i + 1];
        tiempoSrc = &tiempos[i + 1];
        recursoSrc = &recursos[i + 1];
        demandaSrc = &demandas[i + 1];

        strcpy(nombreDest, nombreSrc);
        *tiempoDest = *tiempoSrc;
        *recursoDest = *recursoSrc;
        *demandaDest = *demandaSrc;
    }

    contadorProductos--;
    printf("Producto eliminado\n");
}

// Función para calcular producción
void calcularProduccion()
{
    float tiempoTotal = 0;
    int recursosTotal = 0;
    float tiempoDisponible;
    int recursosDisponibles;

    printf("\nCALCULAR PRODUCCION\n");

    if (contadorProductos == 0)
    {
        printf("No hay productos para calcular.\n");
        return;
    }

    // Mostrar productos
    mostrarProductos();

    float *tiempoPtr;
    int *recursoPtr, *demandaPtr;

    // Calcular totales usando punteros
    for (int i = 0; i < contadorProductos; i++)
    {
        tiempoPtr = &tiempos[i];
        recursoPtr = &recursos[i];
        demandaPtr = &demandas[i];

        tiempoTotal += (*tiempoPtr) * (*demandaPtr);
        recursosTotal += (*recursoPtr) * (*demandaPtr);
    }

    printf("\nRESULTADOS:\n");
    printf("Tiempo total requerido: %.2f horas\n", tiempoTotal);
    printf("Recursos totales necesarios: %d unidades\n", recursosTotal);

    // Verificar si se puede cumplir con la demanda
    printf("\nIngrese el tiempo disponible (horas): ");
    while (scanf("%f", &tiempoDisponible) != 1 || tiempoDisponible < 0)
    {
        printf("Error: Ingrese un tiempo disponible valido (mayor o igual a 0): ");
        limpiarBuffer();
    }

    printf("Ingrese los recursos disponibles: ");
    while (scanf("%d", &recursosDisponibles) != 1 || recursosDisponibles < 0)
    {
        printf("Error: Ingrese una cantidad valida de recursos (mayor o igual a 0): ");
        limpiarBuffer();
    }

    if (tiempoTotal <= tiempoDisponible && recursosTotal <= recursosDisponibles)
    {
        printf("La fabrica PUEDE cumplir con la demanda.\n");
    }
    else
    {
        printf("La fabrica NO PUEDE cumplir con la demanda.\n");
        if (tiempoTotal > tiempoDisponible)
        {
            printf("   - Faltan %.2f horas de tiempo\n", tiempoTotal - tiempoDisponible);
        }
        if (recursosTotal > recursosDisponibles)
        {
            printf("   - Faltan %d unidades de recursos\n", recursosTotal - recursosDisponibles);
        }
    }
}

// Función principal
int main()
{
    int opcion;

    printf("SISTEMA DE OPTIMIZACION DE PRODUCCION\n");

    do
    {
        printf("\nMENu PRINCIPAL:\n");
        printf("1. Ingresar producto\n");
        printf("2. Mostrar productos\n");
        printf("3. Editar producto\n");
        printf("4. Eliminar producto\n");
        printf("5. Calcular produccion\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");
        
        while (scanf("%d", &opcion) != 1 || opcion < 1 || opcion > 6)
        {
            printf("Error: Ingrese una opcion valida (1-6): ");
            limpiarBuffer();
        }

        switch (opcion)
        {
        case 1:
            ingresarProductos();
            break;
        case 2:
            mostrarProductos();
            break;
        case 3:
            editarProducto();
            break;
        case 4:
            eliminarProducto();
            break;
        case 5:
            calcularProduccion();
            break;
        case 6:
            printf("Saliendo del sistema...\n");
            break;
        default:
            printf("Opcion no valida. Intente nuevamente.\n");
        }
    } while (opcion != 6);

    return 0;
}