#include <stdio.h>
#include <string.h>
#include "funciones.h"

void leerCadena(char *cadena, int n) {
    fgets(cadena, n, stdin);
    int len = strlen(cadena);
    if (len > 0 && cadena[len - 1] == '\n')
        cadena[len - 1] = '\0';
    else
        while (getchar() != '\n');
}

int validarIntRango(int a, int b) {
    int n;
    do {
        scanf("%d", &n);
        while (getchar() != '\n');
        if (n < a || n > b)
            printf("Valor invalido. Ingrese entre %d y %d: ", a, b);
    } while (n < a || n > b);
    return n;
}

int menu(void) {
    printf("\n=== Sistema de Gestion de Sensores IoT ===\n");
    printf("1. Configurar umbrales de alerta\n");
    printf("2. Registrar nuevo sensor\n");
    printf("3. Registrar medicion\n");
    printf("4. Mostrar reporte de estado\n");
    printf("5. Salir\n");
    printf("Opcion: ");
    return validarIntRango(1, 5);
}

void configurarUmbrales(int *tempMax, int *humMax) {
    printf("Ingrese los valores maximos (SOLO POSITIVOS)\n");
    printf("Temperatura: ");
    *tempMax = validarIntRango(1, 9999);
    printf("Humedad: ");
    *humMax = validarIntRango(1, 9999);
    printf("Umbral registrado con exito.\n");
}

void crearSensor(Sensor lista[], int *cont) {
    if (*cont >= MAX_SENSORES) {
        printf("Error: capacidad maxima de sensores alcanzada (%d).\n", MAX_SENSORES);
        return;
    }

    char idNuevo[6];
    char temp[100];
    int duplicado;
    do {
        printf("Ingrese el ID del sensor (max 5 caracteres): ");
        leerCadena(temp, 100);
        if (strlen(temp) > 5) {
            printf("Error: ID demasiado largo. Maximo 5 caracteres.\n");
            duplicado = 1;
            continue;
        }
        if (strlen(temp) == 0) {
            printf("Error: ID no puede estar vacio.\n");
            duplicado = 1;
            continue;
        }
        strcpy(idNuevo, temp);
        duplicado = 0;
        for (int i = 0; i < *cont; i++) {
            if (strcmp(lista[i].id, idNuevo) == 0) {
                printf("Error: ese ID ya existe. Intente de nuevo.\n");
                duplicado = 1;
                break;
            }
        }
    } while (duplicado);

    char tipo;
    do {
        printf("Tipo de sensor (T = TEMPERATURA | H = HUMEDAD): ");
        scanf(" %c", &tipo);
        while (getchar() != '\n');
        if (tipo != 'T' && tipo != 'H')
            printf("Error: tipo invalido. Use T o H.\n");
    } while (tipo != 'T' && tipo != 'H');

    strcpy(lista[*cont].id, idNuevo);
    lista[*cont].tipo = tipo;
    lista[*cont].numLecturas = 0;
    (*cont)++;

    printf("Sensor registrado con exito.\n");
}

void registrarMedicion(Sensor lista[], int cont) {
    if (cont == 0) {
        printf("No hay sensores registrados. Use la opcion 2.\n");
        return;
    }

    char idBuscado[6];
    int idx;
    do {
        printf("Ingrese el ID del sensor: ");
        leerCadena(idBuscado, 6);
        idx = -1;
        for (int i = 0; i < cont; i++) {
            if (strcmp(lista[i].id, idBuscado) == 0) {
                idx = i;
                break;
            }
        }
        if (idx == -1)
            printf("Error: sensor no encontrado. Intente de nuevo.\n");
    } while (idx == -1);

    if (lista[idx].numLecturas >= MAX_LECTURAS) {
        printf("Error: el sensor %s ya tiene el maximo de lecturas (%d).\n",
               lista[idx].id, MAX_LECTURAS);
        return;
    }

    printf("Ingrese el valor de la lectura (entero): ");
    int valor = validarIntRango(-9999, 9999);

    lista[idx].lecturas[lista[idx].numLecturas] = valor;
    lista[idx].numLecturas++;
    printf("Lectura registrada con exito.\n");
}

void mostrarReporte(Sensor lista[], int cont, int tempMax, int humMax) {
    if (cont == 0) {
        printf("No hay sensores registrados. Use la opcion 2.\n");
        return;
    }

    printf("\nID\tTipo\tLectura\tEstado\n");
    for (int i = 0; i < cont; i++) {
        int umbral = (lista[i].tipo == 'T') ? tempMax : humMax;
        if (lista[i].numLecturas == 0) {
            printf("%s\t%c\t-\t-\n", lista[i].id, lista[i].tipo);
        } else {
            for (int j = 0; j < lista[i].numLecturas; j++) {
                const char *estado = (lista[i].lecturas[j] <= umbral) ? "NORMAL" : "ALERTA";
                if (j == 0)
                    printf("%s\t%c\t%d\t%s\n", lista[i].id, lista[i].tipo, lista[i].lecturas[j], estado);
                else
                    printf("\t\t%d\t%s\n", lista[i].lecturas[j], estado);
            }
        }
    }
}