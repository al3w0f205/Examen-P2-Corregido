#include "funciones.h"

int main(void) {
    Sensor miLista[MAX_SENSORES];
    int opc  = 0;
    int cont = 0;
    int tempMax = 0;
    int humMax  = 0;

    do {
        opc = menu();
        switch (opc) {
            case 1:
                configurarUmbrales(&tempMax, &humMax);
                break;
            case 2:
                crearSensor(miLista, &cont);
                break;
            case 3:
                registrarMedicion(miLista, cont);
                break;
            case 4:
                mostrarReporte(miLista, cont, tempMax, humMax);
                break;
            case 5:
                printf("Saliendo...\n");
                break;
            default:
                break;
        }
    } while (opc != 5);

    return 0;
}